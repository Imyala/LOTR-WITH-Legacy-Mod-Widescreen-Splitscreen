/*
 * padpin.c - War in the North widescreen patch: controller pin (1.9.4)
 * Copyright (c) 2026 Imyala.  MIT licence - see LICENSE.
 * Fork it, improve it, ship it in a mod pack, but keep Imyala in the credits,
 * link back to the original and/or the GitHub page, and if you release a
 * modified version say what you changed.
 *
 * WHAT IT REPLACES
 * The game's pad code (Patch 2: 0x1407a8fc0, run every frame) decides which
 * XInput index feeds pad slot 0 (player 1) and slot 1 (player 2) like this:
 *     slot 0 = lowest connected XInput index, slot 1 = the next one above it
 * and nothing remembers the answer.  On Steam every controller reaches the
 * game through Steam Input, so "the lowest index" is whatever order Steam is
 * presenting right now; when Steam renumbers two controllers the players
 * swap and stay swapped.
 *
 * WHAT THIS DOES
 * Steam Input gives every physical controller a handle that does not change
 * for the session.  This routine remembers the handle behind each slot (the
 * "pin") the first time two controllers are seen, and from then on hands each
 * slot the XInput index its own controller is on, wherever Steam has put it.
 *   - Both pinned controllers present        -> each slot follows its own.
 *   - One missing, two-player split screen   -> the slot waits for it; the
 *     other player's controller is NOT moved across.  After MISS_LIMIT frames
 *     a controller Steam has not seen before may take the empty slot over.
 *   - One missing, not in split screen       -> after MISS_LIMIT frames the
 *     pins are dropped and the game's own rule applies again.
 *   - Steam not running, a RawInput.dll gamepad in a slot, fewer than two pad
 *     slots, or controllers Steam Input has no handle for -> the game's own
 *     rule, reproduced exactly (stock: below).
 *
 * It is called from the widescreen patcher's thunk with the game's own
 * XInputGetState thunk and Steam context, so it has no imports, no globals
 * and no relocations: witn_patch.py embeds the compiled bytes as they are.
 *
 * Build (see build.sh):
 *   clang --target=x86_64-pc-windows-msvc -O1 -ffreestanding -fno-builtin
 *         -mgeneral-regs-only -fno-jump-tables -mno-stack-arg-probe -c padpin.c
 */
typedef unsigned long long u64;
typedef unsigned int u32;

#if defined(_WIN32) || defined(PADPIN_HOST_MSABI)
#define MSABI __attribute__((ms_abi))
#else
#define MSABI
#endif

struct pinstate {           /* lives in .wsave, zero-filled at load          */
    u64 pin[2];             /* 0x00 Steam Input handle pinned to slot 0 / 1   */
    int a[2];               /* 0x10 XInput index chosen for slot 0 / 1        */
    int fresh;              /* 0x18 a[1] was computed this frame, not served  */
    int hold;               /* 0x1c 1 = split screen with pins: no compaction */
    u32 miss;               /* 0x20 frames in a row with a pinned pad missing */
    u32 reserved;           /* 0x24                                           */
};

typedef u32 (MSABI *xi_fn)(u32 index, void *state);    /* XInputGetState      */
typedef void **(MSABI *ctx_fn)(void *ctx);             /* SteamInternal_ContextInit */
typedef u64 (MSABI *handle_fn)(void *self, int index); /* ISteamInput::GetControllerForGamepadIndex */

#define SLOT_SIZE   0xE0    /* one pad slot                                   */
#define SLOT_RAWPAD 0xC0    /* RawInput.dll gamepad (shared_ptr), 0 if none   */
#define SLOT_XINDEX 0xD0    /* XInput user index, -1 if none                  */
#define VEC_SIZE    0x10    /* pad vector: element count                      */
#define VT_HANDLE   0x130   /* SteamInput006 vtable: GetControllerForGamepadIndex */
#define MISS_LIMIT  120     /* frames (about 2 s at 60 fps)                   */

static inline u64 handle_of(void *steam, int j)
{
    handle_fn f = *(handle_fn *)(*(char **)steam + VT_HANDLE);
    return f(steam, j);
}

MSABI int padpin_pick(u32 slot, void **vec, xi_fn xi, struct pinstate *s,
                      void *ctx, ctx_fn ci, const int *count)
{
    char *base = (char *)*vec;
    u64 st[2];
    int j;

    if (slot == 0) {
        void **pp;
        void *steam;
        s->fresh = 0;
        s->hold = 0;
        pp = ci(ctx);
        steam = *pp;
        if (steam && *(u32 *)((char *)vec + VEC_SIZE) >= 2 &&
            *(u64 *)(base + SLOT_SIZE + SLOT_RAWPAD) == 0) {
            u64 p0 = s->pin[0], p1 = s->pin[1];
            u64 h0 = 0, h1 = 0, h2 = 0, h3 = 0, hj;
            u32 present = 0;
            int a0, a1, s0 = -1, s1 = -1, k0 = -1, k1 = -1;

            /* steady state: both pinned controllers still where they were */
            if (p0 && p1) {
                a0 = s->a[0];
                a1 = s->a[1];
                if ((u32)a0 < 4 && (u32)a1 < 4 && a0 != a1 &&
                    xi((u32)a0, st) == 0 && handle_of(steam, a0) == p0 &&
                    xi((u32)a1, st) == 0 && handle_of(steam, a1) == p1) {
                    s->miss = 0;
                    s->hold = (*count == 2);
                    s->fresh = 1;
                    return a0;
                }
            }

            /* look at all four XInput indices */
            for (j = 0; j < 4; j++) {
                if (xi((u32)j, st) != 0)
                    continue;
                hj = handle_of(steam, j);
                present |= 1u << j;
                if (j == 0) h0 = hj; else if (j == 1) h1 = hj;
                else if (j == 2) h2 = hj; else h3 = hj;
                if (s0 < 0) s0 = j; else if (s1 < 0) s1 = j;   /* the game's rule */
                if (p0 && p1) {
                    if (k0 < 0 && hj == p0) k0 = j;
                    else if (k1 < 0 && hj == p1) k1 = j;
                }
            }
            a0 = s0;
            a1 = s1;

            if (p0 && p1) {
                if (k0 >= 0 && k1 >= 0) {
                    s->miss = 0;
                } else if (++s->miss >= MISS_LIMIT) {
                    if (*count == 2) {
                        /* split screen: a controller Steam has not shown us
                           before may take over the slot left empty */
                        for (j = 0; j < 4; j++) {
                            if (!(present & (1u << j)))
                                continue;
                            hj = j == 0 ? h0 : j == 1 ? h1 : j == 2 ? h2 : h3;
                            if (!hj || hj == p0 || hj == p1)
                                continue;
                            if (k0 < 0) { k0 = j; p0 = hj; }
                            else if (k1 < 0) { k1 = j; p1 = hj; }
                        }
                        s->pin[0] = p0;
                        s->pin[1] = p1;
                        if (k0 >= 0 && k1 >= 0)
                            s->miss = 0;
                    } else {
                        p0 = p1 = 0;
                        s->pin[0] = s->pin[1] = 0;
                        s->miss = 0;
                    }
                }
                if (p0 && p1) {
                    a0 = k0;
                    a1 = k1;
                    s->hold = (*count == 2);
                }
            }
            if (!(p0 && p1)) {
                /* not pinned: the game's own order stands, and becomes the
                   pin as soon as it names two different Steam controllers */
                u64 g0 = 0, g1 = 0;
                if (s0 >= 0 && s1 >= 0) {
                    g0 = s0 == 0 ? h0 : s0 == 1 ? h1 : s0 == 2 ? h2 : h3;
                    g1 = s1 == 0 ? h0 : s1 == 1 ? h1 : s1 == 2 ? h2 : h3;
                }
                if (g0 && g1 && g0 != g1) {
                    s->pin[0] = g0;
                    s->pin[1] = g1;
                } else {
                    s->pin[0] = s->pin[1] = 0;
                }
                s->miss = 0;
            }
            s->a[0] = a0;
            s->a[1] = a1;
            s->fresh = 1;
            return a0;
        }
    } else if (slot == 1 && s->fresh) {
        s->fresh = 0;
        return s->a[1];
    }

    /* stock: the game's own rule, exactly - scan upward from one past the
       previous slot's index (from 0 for slot 0) for a connected pad */
    j = 0;
    if (slot) {
        j = *(int *)(base + (u64)(slot - 1) * SLOT_SIZE + SLOT_XINDEX) + 1;
        if (j < 0)
            j = 0;
    }
    for (; j < 4; j++)
        if (xi((u32)j, st) == 0)
            return j;
    return -1;
}
