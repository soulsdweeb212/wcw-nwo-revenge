/* @header
 * func_800A65E8
 * VRAM 0x800A65E8 | ROM 0x99A88 | size 0x1C8
 * asm: asm/nonmatchings/code_8009D7A0/func_800A65E8.s
 */
#include "common.h"

/* Two-state follow-up/victory handler for the active fighter (D_800EB408).
 * Step 0 re-issues the move (func_800D2B64) and sets pose 0xE7B. Step 1,
 * once the animation ends, releases the move and queues action 3,
 * then picks the win/taunt pose (0xE7B id 10 or 11 via pickStanceAnimation)
 * depending on D_800FABE6 bit 2, clearing flag 0x1000000 in the
 * first case. While moving it may face the nearest valid opponent
 * (func_800D26A0/func_800D2600). */
extern u16 D_800FABE6;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D2B64 */
s32 func_800D2B64(void *, f32, u16, s32);
#endif
void func_800D427C(void *, s16, s32);
void func_800D4AD0(void *);
void func_800D2600(void *, s32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares pickStanceAnimation */
s16 pickStanceAnimation(void *, s32, s32);
#endif
s8 func_800D26A0(void *, void *, s32);
void func_800A65E8(void) {
    s8 id;
    func_800D2B64(D_800EB408, 1.0f, 0, 2);
    switch (D_800EB408->step) {
    case 0:
        func_800D427C(D_800EB408, 0xE7B, 3);
        D_800EB408->step++;
        break;
    case 1:
        id = func_800D26A0(D_800FAF5C, 0, -1);
        if (id != -1 && !(D_800F9D10[id].flags & 0x400000ULL)) func_800D2600(D_800FAF5C, -1, 2.0f);
        if (D_800EB408->animFramesLeft <= 0) {
            func_800D4AD0(D_800EB408);
            func_800A6C48(D_800EB408, 3);
            if (D_800FABE6 & 4) {
                func_800D427C(D_800EB408, pickStanceAnimation(D_800EB408, 10, 0), 3);
                D_800EB408->step = 2;
                D_800EB408->flags &= ~0x1000000ULL;
            } else {
                func_800D427C(D_800EB408, pickStanceAnimation(D_800EB408, 11, 0), 3);
                D_800EB408->step = 3;
            }
        }
        break;
    }
}
