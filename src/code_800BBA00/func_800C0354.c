/* @header
 * func_800C0354
 * VRAM 0x800C0354 | ROM 0xB37F4 | size 0x664
 * asm: asm/nonmatchings/code_800BBA00/func_800C0354.s
 */
#include "common.h"

extern s8 D_800FADB8;
#ifdef TARGET_PC
/* PC: port_decls.h declares D_8007C438 (the texture-cache table, void *[4][23]); the animation rows this file loads
 * at its +0x180 on the N64 are the PC variable D_8007C5B8. So the PC copy of this line leaves it out. */
extern u8 D_8007E228[],D_80070494[],D_80075468[],D_8007EF30[];
#else
extern u8 D_8007E228[],D_80070494[],D_80075468[],D_8007C438[],D_8007EF30[];
#endif
extern u16 D_800FADD0,D_800F99BA,D_800EB4C0,D_800E3AB4[],D_800E3970[];
extern u8 *D_80038A64[];
extern f64 D_800E58C8,D_800E58D0,D_800E58D8;
void func_8000DB90(s32,s32);
s32 func_8000DC50(s32,s32);
#ifndef TARGET_PC /* on PC, port.h declares the loader functions */
void func_80003684(void*,s32,void*);
#endif
void setUpWrestlerRecord(s32,s32,s32);
void func_800C2B8C(void*);
void func_800E1920(void*,s32);
void func_800D427C(void*,s16,s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares pickStanceAnimation */
s16 pickStanceAnimation(void*,s32,s32);
#endif
f32 func_800D63F0(void*,void*,s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D37C0 */
void func_800D37C0(void*,f32,void*);
#endif
s8 func_800D25D0(void*,f32);
void func_800D4AD0(void*);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D2B64 */
s32 func_800D2B64(void*,f32,u16,s32);
#endif
void translateEntityXZ(void*,void*);
void func_800C0354(void) {
    u16 mask; s16 anim; s32 mode; f32 speed; u8 buf[0x30];
    D_800FAF5C->flags |= 0x1000000000ULL;
    mask=D_800E3AB4[D_800FADB8];
    if (D_800FADD0 & (mask ^ 15)) return;
    D_800FADD0 |= mask;
    if (D_800FAF5C->step >= 5) D_800F99BA = D_800E3970[D_800FADB8] | 0x21; else D_800F99BA = 0x124;
    switch(D_800FAF5C->step) {
    case 0: if(D_800FAF5C->animFramesLeft<=0) D_800FAF5C->step++; break;
    case 1: {
        u16 v; s32 i; s32 lo; s32 j;
        func_8000DB90(D_800FADB8,0);
#ifdef TARGET_PC
        /* PC: a manager or valet the port has put on a select page comes in with the profile, moves and animations
         * it wrestles with (port.h, port_moves_from). The character table holds one pointer per bank, 8 bytes on
         * PC, so it is read by index: the N64's j, the bank times 4 (its pointers' size), would read between two
         * pointers for an odd bank and the wrong bank's list for an even one. */
        v=D_800FAF5C->nextCharacterId;
        if(port_moves_from((s16)v)!=0) v=port_moves_from((s16)v);
        lo=v&0xFF; j=(v&0xF00)>>6; i=lo-1;
        D_800EB4C0=((u16*)D_80038A64[j>>2])[i];
#else
        v=D_800FAF5C->nextCharacterId; lo=v&0xFF; j=(v&0xF00)>>6; i=lo-1;
        D_800EB4C0=*(u16*)(*(u8**)((u8*)D_80038A64+j)+i*2);
#endif
        func_80003684(buf,D_800EB4C0,D_80070494+0x10C+D_800FADB8*0x40);
        D_800FAF5C->step++; break;
    }
    case 2: func_80003684(buf+0x10,(u16)(D_800EB4C0+1),D_80075468+0x10+D_800FADB8*0x1A30); D_800FAF5C->step++; break;
#ifdef TARGET_PC
    /* PC: the player's row of animation ids, D_8007C5B8[D_800FADB8] (port_decls.h); the N64 computes it as
     * D_8007C438 + 0x180 + D_800FADB8 * 0x600. */
    case 3: func_80003684(buf+0x20,(u16)(D_800EB4C0+2),D_8007C5B8[D_800FADB8]); D_800FAF5C->step++; break;
#else
    case 3: func_80003684(buf+0x20,(u16)(D_800EB4C0+2),D_8007C438+0x180+D_800FADB8*0x600); D_800FAF5C->step++; break;
#endif
    case 4: if((func_8000DC50(D_800FADB8,(s16)D_800FAF5C->nextCharacterId)<<16)==0) D_800FAF5C->step++; break;
    case 5:
        func_8000DB90(D_800FADB8,1);
        if(D_8007E280&0x400) setUpWrestlerRecord(D_800FADB8,(s16)D_800FAF5C->nextCharacterId,1);
        D_800FAF5C->flags &= ~WR_FLAG_ZONE_MASK;
        if(D_800FAF5C->characterId==1) {
            D_800FAF5C->heading=0x800; D_800FAF5C->x=0; D_800FAF5C->z=0; D_800FAF5C->y=1500.0f; D_800FAF5C->flags|=WR_FLAG_IN_RING;
        } else {
            D_800FAF5C->heading=0x800; D_800FAF5C->x=0; D_800FAF5C->y=0; D_800FAF5C->z=1150.0f; D_800FAF5C->flags|=WR_FLAG_ON_FLOOR;
        }
        D_800F9D10[D_800FAF5C->partnerId].partnerId=(u8)D_800FADB8;
        if(D_8007E280&0x100) { D_800FAF5C->spirit=100; D_800FAF5C->flags|=WR_FLAG_SPECIAL; D_800FAF5C->flags|=0x20ULL; D_800FAF5C->flags|=WR_FLAG_CPU; }
        func_800E1920(D_800FAF5C,6);
        if(D_800FAF5C->characterId==1) { func_800D427C(D_800FAF5C,0x10DD,0); D_800FAF5C->step=8; }
        else {
            anim=pickStanceAnimation(D_800FAF5C,10,0); func_800D427C(D_800FAF5C,anim,0);
            speed=(f64)func_800D63F0(D_800FAF5C,0,2)*D_800E58C8;
#ifdef TARGET_PC
            /* PC: port_decls.h declares func_800D37C0 as its definition does, with the heading as an s32; the cast
             * to void * only matched this file's own declaration of it, which the PC build does not read. */
            func_800D37C0(D_800FAF5C->heading,speed,D_800FAF5C->moveDelta); D_800FAF5C->step++;
#else
            func_800D37C0((void*)D_800FAF5C->heading,speed,D_800FAF5C->moveDelta); D_800FAF5C->step++;
#endif
        }
        D_800FAF5C->stateTimer=0; break;
    case 6:
        D_800FAF5C->stateTimer++; if(D_800FAF5C->stateTimer==5) func_800C2B8C(D_800FAF5C);
        translateEntityXZ(D_800FAF5C,D_800FAF5C->moveDelta);
        if(!(*(u16*)(D_8007EF30+0x170)&0x400)) { if(func_800D25D0(D_800FAF5C,4.0f)!=-1) { func_800D427C(D_800FAF5C,pickStanceAnimation(D_800FAF5C,11,0),3); D_800FAF5C->step++; break; } }
        if(func_800D2B64(D_800FAF5C,4.0f,0,0xFFFFE)) { D_800FAF5C->flags=(D_800FAF5C->flags&~WR_FLAG_ON_FLOOR)|0xC0ULL; func_800D427C(D_800FAF5C,0xE7D,3); D_800FAF5C->step++; } break;
    case 8:
        D_800FAF5C->stateTimer++; if(D_800FAF5C->stateTimer==5) func_800C2B8C(D_800FAF5C);
        D_800FAF5C->y=D_800FAF5C->y-D_800E58D0;
        if(!(D_800FAF5C->y<D_800E58D8)) break;
        D_800FAF5C->y=90.0f;
        func_800D427C(D_800FAF5C,0x10DE,0); D_800FAF5C->step++; break;
    case 7: case 9: if(D_800FAF5C->animFramesLeft<=0) { D_800FADD0 &= ~D_800E3AB4[D_800FADB8]; func_800D4AD0(D_800FAF5C); func_800A6C48(D_800FAF5C,0x2B); } break;
    }
}
