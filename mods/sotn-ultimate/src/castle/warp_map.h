// SPDX-License-Identifier: AGPL-3.0-or-later
// The library card ("magical ticket") opens the castle map to choose where to go: the library, or a warp room of the castle the player is
// in that has been visited. Confirm = the card is used up and the usual card animation runs; cancel = nothing is used.
// The state lives in the unused tail of the resident area (0x801F3000..0x801FAFF7): new DRA variables would move DRA's BSS symbols.
#ifndef MOD_WARP_MAP_H
#define MOD_WARP_MAP_H
#if defined(MOD_KO)
typedef struct {
    u32 magic;
    s32 sel; // 0 = library, 1..6 = warp room 0..5 (the WRP_UNLOCKS bit + 1)
    s32 hand; // -1 = opened from inside a warp room (no card used, no library)
    s32 save; // WRP_UNLOCKS while only the chosen room is unlocked
    s32 hold; // UP still held after cancel
} ModWarpState;
#define MOD_WARP ((volatile ModWarpState*)0x801FAF00)
#define MOD_WARP_PICK 0x57415250 // the warp map is open
#define MOD_WARP_GO 0x57415247   // chosen, the card's animation is running
#define MOD_WARP_WRM 0x5741524D  // chosen inside a warp room: its own warp runs, the unlock flags are put back after it
#define MOD_WARP_CHR 0x57415243  // a warp room is being loaded: its tiles have to be read (no loading room did it)
void ModWarpOpen(s32 hand);
#endif
#endif
