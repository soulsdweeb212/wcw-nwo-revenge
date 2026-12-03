/* @header
 * goBackToPreviousMenu  (originally func_800AA508)
 * VRAM 0x800AA508 | ROM 0x56C78 | size 0x65C
 * asm: asm/nonmatchings/code_80090000/goBackToPreviousMenu.s
 */
#include "common.h"

/* goBackToPreviousMenu: what the B button does in the menus. func_800AC144 calls it when the menu's answer is 0x200
 * and the history is not empty, and func_800AB3AC for event 0x425 (after dropping one more history entry). Each step
 * forward into a menu pushes the menu and the element it came from onto a history of 64 entries (D_800E7B68, menu |
 * element << 8; D_800E7CB8 counts them; the push is in func_800AAF5C). Going back takes the last entry, puts that
 * menu's cursor on that element, and returns the number of the menu that becomes current. First it tidies up after
 * the menu being left (D_80038A90): menu 9 runs func_800ADEF8, menus 4 and 0x13 clear D_800E8204 and D_800E8200[0],
 * menu 2 copies D_8007EF30 + 4 to D_800E9F70, and the select pages (0xD, 0xE) clear D_800E8200[D_800E6B7C]. Then, by
 * the menu returned to:
 * - menu 7: every player's chosen wrestler is cleared (-1), player 1 (D_8007FC30 = 0) chooses again, and element 3 of
 *   menu 20 draws 0x120F.
 * - a select page (0xD or 0xE): the previous player (D_8007FC30 - 1) chooses again, and element 3 of menu 20 draws
 *   that player (0x1200 | player). The page shown is the one holding that player's earlier wrestler
 *   (findIdSubTableIndex; in a Cruiserweight championship the cup's own pages first), and the cursor goes onto that
 *   wrestler: func_800B11BC gives its list position, and the place is the position + 1, so element 10, the picture,
 *   shows it. A player after the first has the earlier choice marked as undone (its id made negative). If the select
 *   pages were already in use, a player of the other team gets the page slid in again (setUpSelectPage -1 and +1), a
 *   player whose wrestler is on another page gets the other menu, and otherwise the page stays. Coming from another
 *   menu, menu 0xD is set up in place, and in a championship entries 2 to 15 of the player table are reset
 *   (func_800A9E74).
 * - menu 0xC: if the element returned to has a description whose f12 is 0xB, the player becomes D_8007EF30 + 0xC,
 *   func_800AEF28(0) runs and element 2 of menu 12 is shown; otherwise player 1, coming from another menu, runs
 *   func_800AEF28(1).
 * - menu 1, the main menu: func_800AD840 resets the setup (page 1, first place, player 1, the two select menus'
 *   cursors, empty history) and func_800A9108 runs.
 * A menu that becomes current starts with the slide offset 0x88 and the speed 0x10. */

typedef struct { u8 pad0[0x12]; s16 f12; } Sub;
#ifdef TARGET_PC
/* PC: the menus and their elements hold addresses, so they are common.h's Nw2Menu and Nw2MenuEl, which these views
 * follow (the asserts check). */
typedef struct {
    u8 pad0[8];
    s16 f8;
    u16 flags;
    u8 padC[8];
    s16 f14;
    u8 pad16[0xA];
    s16 f20;
    u16 f22;
    Sub *f24;
    u8 pad30[sizeof(Nw2MenuEl) - 0x30];
} El;
_Static_assert(offsetof(El, f8) == offsetof(Nw2MenuEl, f8) && offsetof(El, flags) == offsetof(Nw2MenuEl, fA) &&
                   offsetof(El, f14) == offsetof(Nw2MenuEl, f14) && offsetof(El, f20) == offsetof(Nw2MenuEl, f20) &&
                   offsetof(El, f22) == offsetof(Nw2MenuEl, f22) && offsetof(El, f24) == offsetof(Nw2MenuEl, def) &&
                   sizeof(El) == sizeof(Nw2MenuEl),
               "El must follow common.h's Nw2MenuEl");
typedef struct {
    void *items;
    s16 cur;
    u8 pad6[8];
    s16 fE;
    u8 pad10[2];
    s16 f12;
    El *el;
    u8 pad20[sizeof(Nw2Menu) - 0x20];
} Menu;
_Static_assert(offsetof(Menu, cur) == offsetof(Nw2Menu, cur) && offsetof(Menu, fE) == offsetof(Nw2Menu, fE) &&
                   offsetof(Menu, f12) == offsetof(Nw2Menu, f12) && offsetof(Menu, el) == offsetof(Nw2Menu, el) &&
                   sizeof(Menu) == sizeof(Nw2Menu),
               "Menu must follow common.h's Nw2Menu");
#else
typedef struct {
    u8 pad0[8];
    s16 f8;
    u16 flags;
    u8 padC[8];
    s16 f14;
    u8 pad16[0xA];
    s16 f20;
    u16 f22;
    Sub *f24;
    u8 pad28[0x148 - 0x28];
} El;
typedef struct {
    void *items;
    s16 cur;
    u8 pad6[8];
    s16 fE;
    u8 pad10[2];
    s16 f12;
    El *el;
    u8 pad18[0x138 - 0x18];
} Menu;
#endif
typedef struct { s16 f4C; s16 f4E; u8 f50; u8 pad51; u8 f52; u8 pad53; u8 b[8]; } Pl;
typedef struct { u8 pad0[6]; u16 f6; } Opt;
typedef struct { u8 *p; u16 n; u16 c; } L;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u16 mode;
    u8 padA[2];
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    u8 pad14[0x18];
#ifdef TARGET_PC
    u32 f2C; /* PC: D_8007EF30 keeps its N64 layout, so its addresses are handles (port.h) */
#else
    L *f2C;
#endif
#ifdef TARGET_PC
    u32 f30;
#else
    Opt *f30;
#endif
    u8 pad34[0x18];
    Pl pl[0xCB];
} Game;
typedef struct { u8 b[8]; u8 pad[8]; } X;

extern s16 D_80038A90;
extern s16 D_800E7CB8;
extern u16 D_800E7B68[];
extern Game D_8007EF30;
extern s32 D_8007FC30; /* right after D_8007EF30 */
#define XX ((X *)((u8 *)&D_8007EF30 + 0x54))
extern Menu D_800E8230[];
extern s32 D_800E8204, D_800E8200[], D_800E9F70, D_800E6B7C, D_800E7934, D_800EA31C;
extern s16 D_800E9F7C;
extern L lookupSubTables[];

void func_800B5704(s32);
void func_800ADEF8(void);
void setUpSelectPage(s32, s32);
void func_800A9E74(s32, s32, s32, s32, s32);
s32 findIdSubTableIndex(s32);
s32 func_800B11BC(s32, s32);
void func_800A9108(void);
void func_800A9210(s32);
void func_800AEF28(s32);
void func_800AD840(void);

static inline s32 team(s32 x) {
    if (D_8007EF30.mode & 0x90) {
        return x;
    }
    return x / 2;
}

static inline void setId(s32 id) {
    D_8007EF30.f10 = findIdSubTableIndex(id);
    D_8007EF30.fE = func_800B11BC(D_8007EF30.f10, D_8007EF30.pl[D_8007FC30].f4E);
}

s32 goBackToPreviousMenu(Menu *m) {
    u16 e;
    s32 cur;
    Menu *p;
    El *el;
    s32 n, i, old;

    if (D_800E7CB8 > 0) {
        D_800E7CB8--;
    }
    e = D_800E7B68[D_800E7CB8];
    cur = e & 0xFF;
    p = &D_800E8230[cur];
    n = e >> 8;
    el = &p->el[n];
    p->cur = n;
    func_800B5704(cur);

    switch (D_80038A90) {
    case 9:
        func_800ADEF8();
        break;
    case 4:
    case 0x13:
        D_800E8204 = -1;
        D_800E8200[0] = -1;
        break;
    case 2:
        D_800E9F70 = D_8007EF30.f4;
        break;
    case 0xD:
    case 0xE:
        D_800E8200[D_800E6B7C] = -1;
        break;
    }
    D_800E9F7C = 0;

    switch (cur) {
    case 7:
        for (i = 3; i >= 0; i--) {
            D_8007EF30.pl[i].f4E = -1;
        }
        D_8007FC30 = 0;
        D_800E8230[20].el[3].f20 = 0x120F;
        break;
    case 0xD:
    case 0xE:
        old = D_8007FC30;
        el->f14 = 0xFF;
        el->f8 = 0;
        D_8007FC30 = old - 1;
        D_800E8230[20].el[3].f20 = D_8007FC30 | 0x1200;
        if (D_80038A90 == 0xD || D_80038A90 == 0xE) {
            if (team(D_8007FC30) != team(old)) {
                cur = 0xD;
                D_800E7934 = 0;
                if (D_80038A90 == 0xD) {
                    setUpSelectPage(0xD, -1);
                    D_80038A90 = 0xE;
                }
                setUpSelectPage(0xE, 1);
            } else if (D_8007EF30.pl[D_8007FC30].f4C != D_8007EF30.f10) {
                D_800E7934 = 1;
                if (p == m) {
                    cur = 0xD;
                    if (D_80038A90 == 0xD) {
                        cur = 0xE;
                    }
                }
            } else {
                cur = D_80038A90;
            }
        } else {
            setUpSelectPage(0xD, 0);
            cur = 0xD;
            if (D_8007EF30.mode & 0x8000) {
                for (i = 1; i < 8; i++) {
                    func_800A9E74(i * 2, -1, -1, 0, 5);
                    func_800A9E74(i * 2 + 1, -1, -1, 0, 5);
                    XX[i * 2].b[0] = 0xFF;
                    XX[i * 2].b[5] = 0x32;
                    XX[i * 2].b[4] = 0x32;
                    XX[i * 2].b[3] = 0x32;
                    XX[i * 2].b[2] = 0x32;
                    XX[i * 2].b[1] = 0x32;
                    XX[i * 2].b[7] = 0;
                    XX[i * 2].b[6] = 0;
                    XX[i * 2 + 1].b[0] = 0xFF;
                    XX[i * 2 + 1].b[5] = 0x32;
                    XX[i * 2 + 1].b[4] = 0x32;
                    XX[i * 2 + 1].b[3] = 0x32;
                    XX[i * 2 + 1].b[2] = 0x32;
                    XX[i * 2 + 1].b[1] = 0x32;
                    XX[i * 2 + 1].b[7] = 0;
                    XX[i * 2 + 1].b[6] = 0;
                }
            }
        }
        p = &D_800E8230[cur];
#ifdef TARGET_PC
        /* PC: going back to an earlier player's choice, the Cruiserweight championship looks for the wrestler on its
         * own two pages first (the 0x1000 mark: findIdSubTableIndex searches tables 12 down to 0). With the port's
         * setting (port.h, port_cruiserweight_all_groups), it looks on the 9 pages, as the other titles do. */
        if ((D_8007EF30.mode & 0x8000) && (((Nw2Cup *)SLOT_TO_PTR(D_8007EF30.f30))->flags & 0x2000) &&
            !port_cruiserweight_all_groups()) {
#else
        if ((D_8007EF30.mode & 0x8000) && (D_8007EF30.f30->f6 & 0x2000)) {
#endif
            setId((s16)(D_8007EF30.pl[D_8007FC30].f4E | 0x1000));
        } else {
            setId(D_8007EF30.pl[D_8007FC30].f4E);
        }
#ifdef TARGET_PC
        D_8007EF30.f2C = PTR_TO_SLOT(&lookupSubTables[D_8007EF30.f10]);
#else
        D_8007EF30.f2C = &lookupSubTables[D_8007EF30.f10];
#endif
        if (D_8007FC30 == 0) {
            func_800A9108();
        } else if (D_8007EF30.pl[D_8007FC30].f4E > 0) {
            D_8007EF30.pl[D_8007FC30].f4E = -D_8007EF30.pl[D_8007FC30].f4E;
        }
        setUpSelectPage(cur, 0);
        func_800A9210(D_800E7934);
        p->cur = D_8007EF30.fE + 1;
        p->el[10].f22 = p->el[p->cur].f22;
        if (D_8007EF30.mode & 0x60) {
            D_800EA31C = D_8007FC30 & 2;
        } else {
            D_800EA31C = D_8007FC30;
        }
        D_800E9F7C = 1;
        break;
    case 0xC:
        if (el->f24->f12 == 0xB) {
            D_8007FC30 = D_8007EF30.fC;
            func_800AEF28(0);
            D_800E8230[12].el[2].flags &= ~1;
        } else if (D_80038A90 != 0xC && D_8007FC30 == 0) {
            func_800AEF28(1);
        }
        break;
    case 1:
        func_800AD840();
        D_800E7CB8 = 0;
        func_800A9108();
        break;
    }
    if (cur != D_80038A90) {
        D_800E8230[cur].fE = 0x88;
        D_800E8230[cur].f12 = 0x10;
    }
    return cur;
}
