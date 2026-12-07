/* @header
 * updateEntitySetupAction  (originally func_8009DC18)
 * VRAM 0x8009DC18 | ROM 0x910B8 | size 0x148
 * asm: asm/nonmatchings/code_8009D7A0/updateEntitySetupAction.s
 */
#include "common.h"

void func_800D4270(void *);
void func_800D427C(void *,s16,s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares pickStanceAnimation */
s16 pickStanceAnimation(void *,s32,f32);
#endif
#ifdef TARGET_PC
/* PC: the parameter and return types of the definitions (docs/port.md, "Prototypes on PC"). */
void func_8000B728(s16);
#else
void func_8000B728(s8);
#endif
#ifdef TARGET_PC
/* PC: the parameter and return types of the definitions (docs/port.md, "Prototypes on PC"). */
void func_8000C784(s16);
#else
void func_8000C784(s8);
#endif
#ifdef TARGET_PC
/* On PC, the definition's types (func_800C2B8C.c): it reads w->id. See the call for what the PC passes. */
void func_800C2B8C(Wrestler *w);
#else
void func_800C2B8C(void);
#endif
void func_800A6BE0(void *,s32);
extern u8 D_800FADCE;
/* Two-step entity setup action (step). Step 0: reset the animation
 * system, pick the idle (0x1081, on the apron) or the boundary-derived animation, run the
 * 0x4000000000000/0x400000000 setup hooks, then advance. Step 1: when the
 * match is configured (D_800FADCE bit0), finish setup and switch to action 1. */
void updateEntitySetupAction(void) {
    switch (D_800EB408->step) {
    case 0:
        func_800D4270(D_800EB408);
        if (D_800EB408->flags&WR_FLAG_ON_APRON) func_800D427C(D_800EB408,0x1081,0);
        else func_800D427C(D_800EB408,pickStanceAnimation(D_800EB408,1,400.0f),0);
        if (D_800EB408->flags&0x4000000000000ULL) func_8000B728(D_800EB408->id);
        if (D_800EB408->flags&0x400000000ULL) func_8000C784(D_800EB408->id);
        D_800EB408->step++;
        break;
    case 1:
#ifdef TARGET_PC
        /* The N64 call passes no argument, but $a0 still holds D_800EB408, loaded at the top of the function to read
         * step; func_800C2B8C reads it as w. The PC passes D_800EB408 itself. */
        if (D_800FADCE&1) {func_800C2B8C(D_800EB408);func_800A6BE0(D_800EB408,1);}
#else
        if (D_800FADCE&1) {func_800C2B8C();func_800A6BE0(D_800EB408,1);}
#endif
        break;
    }
}
