// Objetos infinitos de Luminescent: TMs y Everlasting Candy no se consumen.
// Engancha ItemWork::SubItem (0x12b670c) desde patch_final.py.

typedef int i32;

extern int __android_log_print(int prio, const char *tag, const char *fmt, ...);
extern char tramp_subitem[] __asm__("tramp_subitem");
extern i32 item_iswazamachine(i32 itemno);

// ID de "Caramelos Eternos" (Everlasting Candy) en la ItemTable de Luminescent 2.2F/Latam.
#define ITEM_EVERLASTING_CANDY 1825

__attribute__((section(".cave3"))) int hook_subitem(i32 itemno, i32 num) {
    if (itemno == ITEM_EVERLASTING_CANDY) {
        __android_log_print(4, "BDPHook", "inf item %d", itemno);
        return 0;
    }
    if (item_iswazamachine(itemno)) {
        __android_log_print(4, "BDPHook", "inf item %d", itemno);
        return 0;
    }
    return ((int (*)(i32, i32))tramp_subitem)(itemno, num);
}
