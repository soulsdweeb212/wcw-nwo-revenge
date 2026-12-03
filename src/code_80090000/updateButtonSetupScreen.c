/* @header
 * updateButtonSetupScreen  (originally func_800AE680)
 * VRAM 0x800AE680 | ROM 0x5ADF0 | size 0x3FC
 * asm: asm/nonmatchings/code_80090000/updateButtonSetupScreen.s
 */
#include "common.h"

/* updateButtonSetupScreen: runs one frame of the screen where up to four players choose which button does which
 * action (menu 10, one element per controller; func_800AC144 calls it while menu 10 is current, and func_800AE5C4
 * opens it with every cursor on the exit row). Each player has a cursor (D_800E7BF0[i]) on 10 rows: on row 0, A puts
 * the default layout back (func_800A8F98 copies D_800CCB04); row 1 is the exit; rows 2 to 9 are the 8 actions. Up
 * and down (D_800EA0C8) move the cursor, wrapping round. On an action row, pressing A, B, L, R, C-up, C-down, C-left or
 * C-right gives that button to the action, and the action that had the button takes the old one, so no button is
 * used twice. The layouts are 8 bytes per player in D_8007E8C0 + 0x48 (9 bytes apart; the view below calls them
 * name). Start, or B on row 0, sends the cursor to the exit row. A player with no controller (from D_800D5F1C on)
 * counts as finished. Each player whose screen changed gets its 11 lines of text rebuilt in D_800E9F98[i] (the
 * loop of 11 here is that text, not a menu's elements). When every player is on the exit row and one presses A, B
 * or Start, all four layouts are written to the menus' copy of the save (D_800DCFB8; func_800BAC58, 4 bits per
 * button), func_800B9F18 writes the options there too, and the answer 0x200 goes back to the previous menu
 * (goBackToPreviousMenu). */

#ifdef TARGET_PC
/* PC: the menus and their elements hold addresses, so they are common.h's Nw2Menu and Nw2MenuEl, which El follows
 * (the assert checks). D_800E8E74 is D_800E8230[10].el: the label has no PC symbol, and the PC reads the menu by field
 * name. */
typedef struct { u8 pad0[0x22]; u16 f22; u8 pad24[sizeof(Nw2MenuEl) - 0x24]; } El;
_Static_assert(offsetof(El, f22) == offsetof(Nw2MenuEl, f22) && sizeof(El) == sizeof(Nw2MenuEl),
               "El must follow common.h's Nw2MenuEl");
#else
typedef struct { u8 pad0[0x22]; u16 f22; u8 pad24[0x148 - 0x24]; } El;
#endif
typedef struct { u8 pad0[0x48]; u8 name[4][9]; } Names;
typedef struct { u8 pad0[6]; u16 btn; u8 pad8[4]; } Pad;
#ifdef TARGET_PC
extern Nw2Menu D_800E8230[];
#else
extern El *D_800E8E74;
#endif
extern s16 D_80038A90;
extern s32 D_800E9F98[4][16];
extern Names D_8007E8C0;
extern s32 D_800E79A0[];
extern s32 D_800E7BF0[];
extern s32 D_800D5F1C;
extern u16 D_800EA0C8[];
extern volatile Pad D_8006E178[]; /* controller state, read fresh each time */
void func_8000DEE4(s32);
void func_800A8F98(s32);
void func_800BAC58(u8 *, s32);
void func_800B9F18(void);

s32 updateButtonSetupScreen(void) {
    s32 ret;
    El *e;
    s32 left = 4;
    s32 i, k, n, m, snd, ch, old;
    s32 ok[4];
    s32 pad[4]; /* placeholder: the ROM has 16 unused bytes above ok[] */
    s32 *p;
    u16 b;

#ifdef TARGET_PC
    e = (El *)D_800E8230[10].el; /* PC: by name (see above) */
#else
    e = D_800E8E74;
#endif
    ret = D_80038A90;
    for (i = 0; i < 4; i++, e++) {
        ok[i] = 0;
        k = D_800E7BF0[i];
        snd = -1;
        if (i >= D_800D5F1C) {
            left--;
            D_800E7BF0[i] = 1;
            D_800E79A0[i] = 0;
            ok[i] = 1;
            continue;
        }
        b = D_800EA0C8[i];
        if (b & 0xC00) {
            if (b & 0x400) {
                D_800E7BF0[i] = k + 1;
            } else {
                D_800E7BF0[i] = k - 1;
            }
            if (D_800E7BF0[i] < 0) {
                D_800E7BF0[i] = 9;
            }
            if (D_800E7BF0[i] >= 10) {
                D_800E7BF0[i] = 0;
            }
            if (k == D_800E7BF0[i]) {
                goto done;
            }
            snd = 0x401;
            ok[i] = 1;
        } else {
            b = D_8006E178[i].btn;
            if ((b & 0x1000) || (k <= 0 && (b & 0x4000))) {
                if (k == 1) {
                    left -= 2;
                } else {
                    snd = 0x401;
                    D_800E7BF0[i] = 1;
                    D_800E79A0[i] = 0;
                    ok[i] = 1;
                }
            } else {
                switch (D_800E7BF0[i]) {
                case 0:
                    if (D_8006E178[i].btn & 0x8000) {
                        func_800A8F98(i);
                        snd = 0x403;
                        ok[i] = 1;
                    }
                    break;
                case 1:
                    left--;
                    /* the do-while's loop notes keep `left--` ahead of the pad read (it goes in the beql slot) */
                    do {
                        if (D_8006E178[i].btn & 0xD000) {
                            left--;
                        }
                    } while (0);
                    break;
                default:
                    b = D_8006E178[i].btn;
                    if (b & 0x8000) {
                        ch = 0;
                    } else if (b & 0x4000) {
                        ch = 1;
                    } else if (b & 0x20) {
                        ch = 2;
                    } else if (b & 0x10) {
                        ch = 3;
                    } else if (b & 8) {
                        ch = 4;
                    } else if (b & 2) {
                        ch = 6;
                    } else if (b & 1) {
                        ch = 7;
                    } else {
                        ch = (b & 4) ? 5 : -1;
                    }
                    if (ch >= 0) {
                        n = D_800E7BF0[i] - 2;
                        old = D_8007E8C0.name[i][n];
                        D_8007E8C0.name[i][n] = ch;
                        for (m = 0; m < 8; m++) {
                            if (m != n && D_8007E8C0.name[i][m] == ch) {
                                D_8007E8C0.name[i][m] = old;
                                break;
                            }
                        }
                        ok[i] = 1;
                        snd = 0x408;
                    }
                    break;
                }
            }
        }
done:
        e->f22 = D_800E7BF0[i] - D_800E79A0[i];
        if (snd >= 0) {
            func_8000DEE4(snd);
        }
    }
    for (i = 0; i < 4; i++) {
        if (ok[i]) {
            s32 c, d;
            p = D_800E9F98[i];
            for (c = 0, d = D_800E79A0[i]; c < 11; c++, d++, p++) {
                *p = d << 4;
                if (d >= 2) {
                    *p = (d << 4) | D_8007E8C0.name[i][d - 2];
                }
            }
        }
    }
    if (left < 0) {
        func_8000DEE4(0x42A);
        func_800BAC58(D_8007E8C0.name[0], 0);
        func_800BAC58(D_8007E8C0.name[1], 1);
        func_800BAC58(D_8007E8C0.name[2], 2);
        func_800BAC58(D_8007E8C0.name[3], 3);
        func_800B9F18();
        ret = 0x200;
    }
    return ret;
}
