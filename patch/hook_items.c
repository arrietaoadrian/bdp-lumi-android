// Objetos infinitos de Luminescent: TMs y Everlasting Candy no se consumen.
// Engancha ItemWork::SubItem (0x12b670c) desde patch_final.py.

typedef int i32;

extern char tramp_subitem[] __asm__("tramp_subitem");
extern i32 item_iswazamachine(i32 itemno);

// ID de "Everlasting Candy" en la tabla de objetos de Luminescent (indice 1293).
#define ITEM_EVERLASTING_CANDY 1293

__attribute__((section(".cave3"))) int hook_subitem(i32 itemno, i32 num) {
    if (itemno == ITEM_EVERLASTING_CANDY) return 0;
    if (item_iswazamachine(itemno)) return 0;
    return ((int (*)(i32, i32))tramp_subitem)(itemno, num);
}
