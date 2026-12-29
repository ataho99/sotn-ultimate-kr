// SPDX-License-Identifier: AGPL-3.0-or-later
// The Korean build's own definitions. Part of game_mod.h (included in place there, after dubs.h and dub_data.h).
// The addresses of the Korean pack in RAM are here and in src/dra/dra.h (KO_*).
// The field voices (the sound banks of the grunts, bosses, enemies and the
// familiars) of a KO build made with KO_FIELD_VOICE=1 are the Japanese PS1's
// for every Dub choice: the
// retail files hold them (mods/sotn-ultimate/tools/gen_ps1jp_banks.py), so
// the loaders take the retail banks and not the PSP / JP dub's own ones
#if defined(MOD_FIELD_JP_VOICE)
#define MOD_FIELD_PSP_BANKS() 0
#define MOD_FIELD_JP_BANKS() 0
#else
#define MOD_FIELD_PSP_BANKS() MOD_PSP_DUB_ON()
#define MOD_FIELD_JP_BANKS() MOD_JP_DUB_ON()
#endif
// W-007: Alucard's Genya costume reuses 0x10 (Maria-only SUB2 bit; never set
// for Alucard: SEL writes 0 for Alucard new games, MarPsxInit/ModMariaConvert
// run only for Maria). Gated on PLAYER_ALUCARD.
#define MOD_FLAG_ALU_GENYA 0x10
// G-032: ARC_F2 / ARC_F3 differ only here (98 sectors: the sprites end at
// 0x30AC0); the menu's code and statics start at 0x31BF0 and stay as they are
#define MOD_ARC_SPR_LEN 0x31000
// G-033: Alucard's two faces (one set per costume):
// status menu 64x96, dialogue 48x72, both 6 bits a pixel, then 64 colours each
// (gen: build_ko_trial.sh). The retail pair is in BIN/ARC_F3.BIN after
// MOD_ARC_F_LEN (nothing else reads it there), 5 sectors: menu pixels, dialogue
// pixels (8 bit), the 125 colours both use. All of it is src/pause_menu/sysopt.c's
#define MOD_FACE_SET 0x2800 // one costume's set on the disc: menu 64x96 + dialogue 48x72 (8bpp) + colours, whole sectors
#define MOD_FACE_MENU_PIX (64 * 96)
#define MOD_FACE_DLG_PIX (48 * 72)
#define MOD_ALU_GENYA()                                                        \
    (g_PlayableCharacter == PLAYER_ALUCARD &&                                  \
     (MOD_STATUS_FLAGS & MOD_FLAG_ALU_GENYA))
// 097: easy controls: the tick (ARC_F2 r1_easy.c) puts this bit, the physical L3 (PAD_L3 = 0x0200 in the PS1 layout; 0x0002 is R2 = the wolf, never use it; the tick clears a real stick
// click first), into g_pads[0].pressed while R1 is held; DRA's spell checks (704D0.c) read it from g_Player.padPressed
#define MOD_EASY_R1 0x0200
// v1.6: the resident pack (tools/build_ko_area.py): MOD_LANG_AREA, 30 KB that 1.6 reads at boot from BIN/ULTIMATE.BIN and
// that nothing else writes. Every address in it is fixed here; the tools read them from this file. The first word must not be
// MOD_JP_TEXT_MAGIC, the second not MOD_PTBR_MAGIC, the last (MOD_SUB_PTR) stays 0
#define KO_AREA_BASE 0x801F0000
#define KO_AREA_ENGTAB 0x801F0020 // 94 x u16: an ASCII character's glyph code
#define KO_AREA_PROMO 0x801F00DC  // 112 x u16: the dialogue's 1-byte Hangul (0x80 + i)
#define KO_AREA_ADV 0x801F01BC    // 96 B: the 8x8 sheet's pen advances
#define KO_AREA_FIELD 0x801F021C  // stage message boxes (gen_ko_fieldmsg.py), 4 x 0x38
#define KO_AREA_BANKTBL 0x801F02FC // 75 x u16 by g_StageId: the stage's glyph bank, (address - 0x80180000) / 8
#define KO_AREA_WARP 0x801F0394   // the warp map's state (src/castle/warp_map.h)
#define KO_AREA_POPGLYPH 0x801F0400 // KO_PopGlyph (eq_pop.c), then KO_PopupText (eq_popt.c)
#define KO_AREA_POPTEXT 0x801F0468
#define KO_AREA_8P 0x801F0900     // the 8px glyphs (menus, subtitles)
#define KO_AREA_NAMES 0x801F19B0  // the item names DRA's tables have no room for (gen_ko_equip.py)
#define KO_AREA_PLAY 0x801F2020   // the glyph bank of play (tools/ko_glyph_banks.py)
#define KO_AREA_CODE 0x801F4620   // Richter's / the Marias' one-key moves, the subtitles (build_newarea.sh)
#define KO_AREA_MENUTBL 0x801F6DE0 // 75 x u16 by g_StageId: where the stage keeps Alucard's packed menu (ModKoMenuTbl), (address - 0x80180000) / 8, 0: nowhere
#define KO_AREA_OPT 0x801F6E80    // v1.6's new menu words (mod/ko_opt_txt.h)
#define KO_AREA_MAPTOP 0x801F7080 // the castle map blueprint's top, run lengths (src/dra/game_handlers.c ModRestoreMapTop)
#define KO_AREA_SOUND 0x801F7480  // the Sound Mode screen's texts (gen_ko_sound.py)
#define KO_AREA_END 0x801F77F8
#include "ko_opt_txt.h"
#define MOD_NEWAREA_BASE KO_AREA_BASE
#define MOD_NEWAREA_MAGIC 0x4B4F5231 // 'KOR1'
#define MOD_NEWAREA_SLOT_TICK 2 // AreaTick, every frame of play
#define MOD_NEWAREA_SLOT_SUB 5  // SubCmd (the familiars' subtitle)
// the song subtitles (src/easy/newarea_song.c): right after the glyph bank of the stages where a song can play
#define KO_SONG_MAGIC 0x474E4F53
#define KO_SEL_BANK 1960 // bytes in SEL for its own glyphs (src/st/sel/cutscene.c)
// the cheats' bit numbers in g_CheatMask (ARC_F2's sysopt.c) and the popup's layout (shared with the new area: src/easy/newarea_cheat.c / newarea_pop.c)
#define CHEAT_MP 0
#define CHEAT_HEARTS 1
#define CHEAT_MPREGEN 2
#define CHEAT_STAIRS 3
#define CHEAT_FOOD 4
#define CHEAT_INVINC 5
#define CHEAT_HP 6
#define CHEAT_GOLD 7
#define CHEAT_JUMP 8
#define CHEAT_MOON 9
#define MOD_SYS_NOPT 5    // the Player Select options, rows 0 to 4 of the popup (4 = G-032: the costume)
#define MOD_SYS_NCHEAT 10 // the cheats, rows NOPT and after
#define MOD_SYS_NACT 8    // the instant actions after the cheats (CheatAct in the new area): the popup scrolls over NCHEAT + NACT rows
#define MOD_SYS_VALUE_DX 112
// each option: the flag bits it owns, and per choice (the Player Select's order, src/st/sel/2C048.c) their value and its name
typedef struct {
    u8 mask;
    u8 n;
    u8 val[3];
    u8 name[3];
} SysOptRow;
// what the popup's draw needs from ARC_F2's statics (passed in, never read by address)
typedef struct {
    s32 top;       // the first row shown
    s32 popn;      // rows of the open popup
    s32 locks;     // the locked options (bit per option)
    s32 cheatMask; // g_CheatMask
    const SysOptRow* rows;
} ModPopArgs;
typedef struct {
    s32 eat;      // the cross, used up by a form's special: hidden from the game until released
    s32 ringPrim; // the ring's first prim (-1: none)
    s32 sel;      // 100: the place chosen while the ring was open (index + 1, 0: none)
    s32 anim;     // 100: the ring's open / close step 0..3
    s32 post;     // #3782: game frames of slow motion left after a form took effect
    s32 form;     // #3782: the form bits (status & 7) of the last tick
} ModEasyState;
// The option popups' rows in Korean. The 8px Hangul renderer uploads one set of cells a frame, so a window's rows are
// gathered (KO_OPT_ADD: an English label of src/pause_menu/options.c, looked up in the pack's table, or a Korean string
// as it is) and drawn in one go (KO_OPT_FLUSH, where options.c draws the cursor). A label the table lacks stays English.
#define KO_OPT_ADD(str, x, y) (MOD_KIT->optAdd)((const char*)(str), x, y)
#define KO_OPT_FLUSH(ctx) (MOD_KIT->optFlush)(ctx)
// v1.6: the menu kit (tools/build_komenu.sh): the 8px Hangul renderer, the popups' rows, the menu's glyph bank and the
// sheet titles, at one place in g_Pix[1..3] for the three menus (Alucard's, Richter's, the Marias'), read with them when
// the menu opens: their own code ends before it
#define MOD_KIT_OFF 0x3E40
#define MOD_KIT_MAGIC 0x54494B4B
typedef struct {
    u32 magic;
    void (*sel)(const char**, const s32*, const s32*, s32, void*); // KO_EqSelDraw
    void (*ov)(const char**, const s32*, const s32*, s32, void*);  // KO_EqOvDraw
    void (*enter)(void); // the sheet titles, their portrait, forget the uploaded cells
    void (*optAdd)(const char*, s32, s32);
    void (*optFlush)(void*);
} ModKoKit;
#define MOD_KIT ((ModKoKit*)(g_Pix[1] + MOD_KIT_OFF))
#define MOD_KIT_SHEET (g_Pix[1] + MOD_KIT_OFF + 0x18) // ko_blob.c KO_SHEET_ALL (67 B)
#define MOD_KIT_SHEET2 (g_Pix[1] + MOD_KIT_OFF + 0x5C) // ko_sheet2.bin (84 B)
#define MOD_KIT_BANK (g_Pix[1] + MOD_KIT_OFF + 0xB0) // the menu's glyphs (tools/ko_glyph_banks.py menu.bin)
// the file: 0x1400 B of portrait (read to g_Pix[0] + 0xC00, sent to the VRAM at once), then g_Pix[1..3]
#define MOD_KOMENU_POR 0x1400
// Alucard's file again, packed (tools/ko_lz.c), in every stage's file (tools/ko_menu_pack.py): after its glyph bank and song, or in
// the never used ends of its save room's tile tables where the file has no room left. src/pause_menu/exit.c ModKoMenuCopy unpacks it in
// g_Pix as the menu opens, once the stage is this one's, whole (the sum); the disc is read otherwise
#define MOD_KOSTAGE_MAGIC 0x36554E4D
typedef struct {
    u32 magic;
    u16 stage, n;     // g_StageId, the pieces
    u16 in, out;      // the packed bytes, the image's (g_Pix[1] on)
    u32 sum;          // of the packed words
    struct {
        u32* p;
        u32 len;
    } e[2];
    u32 magic2;       // (a new stage's file comes in over this from the front: a head half gone does not have both)
} ModKoMenuTbl;
#define MOD_KOMENU_READ 0x7400
#define MOD_KOMENU_DST (g_Pix[0] + 0x2000 - MOD_KOMENU_POR)
// Alucard's (src/pause_menu/sysopt.c with SYSOPT_PACK) header, after the same magic: the entries ARC_F2's stubs
// (sysopt_stub.s) go on to. g_Pix[1] + MOD_ALU_ORDER: the equipment list's order (src/dra/menu.c func_800FAF44)
#define MOD_ALU_ORDER 0x3000
// a label by number: the cheats' rows (MOD_SYS_NCHEAT toggles, MOD_SYS_NACT actions), -1: the row that opens them
#define KO_OPT_CHEAT(r) ((const char*)(0x100 + (r)))
// ... and options.c's own words the pack has in Korean, by number (src/easy/ko_opt.c g_OptKo)
#define KO_OPT_TEXT(n) ((const char*)(0x120 + (n)))
