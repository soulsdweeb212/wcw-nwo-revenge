/* @header
 * pickStanceAnimation  (originally func_800D4D44)
 * VRAM 0x800D4D44 | ROM 0xC81E4 | size 0x6F4
 * asm: asm/nonmatchings/code_800BBA00/pickStanceAnimation.s
 */
#include "common.h"

extern s16 D_800E3E70[];
extern s16 D_800E3E80[];
extern s16 D_800E3E90[];
extern s16 D_800E3EA0[];
extern s16 D_800E3EB0[];
extern s16 D_800E3EC0[];
extern s16 D_800E3ED0[];
extern s16 D_800E3EE0[];
extern s16 D_800E3EF0[];
extern s16 D_800E3F00[];
extern s16 D_800E3F10[];
extern s16 D_800E3F18[];
extern s8 D_800FADB9[];
extern s16 func_800BF1E0(void *, s32);

/* The 64-bit ability bits at +0x38 of the character profile (profile fields are not mapped yet). */
#define PROFILE_BITS(w) (*(u64 *)((w)->profile + 0x38))

/* Picks the animation a wrestler plays for one of its everyday actions: standing, turning, reacting to a hit, and a
 * few more. The caller passes the action and plays the animation id that comes back (func_800D427C).
 *
 * Its stance. Each profile marks one stance in its ability word (profile +0x38, docs/profiles.md): one of the bits
 * 0x4, 0x8, 0x10, 0x20, 0x40, 0x80 or 0x100, and the highest one set counts. Managers have 0x80 and valets 0x100. The
 * stance picks the column of the animation tables below, so each stance stands, turns and sells a hit in its own way,
 * managers and valets too.
 *
 * The actions:
 * - 0 and 1: the two standing stances (tables D_800E3E70 and D_800E3E80). `distance` is the distance to the opponent
 *   (D_800F9B0C; the match start passes 400). Closer than 350 the wrestler stands ready to fight; farther than 355 it
 *   stands relaxed (animations 0xE72 and 0xE73); in between it keeps the relaxed one it already has, so it does not
 *   flicker between the two. When the body part the game marked as its weakest (D_800FADB9) is below 25, it stands
 *   holding that part instead (tables D_800E3F10 and D_800E3F18, one animation per body part).
 * - 2: back to its stance after a hit (D_800E3EA0).
 * - 3 to 8: how it reacts when it is hit (tables D_800E3EB0 to D_800E3F00). updateEntityActionStateA30FC picks one of
 *   the six from the hit's bits: 3, 4 or 5 for one family of hits and 6, 7 or 8 for the other, by which of three hit
 *   bits (0x10000000, 0x20000000, 0x40000000) is set.
 * - 9: turning to a new direction; func_8009E624 turns the wrestler a little each frame while it plays. A valet has
 *   its own (0xE82), everyone else the common one (0xE6F).
 * - 10: the step after the turn (table D_800E3E90), which func_8009E624, func_800A13DC and func_800A67E8 play; a
 *   valet's own (0xE6E) while moveMode bit 0x20 is set.
 * - 11: the pose after a taunt or a move (func_800A65E8): a valet's own (0xE83); 0xE75 for a profile with mark 0x200
 *   or a character that takes double damage (flag 0x8); otherwise the common one (0xE70).
 * - 12: standing stance 1 again, with none of its variants (func_800A01B0).
 * On the apron (WR_FLAG_ON_APRON), 9, 10 and 11 have their own animations (0x108F to 0x1094). Two wrestler flags not
 * named yet (0x1000000000000 and 0x2000000000000) give fixed animations for 0, 1, 9, 10 and 11 (0x1003 to 0x102C).
 *
 * A manager or valet (wrestler flag 0x1, from its profile's "not a wrestler" mark, set by setUpWrestlerRecord) always
 * gets the plain standing stance: never the relaxed one and never the one that holds a hurt body part. */
s32 pickStanceAnimation(Wrestler *w, s16 action, f32 distance)
{
    s16 s1;
    s16 s2;

    if (PROFILE_BITS(w) & 4) s1 = 0;
    if (PROFILE_BITS(w) & 8) s1 = 1;
    if (PROFILE_BITS(w) & 0x10) s1 = 2;
    if (PROFILE_BITS(w) & 0x20) s1 = 3;
    if (PROFILE_BITS(w) & 0x40) s1 = 4;
    if (PROFILE_BITS(w) & 0x80) s1 = 5;
    if (PROFILE_BITS(w) & 0x100) s1 = 6;

    switch (action) {
    case 2: return D_800E3EA0[s1];
    case 3: return D_800E3EB0[s1];
    case 4: return D_800E3EC0[s1];
    case 5: return D_800E3ED0[s1];
    case 6: return D_800E3EE0[s1];
    case 7: return D_800E3EF0[s1];
    case 8: return D_800E3F00[s1];
    case 0:
        if (w->flags & 0x1000000000000ULL) {
            if (w->flags & 0x2000000000000ULL) return 0x100C;
            return 0x1004;
        }
        if (w->flags & 1) return D_800E3E70[s1];
        s2 = D_800FADB9[w->id];
        if (func_800BF1E0(w, s2) < 0x19) return D_800E3F10[s2];
        if (distance < 350.0) return D_800E3E70[s1];
        if (distance > 355.0) return 0xE72;
        {
            s32 v;
            v = w->animId;
            if ((v ^ 0xE73) == 0) return 0xE72;
            return D_800E3E70[s1];
        }
    case 1:
        if (w->flags & 0x1000000000000ULL) {
            if (w->flags & 0x2000000000000ULL) return 0x100B;
            return 0x1003;
        }
        if (w->flags & 1) return D_800E3E80[s1];
        s2 = D_800FADB9[w->id];
        if (func_800BF1E0(w, s2) < 0x19) return D_800E3F18[s2];
        if (distance < 350.0) return D_800E3E80[s1];
        if (distance > 355.0) return 0xE73;
        {
            s32 v;
            v = w->animId;
            if ((v ^ 0xE73) == 0) return 0xE73;
            return D_800E3E80[s1];
        }
    case 12: return D_800E3E80[s1];
    case 9:
        if (w->flags & WR_FLAG_ON_APRON) {
            if (w->flags & 0x8000000000ULL) return 0x1091;
            return 0x1092;
        }
        if (w->flags & 0x1000000000000ULL) {
            if (w->flags & 0x2000000000000ULL) return 0x1026;
            return 0x102A;
        }
        if (s1 == 6) return 0xE82;
        return 0xE6F;
    case 10:
        if (w->flags & WR_FLAG_ON_APRON) {
            if (w->flags & 0x8000000000ULL) return 0x108F;
            return 0x1090;
        }
        if (w->flags & 0x1000000000000ULL) {
            if (w->flags & 0x2000000000000ULL) return 0x1027;
            return 0x102B;
        }
        if (PROFILE_BITS(w) & 0x100) {
            if (w->moveMode & 0x20) return 0xE6E;
        }
        return D_800E3E90[s1];
    case 11:
        if (w->flags & WR_FLAG_ON_APRON) {
            if (w->flags & 0x8000000000ULL) return 0x1093;
            return 0x1094;
        }
        if (w->flags & 0x1000000000000ULL) {
            if (w->flags & 0x2000000000000ULL) return 0x1028;
            return 0x102C;
        }
        if (PROFILE_BITS(w) & 0x100) return 0xE83;
        if (PROFILE_BITS(w) & 0x200) return 0xE75;
        if (w->flags & 8) return 0xE75;
        return 0xE70;
    }
    return 0;
}
