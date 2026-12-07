/* @header
 * func_800C78F0
 * VRAM 0x800C78F0 | ROM 0xBAD90 | size 0x57C
 * asm: asm/nonmatchings/code_800BBA00/func_800C78F0.s
 */
#include "common.h"

extern f32 D_800F9B0C;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F9B14 (an s32: the heading) */
extern volatile s32 D_800F9B14;
#endif
extern s8 D_800FADB8;
extern u8 D_800FACF8[];
extern s32 D_800EB520[];

s32 func_800D35B0(s32, s32);
void func_800D427C(void *, s16, s32);
void func_800D3E40(void *, void *, s32, void *);
void func_800D4AD0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares pickStanceAnimation and func_800D5438 */
s16 pickStanceAnimation(void *, s32, f32);
s16 func_800D5438(void *, s32);
#endif
s16 func_800D7128(void *, void *, void *, void *);
void beginEntityActionA8D8C(void *);
s32 func_800A7240(void *, s32, s32, u64);
s32 stepEntityXZQuadraticSpline(void *, void *);

void func_800C78F0(void) {
    switch (D_800FAF5C->step) {
    case 0:
        do { D_800FAF5C->flags |= 0x1000000000ULL; } while (0);
        func_800D427C(D_800FAF5C, pickStanceAnimation(D_800FAF5C, 0, D_800F9B0C), 3);
        D_800FAF5C->step++;
        break;
    case 1: {
        s32 s1;
        f32 vec[3];
        f32 buf[3];
        D_800FAF5C->flags |= 0x1000000000ULL;
        { s32 h = *(volatile s32 *)&D_800F9B00->heading; s1 = func_800D3684(h, D_800F9B14); }
        if (D_800F9B00->flags & 0x200000) {
            if (s1 < 0) { vec[0] = -90.0f; s1 = 0x400; }
            else { vec[0] = 90.0f; s1 = -0x400; }
            vec[2] = 0.0f;
        } else {
            if (s1 < 0) { vec[0] = -90.0f; s1 = 0x400; }
            else { vec[0] = 90.0f; s1 = -0x400; }
            vec[2] = 10.0f;
        }
        func_800D3E40(&D_800F9B00->jointA[1], vec, D_800F9B00->heading, buf);
        func_800D7128(D_800F9B00, D_800FAF5C, buf, D_800FACF8 + D_800FADB8 * 0x30);
        D_800EB520[D_800FADB8] = func_800D35B0(D_800F9B00->heading, s1);
        D_800FAF5C->step++;
    }

    case 2: {
        s32 s0;
        D_800FAF5C->flags |= 0x1000000000ULL;
        func_800D2C68(D_800FAF5C, D_800F9B00, 2.0f, D_800FACF8 + D_800FADB8 * 0x30, 2);
        s0 = stepEntityXZQuadraticSpline(D_800FAF5C, D_800FACF8 + D_800FADB8 * 0x30) << 24;
        s0 >>= 24;
        s0 += (s8)func_800A7240(D_800FAF5C, D_800EB520[D_800FADB8], 0x38, 0);
        s0 <<= 16;
        s0 >>= 16;
        if (s0 == 2) {
            if (func_800D3684(D_800F9B00->heading, D_800F9B14) < 0) {
                s0 = (D_800F9B00->flags & 0x200000) ? 0xF4C : 0xF42;
            } else {
                s0 = (D_800F9B00->flags & 0x200000) ? 0xF4A : 0xF44;
            }
            func_800D427C(D_800FAF5C, s0, 2);
            D_800FAF5C->pairSignals |= 1;
            D_800FAF5C->step++;
        }
        break;
    }
    case 3: {
        s16 s0;
        func_800D2BAC(D_800FAF5C, D_800F9B00, 2.0f, 2);
        if (D_800FAF5C->animFramesLeft > 0) break;
        if (D_800FAF5C->pairSignals & 2) {
            switch (D_800FAF5C->animId) {
            case 0xF42: s0 = 0xF53; break;
            case 0xF44: s0 = 0xF55; break;
            case 0xF4A: s0 = 0xF57; break;
            case 0xF4C: s0 = 0xF59; break;
            }
            func_800D427C(D_800FAF5C, s0, 1);
        } else {
            func_800D427C(D_800FAF5C, D_800FAF5C->animId + 4, 0);
        }
        D_800FAF5C->step++;
        break;
    }
    case 4:
        func_800D2BAC(D_800FAF5C, D_800F9B00, 2.0f, 2);
        if (D_800FAF5C->animFramesLeft > 0) break;
        func_800D4AD0(D_800FAF5C);
        if (D_800FAF5C->animId == 0xF57 || D_800FAF5C->animId == 0xF59) {
            func_800D427C(D_800FAF5C, 0xE8E, 1);
            D_800FAF5C->step++;
        } else {
            if (D_800FAF5C->animId < 0xF53) func_800A6C48(D_800FAF5C, 0x2B);
            else beginEntityActionA8D8C(D_800FAF5C);
            { Wrestler *o = D_800FAF5C; o->attached[0] = -1; o->flags &= ~WR_FLAG_PAIR_LEADER; }
        }
        break;
    case 5:
        func_800D427C(D_800FAF5C, func_800D5438(D_800F9B00, 1), 1);
        break;
    }
}
