/*
 * clear.c - Clear the console screen
 *
 * Unix V6 x86 Port
 * Built-in shell helper to clear the VGA/serial console.
 */

extern void vga_clear(void);

/*
 * builtin_clear - Blank the display
 */
void builtin_clear(void) {
    vga_clear();
}
