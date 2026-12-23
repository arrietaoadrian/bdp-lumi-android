package com.bpdpkg;

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothManager;
import android.bluetooth.BluetoothProfile;
import android.content.Context;
import android.os.SystemClock;
import android.util.Log;
import java.lang.reflect.Method;
import java.util.Locale;
import java.util.Set;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import java.util.zip.CRC32;

/*
 * Puente HID directo al DualShock 4 (informe Bluetooth 0x11, 78 bytes con CRC-32).
 * La API Vibrator/LightsManager de Android no hace vibrar este mando (el driver
 * hid-playstation envia un reporte que el mando ignora); BluetoothHidHost.sendData
 * con el informe completo motor+LED si funciona, como en DS4Vibe.
 */
final class Ds4Hid {
    private static final String TAG = "BDPDs4";
    private static final String TARGET_MAC = "85:54:32:34:42:AA";
    private static final int HID_HOST = 4;
    private static final int REPORT_LEN = 78;

    private static volatile boolean sStarted;
    private static volatile Context sApp;
    private static volatile BluetoothAdapter sAdapter;
    private static volatile BluetoothDevice sDevice;
    private static volatile Object sProxy;
    private static volatile Method sSendMethod;
    private static volatile boolean sHidReady;
    private static volatile int sHidFails;
    private static volatile long sNextHidTry;
    private static volatile boolean sMotorsOn;
    private static volatile boolean sDidPulse;
    private static volatile String sLastDropMsg;

    private static volatile int sLedR = 0x2C, sLedG = 0xC8, sLedB = 0xFF;
    private static volatile boolean sLedDirty = true;
    private static volatile boolean sWasActive;
    private static volatile boolean sLastSendOk;
    private static volatile long sLastLog;

    private static volatile int sVibSmall;
    private static volatile int sVibLarge;
    private static volatile long sVibEnd;

    static {
        try {
            System.loadLibrary("bpdpkgds4");
            Log.i(TAG, "libbpkgds4 nativa cargada");
        } catch (Throwable t) {
            Log.w(TAG, "no se pudo cargar libbpkgds4: " + t);
        }
    }

    private Ds4Hid() {
    }

    static native boolean nativeSendData(Object proxy, BluetoothDevice device, String report);

    static void start(Context ctx) {
        if (ctx == null) return;
        Context app = ctx.getApplicationContext();
        if (app != null) sApp = app;
        if (sStarted) return;
        synchronized (Ds4Hid.class) {
            if (sStarted) return;
            sStarted = true;
            try {
                Thread th = new Thread(new Runnable() {
                    @Override public void run() { worker(); }
                }, "bdpDs4Hid");
                th.setDaemon(true);
                th.start();
            } catch (Throwable t) {
                Log.w(TAG, "thread: " + t);
            }
            Log.i(TAG, "iniciado");
        }
    }

    static void vibrate(int small, int large, int durMs, int argb) {
        if (argb != 0) setLed(argb);
        small = clamp255(small);
        large = clamp255(large);
        if (small <= 4 && large <= 4) {
            stop();
            return;
        }
        sVibSmall = small;
        sVibLarge = large;
        long end = SystemClock.elapsedRealtime() + (durMs < 30 ? 30 : durMs);
        if (end > sVibEnd) sVibEnd = end;
    }

    static void setLed(int argb) {
        int r = (argb >> 16) & 0xff;
        int g = (argb >> 8) & 0xff;
        int b = argb & 0xff;
        if (r == sLedR && g == sLedG && b == sLedB) return;
        sLedR = r;
        sLedG = g;
        sLedB = b;
        sLedDirty = true;
    }

    static void stop() {
        sVibSmall = 0;
        sVibLarge = 0;
        sVibEnd = 0;
    }

    private static int clamp255(int v) {
        if (v < 0) return 0;
        if (v > 255) return 255;
        return v;
    }

    private static void worker() {
        while (true) {
            try {
                long now = SystemClock.elapsedRealtime();
                if (!sHidReady && now >= sNextHidTry) {
                    sNextHidTry = now + 2000;
                    tryInitHid();
                }
                int small = 0, large = 0;
                if (now < sVibEnd) {
                    small = sVibSmall;
                    large = sVibLarge;
                }
                boolean active = small > 0 || large > 0;
                if (sHidReady) {
                    boolean need = false;
                    if (active) need = true;
                    else if (sMotorsOn) need = true;
                    else if (sLedDirty) need = true;
                    if (need) {
                        boolean ok = sendHid(small, large);
                        if (ok) {
                            sHidFails = 0;
                            sLedDirty = false;
                            sMotorsOn = active;
                            if (active != sWasActive || !sLastSendOk) {
                                Log.i(TAG, "HID ok small=" + small + " large=" + large
                                        + " led=" + sLedR + "," + sLedG + "," + sLedB
                                        + " active=" + active);
                                sWasActive = active;
                                sLastSendOk = true;
                            } else if (now - sLastLog >= 4000) {
                                sLastLog = now;
                                Log.i(TAG, "HID latido small=" + small + " large=" + large);
                            }
                        } else {
                            int fails = sHidFails + 1;
                            sHidFails = fails;
                            if (sLastSendOk || fails == 1) {
                                sLastSendOk = false;
                                Log.w(TAG, "HID fallo small=" + small + " large=" + large + " fails=" + fails);
                            }
                            if (fails >= 80) dropHid("fallo repetido");
                        }
                    } else if (!active && sWasActive) {
                        sWasActive = false;
                    }
                }
            } catch (Throwable t) {
                Log.w(TAG, "worker: " + t);
            }
            try {
                Thread.sleep(32);
            } catch (InterruptedException e) {
                return;
            }
        }
    }

    private static boolean isDs4Name(String name) {
        if (name == null) return false;
        String n = name.toLowerCase(Locale.ROOT);
        return n.contains("dualshock") || n.contains("wireless controller")
                || n.contains("dualsense") || n.contains("sony") || n.contains("ps4");
    }

    private static BluetoothDevice findDevice(BluetoothAdapter adapter) {
        BluetoothDevice ds4 = null;
        try {
            Set<BluetoothDevice> bonded = adapter.getBondedDevices();
            if (bonded != null) {
                for (BluetoothDevice d : bonded) {
                    if (d == null) continue;
                    String addr = d.getAddress();
                    if (TARGET_MAC.equalsIgnoreCase(addr)) return d;
                    if (ds4 == null) {
                        try {
                            if (isDs4Name(d.getName())) ds4 = d;
                        } catch (Throwable t) {
                        }
                    }
                }
            }
        } catch (Throwable t) {
        }
        if (ds4 != null) return ds4;
        try {
            return adapter.getRemoteDevice(TARGET_MAC);
        } catch (Throwable t) {
            return null;
        }
    }

    private static void tryInitHid() {
        Context ctx = sApp;
        if (ctx == null) return;
        try {
            BluetoothManager bm = (BluetoothManager) ctx.getSystemService("bluetooth");
            BluetoothAdapter adapter = bm != null ? bm.getAdapter() : null;
            if (adapter == null) { logDropOnce("BluetoothAdapter nulo"); return; }
            if (!adapter.isEnabled()) { logDropOnce("Bluetooth apagado"); return; }
            BluetoothDevice dev = findDevice(adapter);
            if (dev == null) { logDropOnce("mando no encontrado"); return; }
            final Object[] holder = new Object[1];
            final CountDownLatch latch = new CountDownLatch(1);
            BluetoothProfile.ServiceListener listener = new BluetoothProfile.ServiceListener() {
                @Override public void onServiceConnected(int profile, BluetoothProfile proxy) {
                    holder[0] = proxy;
                    latch.countDown();
                }
                @Override public void onServiceDisconnected(int profile) {
                }
            };
            boolean asked = adapter.getProfileProxy(ctx, listener, HID_HOST);
            if (!asked) { logDropOnce("getProfileProxy devolvio false"); return; }
            if (!latch.await(4, TimeUnit.SECONDS)) { logDropOnce("timeout esperando HID_HOST"); return; }
            Object proxy = holder[0];
            if (proxy == null) { logDropOnce("proxy HID_HOST nulo"); return; }
            Method m = null;
            try {
                m = proxy.getClass().getMethod("sendData", BluetoothDevice.class, String.class);
                m.setAccessible(true);
            } catch (Throwable t) {
                Log.w(TAG, "reflexion sendData no disponible: " + t);
            }
            sAdapter = adapter;
            sDevice = dev;
            sProxy = proxy;
            sSendMethod = m;
            sHidFails = 0;
            sMotorsOn = false;
            sWasActive = false;
            sLastSendOk = false;
            sLedDirty = true;
            sHidReady = true;
            sLastDropMsg = null;
            Log.i(TAG, "HID listo mando=" + dev.getAddress() + " nombre=" + safeName(dev)
                    + " reflexion=" + (m != null));
            if (!sDidPulse) {
                sDidPulse = true;
                sVibSmall = 0;
                sVibLarge = 110;
                sVibEnd = SystemClock.elapsedRealtime() + 260;
                Log.i(TAG, "pulso de confirmacion enviado");
            }
        } catch (Throwable t) {
            logDropOnce("HID init: " + t);
        }
    }

    private static String safeName(BluetoothDevice d) {
        try {
            return String.valueOf(d.getName());
        } catch (Throwable t) {
            return "?";
        }
    }

    private static void logDropOnce(String msg) {
        if (!msg.equals(sLastDropMsg)) {
            sLastDropMsg = msg;
            Log.i(TAG, msg);
        }
    }

    private static void dropHid(String why) {
        Log.w(TAG, "HID no disponible: " + why);
        Object proxy = sProxy;
        BluetoothAdapter adapter = sAdapter;
        sHidReady = false;
        sHidFails = 0;
        sProxy = null;
        sDevice = null;
        sSendMethod = null;
        sMotorsOn = false;
        sWasActive = false;
        sLastSendOk = false;
        if (proxy != null && adapter != null) {
            try {
                adapter.closeProfileProxy(HID_HOST, (BluetoothProfile) proxy);
            } catch (Throwable t) {
            }
        }
    }

    private static byte[] buildReport(int small, int large) {
        byte[] r = new byte[REPORT_LEN];
        r[0] = 0x11;
        r[1] = (byte) 0xC0;
        r[3] = 0x07;
        r[4] = 0x04;
        r[6] = (byte) clamp255(small);
        r[7] = (byte) clamp255(large);
        r[8] = (byte) sLedR;
        r[9] = (byte) sLedG;
        r[10] = (byte) sLedB;
        byte[] buf = new byte[75];
        buf[0] = (byte) 0xA2;
        System.arraycopy(r, 0, buf, 1, 74);
        CRC32 crc = new CRC32();
        crc.update(buf, 0, 75);
        long c = crc.getValue();
        r[74] = (byte) (c & 0xff);
        r[75] = (byte) ((c >>> 8) & 0xff);
        r[76] = (byte) ((c >>> 16) & 0xff);
        r[77] = (byte) ((c >>> 24) & 0xff);
        return r;
    }

    private static String toHex(byte[] b) {
        char[] h = "0123456789abcdef".toCharArray();
        char[] out = new char[b.length * 2];
        for (int i = 0; i < b.length; i++) {
            int v = b[i] & 0xff;
            out[i * 2] = h[v >>> 4];
            out[i * 2 + 1] = h[v & 0x0f];
        }
        return new String(out);
    }

    private static boolean sendHid(int small, int large) {
        Object proxy = sProxy;
        BluetoothDevice dev = sDevice;
        Method m = sSendMethod;
        if (proxy == null || dev == null) return false;
        try {
            byte[] r = buildReport(small, large);
            String hex = toHex(r);
            boolean ok = nativeSendData(proxy, dev, hex);
            if (!ok && m != null) {
                try {
                    Object res = m.invoke(proxy, dev, hex);
                    ok = Boolean.TRUE.equals(res);
                } catch (Throwable t) {
                }
            }
            return ok;
        } catch (Throwable t) {
            return false;
        }
    }
}
