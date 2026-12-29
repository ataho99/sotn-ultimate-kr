// SPDX-License-Identifier: AGPL-3.0-or-later
// Saturn port mod: the pause menu System screen's "Extra settings" row
// (Alucard games). X opens a popup to its right, in the retail Sound box's
// window (MENU_DG_CFG_SOUND, resized while it is ours), with the Player
// Select's four Alucard options (Boss Richter, Boss Maria, Balance, Dub),
// Rumble (when the resident module reads the pad: MOD_RES_HAS_PAD) and the
// Ultimate balance's Minimap: Up / Down pick one, Left / Right (or
// X) change it (the flags byte, game_mod.h MOD_STATUS_FLAGS, and the
// Ultimate options, MOD_ULT_FLAGS), Triangle / Circle close it. A boss
// option is greyed and locked while that boss is alive. With the Ultimate
// balance a second row follows, Minimap: its own popup (On / Off, Position,
// Border colours; game_mod.h MOD_ULT_MAP_*), in the same window. While the
// box is up (opening, open, closing) it owns the pad: the System list sees
// no input.
//
// DRA has no room for this: it follows Alucard's sprites in BIN/ARC_F2.BIN
// (retail ARC_F.BIN + this code at file offset 0x31BF0 = MOD_SYSOPT_ADDR
// 0x8016DBF0; a new file at the disc's end, loaded by src/dra/cd.c
// g_LbaBinAlucard in Alucard games only, up to the familiar overlay at
// 0x80170000). Built against the built DRA's addresses by
// mods/sotn-ultimate/tools/build_sysopt.sh (at most 0x34000 - 0x31BF0 = 9232
// bytes).
//
// DRA calls in through three stubs in its data (src/config_us.h), which
// check MOD_SYSOPT_MAGIC first: in Richter / Maria games their player file
// sits here instead, and the stubs call the retail functions:
//   ModSysOptBox   for MenuSystemDraw's cursor box (func_800F5E68),
//   ModSysOptInput for MENU_STEP_SYSTEM's MenuHandleCursorInput,
//   ModSysOptSound for MenuDraw's MenuSoundConfigDraw (the popup's window).
// The row's info bar text is this code's header (menu.c D_800A2D48[7]).
#include <game.h>
#include <sfx.h>
#include <lba.h>
#include <disk.h>

#ifndef OFF_BIN_ALK_PSP
#define OFF_BIN_ALK_PSP 0 // (the first compile, as in src/dra/cd.c)
#endif
#ifndef OFF_BIN_JP_SD
#define OFF_BIN_JP_SD 0
#endif

// DRA (src/dra/dra.h, menu.h, menu.c, cd.c)
typedef struct {
    s32 loc;
    s32 cb;
    s32 size;
    u8 vabId;
    u8 unkD;
    u8 nextCdFileType;
    u8 unkF;
} CdFile;
typedef struct {
    s16 cursorX;
    s16 cursorY;
    u16 cursorW;
    u16 cursorH;
    s32 otIdx;
} MenuContextInit;
#define MENU_DG_SETTINGS 7
#define MENU_DG_CFG_SOUND 11
#define MENU_STEP_SYSTEM 0x101
#define MOD_STEP_BOX 0x10F // (no MenuHandle case: menu.h ends at 0x107)
extern MenuContext g_Menus[];
extern MenuContextInit g_MenuInit[];
extern CdFile g_LbaSdAlkVh;
extern CdFile g_LbaSdAlkVb;
extern s32 D_8013784C; // menu.c: 1 = grey text
extern s32 D_801375C8; // 5087C.c: the familiar's song (func_800F2860)
void func_800F5E68(MenuContext* ctx, s32 cursorIdx, s32 x, s32 y, s32 w, s32 h,
                   s32 yGap, s32 bColorMode);
void MenuDrawStr(const char* str, s32 x, s32 y, MenuContext* ctx);
void MenuHandleCursorInput(s32* nav, u8 nOptions, u32 type);
void MenuSoundConfigDraw(MenuContext* ctx);
void SsUtAllKeyOff(short mode); // (main SDK)

#if defined(SYSOPT_PACK)
#define ModSysOptBox SysOptBox
#define ModSysOptInput SysOptInput
#define ModSysOptSound SysOptSound
#endif
void ModSysOptBox(MenuContext* ctx, s32 cursorIdx, s32 x, s32 y, s32 w, s32 h,
                  s32 yGap, s32 bColorMode);
void ModSysOptInput(s32* nav, u8 nOptions, u32 type);
void ModSysOptSound(MenuContext* ctx);
void ModSysOptTick(void);

#if defined(MOD_SYSOPT_KO)
#include "sysopt_ko_str.h"
#endif
#if defined(SYSOPT_PACK)
// KO, v1.6: this file is compiled twice. SYSOPT_PACK: everything the open menu needs, read into g_Pix[1] when it opens
// (tools/build_komenu.sh), its header = the same magic Richter's / the Marias' has, then the entries sysopt_stub.s (in
// ARC_F2) goes on to. Without it: what must be there during play (the tick, the faces, the state), in ARC_F2 as before
__asm__(".text\n"
        ".word " MOD_CHARMENU_MAGIC_STR "\n"
        ".word SysOptBox\n"
        ".word SysOptInput\n"
        ".word SysOptSound\n");
#else
// the header the stubs read (first in .text, at MOD_SYSOPT_ADDR): the
// magic, the three entries, then the info bar text (MOD_SYSOPT_BAR_TEXT;
// the info bar reads an ASCII comma as a Shift-JIS lead byte: the
// full-width comma 81 43 instead)
__asm__(".text\n"
        ".word " MOD_SYSOPT_MAGIC_STR "\n"
        ".word ModSysOptBox\n"
        ".word ModSysOptInput\n"
        ".word ModSysOptSound\n"
#if defined(MOD_SYSOPT_KO)
        ".word ModSysOptTick\n" // (DRA's HandlePlay, every frame of play)
#endif
#if defined(MOD_SYSOPT_KO)
        // (12px Hangul, gen_ko_cfg.py xset:bar; the same 40 bytes of room)
        ".ascii \"" KO_XSET_BAR_ASM "\"\n"
        ".byte 0\n"
        ".org 60\n"
#else
        ".asciz \"Game balance and boss versions\"\n"
        // (room for the longest of SysOptBarText's four, the Minimap's 38
        // bytes and its 0: this one's 31 and 9 more)
        ".space 9\n"
#endif
        ".align 2\n"
#if !defined(MOD_KO)
        // MOD_SYSOPT_EXIT: the Exit row's question (exit_ask.h)
        ".word ModExitAskDraw\n"
        ".word ModExitAskPad\n"
#endif
    );

#endif

// (after the header: it must stay first in the file)
#if !defined(MOD_KO)
#include "exit_ask.h" // (the Exit row's question)
#endif

#define ROW 6             // the row, after the retail six (16 px apart: y 0x90)
#define VOI_ROW (ROW + 1) // Voices (Dub, Missing lines, Subtitles)
#define MAP_ROW (ROW + 2) // the Minimap's, with the Ultimate balance
#define MUS_ROW (ROW + 3) // the Music's, with the Ultimate balance
// (the list starts at MOD_SYS_Y, a row above retail's 0x30: DRA's
// MenuSystemDraw draws the retail six there)
// the ones shown, and the popup's row r's option (SysRows, below: as
// functions, the checks inline at every use ran the file out of room)
static s32 PopRows(void);
#define MAP_ROWS 5 // the Minimap popup's
#define MUS_ROWS 2 // the Music popup's
// the popup's window, either popup (the Sound box's is 172, 112, 57, 32;
// the info bar starts at 193)
#define POP_X 156
#define POP_W 200 // (room for "Bot. right" after the labels)
// (the rows: the resident's table, src/pause_menu/options.c; PT-BR's
// Language row after the Extra settings ones)
#if defined(MOD_PTBR)
#define LANG MOD_RES->optRows(0)
#define POP_ROWS_OF(kind) (MOD_RES->optRows(kind) + !(kind))
#else
#define POP_ROWS_OF(kind) MOD_RES->optRows(kind)
#endif
#if defined(MOD_SYSOPT_KO)
// the Korean build's own rows, after the table's in Extra settings: the costume and the cheats' popup (its own kind,
// never passed to the resident: MOD_SYS_NCHEAT toggles, then MOD_SYS_NACT instant actions, CHEAT_SHOWN rows at a time)
#define KIND_CHEAT 0x800
#define CHEAT_SHOWN MOD_SYS_NCHEAT
#define ROW_COSTUME MOD_RES->optRows(0)
#define ROW_CHEATS (ROW_COSTUME + 1)
#undef POP_ROWS_OF
#define POP_ROWS_OF(kind)                                                      \
    ((kind) == KIND_CHEAT ? CHEAT_SHOWN                                        \
                          : MOD_RES->optRows(kind) + ((kind) ? 0 : 2))
#define SYSOPT_SELECT (PAD_CIRCLE | PAD_SQUARE) // Circle confirms, Cross goes back (src/dra/menu.c)
#define SYSOPT_BACK (PAD_CROSS | PAD_TRIANGLE)
#else
#define SYSOPT_SELECT PAD_CROSS
#define SYSOPT_BACK (PAD_TRIANGLE | PAD_CIRCLE)
#endif
#define POP_ROWS PopRows()
#define KIND_ROWS (g_PopKind == 2 ? MUS_ROWS : MAP_ROWS)
#define POP_H (POP_ROWS * 16)
#define POP_Y (188 - POP_H) // (both end at 188)
#define VALUE_DX 112

#if defined(MOD_PTBR)
#include "mod_ptbr_sysopt.h"
#define SYSOPT_NAME()                                                          \
    (MOD_PTBR_TEXT_PT() ? g_ModPtbrSysOptName : _S("Extra settings"))
#else
#define SYSOPT_NAME() _S("Extra settings")
#endif
// which popup is up: 0 Extra settings, OPT_VOICES, 1 Minimap, 2 Music
static s32 g_PopKind = 0;
// the kind each of our rows opens
static const s16 g_RowKind[] = {0, OPT_VOICES, 1, 2};

// the Minimap and Music rows are on the System screen with Alucard's
// Ultimate balance
#define MAP_ROW_SHOWN() (!MOD_PS1_BALANCE() && (MOD_ULT_FLAGS & MOD_ULT_ON))

static s32 PopRows(void) { return POP_ROWS_OF(g_PopKind); }
#if defined(MOD_SYSOPT_KO)
static s32 g_CheatTop = 0; // the cheats' popup: the first row shown

#if !defined(SYSOPT_PACK)
s32 g_CheatMask = 0; // the cheats (bit CHEAT_*: mod/korean.h): off in a new game, this file's data
#endif
#if defined(SYSOPT_PACK)
extern s32 g_CheatMask, g_CostumeLoaded, g_StageDubOld, g_SysRow; // (ARC_F2's half: tools/build_komenu.sh)
void CheatAct(s32 k); // src/easy/newarea_act.c
#else
// (the pack's too)
s32 g_StageDubOld = 0; // a Dub change made since the current stage's bank was loaded (below)
s32 g_SysRow = 0;      // the System list's row (below)
void R1Tick(ModEasyState* st); // src/easy/r1_easy.c
void CheatTick(s32 m);         // src/easy/newarea_cheat.c
// the state (resets with every game load)
static ModEasyState g_EasyState = {0, -1, 0, 0, 0, 0};

// ---- G-033: Alucard's faces follow the costume loaded: they are read from the
// disc (MOD_FACE_SET, game_mod.h) through the demo keys' file entry and its buffer,
// and put over the ones there. Status menu: VRAM (768, 384), palette 0x150;
// F_GAME.BIN puts the retail one there at every game load. Dialogue: every stage
// that has it holds the same pixels: a new stage is searched once for them (none:
// nothing is done). When: each time a stage has been loaded in his costume (the
// game waits, before its music), and after a change of costume (the menu is open)
#define FACE_KEY 0xD0
#define FACE_KEY0 0x0629605E
#define FACE_KEY1 0x7C7C0102
#define FACE_CLUT0 0x5B1B5F1B
#define FACE_CLUT1 0x5AFA5AFA
#define FACE_BUF ((u8*)0x801E8000) // DEMO_KEY_PTR + the save buffer
#define FACE_HOLD 0x7F             // a g_GameStep HandlePlay has no case for
extern CdFile g_LbaBinDemokey;
extern CdFile g_LbaBinAlucard;
// G-032: the costume whose sprites are in RAM (-1: not asked yet)
s32 g_CostumeLoaded = -1;
static s32 g_FaceMenu = 0; // the menu's face in VRAM: 1 Genya's
static s32 g_FaceLoad = 0; // 1: being read, 2: read, the dialogue's to be put in place
static s32 g_FaceSet = 0;  // the one being read: 1 Genya's
static s32 g_FaceHeld = 0; // this stage's have been asked for
static s32 g_FaceDemoLoc = 0;
static s32 g_FaceArc = 0; // BIN/ARC_F3.BIN's sector (OFF_BIN_ARC_F3 is not known here): where Genya's sprites were read from
static s32 g_FaceStage = -1;
static u32* g_FacePix = 0;
static u16* g_FaceClut = 0;

// n colours at the row of palette clut (128 are sent: whole half row)
static void FaceColors(u16* clut, u16* src, s32 n) {
    RECT rect;
    s32 id = (clut - g_Clut[0]) / COLORS_PER_PAL;
    u16* dst = clut;

    while (n-- > 0) {
        *dst++ = *src++;
    }
    rect.x = (g_ClutIds[id] & 0x3F) << 4;
    rect.y = g_ClutIds[id] >> 6;
    rect.w = 128;
    rect.h = 1;
    LoadImage(&rect, (u_long*)clut);
}
static void FaceRead(s32 genya) {
    g_FaceLoad = 1;
    g_FaceSet = genya;
    g_FaceDemoLoc = g_LbaBinDemokey.loc;
    g_LbaBinDemokey.loc = g_FaceArc + (MOD_ARC_F_LEN + genya * MOD_FACE_SET) / 0x800 - g_LoadOvlIdx * 4;
    g_LbaBinDemokey.size = MOD_FACE_SET;
    g_LoadFile = CdFile_DemoKey;
    g_CdStep = CdStep_LoadInit;
}
static void FaceTick(s32 genya) {
    RECT rect;
    u32* p;
    s32 i;

    if (g_FaceLoad == 1) {
        if (g_CdStep != CdStep_None || g_IsUsingCd) {
            return;
        }
        g_FaceLoad = 2;
        g_LbaBinDemokey.loc = g_FaceDemoLoc;
        g_LbaBinDemokey.size = 0x2000;
        rect.x = 768;
        rect.y = 384;
        rect.w = 32;
        rect.h = 96;
        LoadImage(&rect, (u_long*)FACE_BUF);
        FaceColors(&g_Clut[1][0x500], (u16*)(FACE_BUF + MOD_FACE_MENU_PIX + MOD_FACE_DLG_PIX), 125);
        g_FaceMenu = g_FaceSet;
        if (g_GameStep == FACE_HOLD) {
            g_GameStep = Play_Init;
        }
    }
    if (genya && !g_ModDub.aluSwap) {
        g_FaceArc = g_LbaBinAlucard.loc;
    }
    if (g_GameStep == Play_Init || g_GameStep == FACE_HOLD) {
        // a stage has been loaded: its retail face is there again
        if (genya && g_FaceArc && !g_FaceHeld) {
            g_GameStep = FACE_HOLD;
            if (g_CdStep == CdStep_None && !g_IsUsingCd) {
                g_FaceHeld = 1;
                FaceRead(1);
            }
        }
        return;
    }
    if (g_GameStep != Play_Default) {
        return;
    }
    g_FaceHeld = 0;
    if (genya != g_FaceMenu && g_FaceArc && g_CdStep == CdStep_None && !g_IsUsingCd && !g_ModDub.aluSwap) {
        FaceRead(genya);
        return;
    }
    if (g_FaceStage != g_StageId) {
        g_FaceStage = g_StageId;
        g_FacePix = 0;
        g_FaceClut = 0;
        for (p = (u32*)STAGE_PRG_PTR; p < (u32*)0x801DF000; p++) {
            if (p[0] == FACE_KEY0 && p[1] == FACE_KEY1) {
                g_FacePix = p - FACE_KEY / 4;
                break;
            }
        }
        for (i = 0; g_FacePix && i < 0x1000; i += 0x80) {
            p = (u32*)&g_Clut[2][i];
            if (p[1] == FACE_CLUT0 && p[2] == FACE_CLUT1) {
                g_FaceClut = (u16*)p;
                break;
            }
        }
    }
    if (g_FaceLoad == 2) {
        g_FaceLoad = 0;
        if (g_FacePix && g_FaceClut) {
            p = (u32*)(FACE_BUF + MOD_FACE_MENU_PIX);
            for (i = 0; i < MOD_FACE_DLG_PIX / 4; i++) {
                g_FacePix[i] = p[i];
            }
            FaceColors(g_FaceClut, (u16*)(p + i) + 125, 125);
        }
    }
}

void ModSysOptTick(void) {
    R1Tick(&g_EasyState);
    // (the costume loaded, not the one just picked in the popup: they change together)
    FaceTick(g_CostumeLoaded < 0 ? MOD_ALU_GENYA() != 0 : g_CostumeLoaded);
    g_ModDub.cheats = 0; // (Richter's / the Marias' cheats, DRA HandlePlay: none in his game)
    CheatTick(g_CheatMask);
}
#endif // !SYSOPT_PACK

// the costume: not while a scene has control or he is transformed
#define COSTUME_LOCKED()                                                       \
    (g_CutsceneHasControl || (g_Player.status & PLAYER_STATUS_TRANSFORM))
#endif

#if !defined(MOD_SYSOPT_KO) || defined(SYSOPT_PACK) // (to the end of the file: the menu)
// the info bar's text for our rows: written over the header's (menu.c's
// D_800A2D48[7] and [8] both point at it), as the cursor moves (full-width
// comma 81 43 and slash 81 5E: the info bar reads ASCII ones as Shift-JIS)
static const char g_SysOptBar[4][40] = {
#if defined(MOD_SYSOPT_KO)
    "\xF2\xFB\xF0\x40\x20\xF0\x46\xF0\xAA\x20\xF1\xAB\xF0\x81", // = KO_XSET_BAR_ASM
#else
    "Game balance and boss versions",
#endif
#if defined(MOD_SYSOPT_KO) // (12px, drawn by func_800F99B8: 더빙과 음성 설정 / 작은 지도의 위치와 모양 / 역성과 저장방의 음악)
    "\xF1\x3C\xF1\xA1\xF0\xFF\x20\xF0\xAC\xF0\x63\x20\xF1\xAB\xF0\x81",
    "\xF1\xDF\xF1\xD9\x20\xF0\x85\xF1\x41\xF0\x7C\x20\xF1\xD8\xF2\x02\xF1\xD2\x20\xF1\x83\xF1\xC7",
    "\xF1\xCC\xF0\x63\xF0\xFF\x20\xF0\xDE\xF0\x80\xF0\xCA\xF0\x7C\x20\xF0\xAC\xF0\x6D"};
#else
    "Dub\201\103 missing lines and subtitles",
    "Minimap on\201\136off\201\103 position and border",
    "Reverse castle and save room music"};
#endif
void func_800F99B8(const char* str, u32 y, bool arg2); // the bar's text
void func_800F9808(u32 y);                             // its clear
// the bar while the Extra settings box is up: the Screen row's hint
// (resident optScreen) or the box's own text, rendered only on a change
// (-1: rendered by the System list)
static s32 g_SysOptHint = -1;
static void SysOptHint(void) {
    s32 on = !g_PopKind && MOD_RES->optScreen;

    if (on != g_SysOptHint) {
        g_SysOptHint = on;
        func_800F9808(2);
        // (the row's own text: the first for every box in 1.6)
        func_800F99B8(on ? MOD_SCREEN_HINT : g_SysOptBar[g_SysRow >= ROW ? g_SysRow - ROW : 0], 2, false);
    }
}
static void SysOptBarText(s32 i) {
    char* d = (char*)MOD_SYSOPT_BAR_TEXT;
    const char* s = g_SysOptBar[i];

    while ((*d++ = *s++)) {
    }
}

// the popup's cursor (loaded with the file: 0 after each game load)
static s32 g_PopRow = 0;
// the System list's row: the menu's cursorSettings stops at the Voices
// row, because MENU_STEP_SYSTEM shows the info bar's text from
// D_800A2D48[cursorSettings + 1] (src/dra/menu.c), whose last entry is the
// Voices row's (both of our entries point at the text SysOptBarText
// writes); on the Minimap and Music rows it is kept here
#if !defined(MOD_SYSOPT_KO)
static s32 g_SysRow = 0;
#endif
#define SYS_ROW(cur) ((cur) == VOI_ROW && g_SysRow > VOI_ROW ? g_SysRow : (cur))
// a Dub change made since the current stage's bank was loaded: 1 + the dub
// bits it was loaded with (0: none). Kept until the bank is reloaded
#if !defined(MOD_SYSOPT_KO)
static s32 g_StageDubOld = 0;
#endif
#define DUB_BITS (MOD_FLAG_PS1_DUB | MOD_FLAG_JP_DUB)

// The popup is the Sound box's window with our size (MenuContext.unk1C:
// 2 hidden, 3 opening, 0 open, 1 closing) while the menu is in
// MOD_STEP_BOX (from X on the row until the closing animation's end)
//
// closed at once, the Sound box's own window again (also when the System
// screen is left with the box still up: Start, or any other way)
static void PopReset(MenuContext* pop) {
    MenuContextInit* init = &g_MenuInit[MENU_DG_CFG_SOUND];

    pop->unk1C = 2;
    pop->cursorX = init->cursorX;
    pop->cursorY = init->cursorY;
    pop->cursorW = init->cursorW;
    pop->cursorH = init->cursorH;
}

// Alucard's grunt bank (vab 1: VAB/SD_ALK, BIN/ALK_PSP.BIN or the JP dub's
// copy in BIN/JP_SD.BIN, all laid out alike) is loaded with his player file
// only (src/dra/cd.c's CdFile_AlucardPrg branch, which sets
// g_LbaSdAlkVh/Vb.loc: so .loc is the bank loaded). After a Dub change, load
// the new one as that chain does (CdFile_4: the VH, then the VB), once the CD
// is idle. The current stage's bank (vab 3: boss / enemy voices) follows
// right after in the same CD chain (g_LbaSdAlkVh.nextCdFileType =
// CdFile_StageSfx, g_LoadOvlIdx = g_StageId: UpdateCd's pre-hook picks the
// PSP / JP / retail bank as on a stage load), all voices keyed off first
// (the pause already keyed off and saved the held 20-23 pairs and the
// scripts; they key on again through the new VAB header on unpause). The
// link is cleared below once the chain moved on, and by cd.c's
// CdFile_AlucardPrg branch at every game load. The menu has stopped the
// music; its exit waits for the whole chain (g_IsUsingCd); nothing plays
// from vab 1 / 3 while it is open. Castle Center keeps its bank until the
// next area load (its bank goes with the CEN / CENP overlay loaded, which
// Boss Maria may have changed since)
static void SysOptBanks(void) {
#if defined(MOD_SYSOPT_KO)
    s32 genya = MOD_ALU_GENYA() != 0;
    s32 off = MOD_FIELD_JP_BANKS() && OFF_BIN_JP_SD ? OFF_BIN_JP_SD - 0x610D
              : MOD_FIELD_PSP_BANKS()               ? OFF_BIN_ALK_PSP - 0x610D
                                                    : 0;
#else
    s32 off = MOD_JP_DUB_ON() && OFF_BIN_JP_SD ? OFF_BIN_JP_SD - 0x610D
              : MOD_PSP_DUB_ON()               ? OFF_BIN_ALK_PSP - 0x610D
                                               : 0;
#endif
    s32 stage =
        g_StageDubOld && (g_StageDubOld - 1) != (MOD_STATUS_FLAGS & DUB_BITS) &&
        g_StageId != STAGE_CEN;

#if defined(MOD_SYSOPT_KO)
    if (g_CostumeLoaded < 0) {
        g_CostumeLoaded = genya;
    }
    // a new costume: his sprites alone, then its palette (cd.c, CdCallback_Ric)
    if (g_CostumeLoaded != genya && g_CdStep == CdStep_None && !g_IsUsingCd) {
        g_CostumeLoaded = genya;
        g_ModDub.aluSwap = 1;
        g_LoadFile = CdFile_AlucardPrg;
        g_CdStep = CdStep_LoadInit;
        return;
    }
#endif
    if (g_LbaSdAlkVh.nextCdFileType != CdFile_NoNext &&
        g_LoadFile != CdFile_4) {
        g_LbaSdAlkVh.nextCdFileType = CdFile_NoNext; // (the chain moved on)
    }
    if (!OFF_BIN_ALK_PSP || g_CdStep != CdStep_None || g_IsUsingCd) {
        return;
    }
    if (g_LbaSdAlkVh.loc != 0x610D + off) {
        g_LbaSdAlkVh.loc = 0x610D + off;
        g_LbaSdAlkVb.loc = 0x6110 + off;
        g_LoadFile = CdFile_4;
        if (stage) {
            g_LbaSdAlkVh.nextCdFileType = CdFile_StageSfx;
        }
    } else if (stage) {
        g_LoadFile = CdFile_StageSfx;
    } else {
        g_StageDubOld = 0; // (changed back)
        return;
    }
    if (stage) {
        SsUtAllKeyOff(0);
        g_LoadOvlIdx = g_StageId;
    }
    g_StageDubOld = 0;
    g_CdStep = CdStep_LoadInit;
}

#if defined(MOD_PTBR)
static void SysOptLang(void) {
    if (MOD_PTBR_BLOB[1] != MOD_PTBR_MAGIC) {
        g_api.PlaySfx(SFX_UI_ERROR);
        return;
    }
    MOD_PTBR_BLOB[2] ^= 1;
    g_api.PlaySfx(SFX_UI_MOVE);
    (*(void (**)(s32))MOD_PTBR_CODE)(1);
}
#endif

// The box's input, while g_MenuStep is MOD_STEP_BOX: only when it is fully
// open (Up / Down pick, Left / Right / X change, Triangle / Circle close)
static void PopInput(MenuContext* pop) {
    s32 i;
    s32 old = MOD_STATUS_FLAGS & DUB_BITS;

    // (the rows shown follow the Balance: Item pause with Ultimate only)
#if defined(MOD_SYSOPT_KO)
    if (g_PopKind == KIND_CHEAT) {
        MenuHandleCursorInput(&g_PopRow, MOD_SYS_NCHEAT + MOD_SYS_NACT, 0);
        if (g_PopRow < g_CheatTop) {
            g_CheatTop = g_PopRow;
        }
        if (g_PopRow >= g_CheatTop + CHEAT_SHOWN) {
            g_CheatTop = g_PopRow - CHEAT_SHOWN + 1;
        }
        if (g_PopRow >= MOD_SYS_NCHEAT) { // an instant action: once
            if (g_pads[0].tapped & SYSOPT_SELECT) {
                CheatAct(g_PopRow - MOD_SYS_NCHEAT);
                g_api.PlaySfx(SFX_UI_MOVE);
            }
        } else if (g_pads[0].tapped & (PAD_LEFT | PAD_RIGHT | SYSOPT_SELECT)) {
            g_CheatMask ^= 1 << g_PopRow;
            g_api.PlaySfx(SFX_UI_MOVE);
        }
        if (g_pads[0].tapped & SYSOPT_BACK) { // back to Extra settings, on the cheats' row
            g_api.PlaySfx(SFX_UI_CONFIRM);
            g_PopKind = 0;
            g_PopRow = ROW_CHEATS;
            pop->cursorY = POP_Y;
            pop->cursorH = POP_H;
        }
        return;
    }
#endif
    if (g_PopRow >= POP_ROWS) {
        g_PopRow = POP_ROWS - 1;
    }
    pop->cursorY = POP_Y;
    pop->cursorH = POP_H;
    MenuHandleCursorInput(&g_PopRow, POP_ROWS, 0); // Up / Down, wraps
    // X steps on as Right does
#if defined(MOD_SYSOPT_KO)
    if (!g_PopKind && g_PopRow == ROW_CHEATS && (g_pads[0].tapped & SYSOPT_SELECT)) {
        g_PopKind = KIND_CHEAT; // the same window, its rows
        g_PopRow = g_CheatTop = 0;
        pop->cursorY = POP_Y;
        pop->cursorH = POP_H;
        g_api.PlaySfx(SFX_UI_CONFIRM);
        return;
    }
#endif
    if (g_pads[0].tapped & SYSOPT_SELECT) {
        g_pads[0].repeat |= PAD_RIGHT;
    }
#if defined(MOD_SYSOPT_KO)
    if (!g_PopKind && g_PopRow >= ROW_COSTUME) {
        if (g_PopRow == ROW_COSTUME && (g_pads[0].repeat & (PAD_LEFT | PAD_RIGHT))) {
            if (COSTUME_LOCKED()) {
                g_api.PlaySfx(SFX_UI_ERROR);
            } else {
                MOD_STATUS_FLAGS ^= MOD_FLAG_ALU_GENYA; // (SysOptBanks reads the sprites when the box closes)
                g_api.PlaySfx(SFX_UI_MOVE);
            }
        }
    } else
#endif
#if defined(MOD_PTBR)
    if (!g_PopKind && g_PopRow == LANG) {
        if (g_pads[0].repeat & (PAD_LEFT | PAD_RIGHT)) {
            SysOptLang();
        }
    } else
#endif
    {
        // the rows: the resident's table, shared with Richter's / the
        // Marias' menu (src/pause_menu/options.c); its locks (the bosses,
        // Castle Center) are its own
        i = MOD_RES->optInput(g_PopKind, g_PopRow, 0);
#if !defined(MOD_FIELD_JP_VOICE) // (the field banks are the same for every Dub: mod/korean.h)
        if (i == OPT_X_DUB && !g_StageDubOld) {
            // the stage's bank was loaded with these
            g_StageDubOld = 1 + old;
        }
        if (i == OPT_X_DUB || i == OPT_X_FILL) {
            // the familiar's bank has the dub's voices too (Missing
            // lines: the Pixie's and the Nose Demon's): the menu's
            // exit reloads it as when another one is chosen
            // (CdFile_ServantChr; it is summoned again)
            g_ServantLoaded = 0;
            // ...and if she is singing, her song is cut: left running,
            // its end restarts the stage music while the new summon's
            // greeting waits for silence with the pause off (forever),
            // and the menu's exit would resume the song (the XA it
            // saved). Instead the exit resumes nothing (stopMusicFlag)
            // and the engine's first frame starts the stage music
            // (5087C.c: D_8006BB00 back to 0 with stopMusicFlag set),
            // before the greeting saves it and plays
            if (D_801375C8) {
                D_801375C8 = 0;
                stopMusicFlag = 1;
                D_8006BB00 = 1;
            }
        }
#endif
        // the PS1 balance has no third hand: its item back to the
        // inventory
        if (i >= 0 && MOD_PS1_BALANCE() && MOD_HOLDER_ITEM) {
            g_api.AddToInventory(MOD_HOLDER_ITEM, EQUIP_HAND);
            MOD_HOLDER_ITEM = 0;
        }
    }
    // Triangle / Circle close it as the Sound box closes (MenuHide)
    if (g_pads[0].tapped & SYSOPT_BACK) {
        g_api.PlaySfx(SFX_UI_CONFIRM);
        pop->unk1C = 1;
        pop->unk1D = 0;
    }
}

// MenuSystemDraw's cursor box: runs every frame the System window is drawn
// (the System list, the box, and the menu's closing fade). While the box is
// up the menu is in MOD_STEP_BOX, a step MenuHandle has no case for (as
// MENU_STEP_SYSTEM_SOUND is for the Sound box): the System list takes no
// input, and the info bar is not drawn again every frame (MENU_STEP_SYSTEM
// re-renders it with the BIOS font each frame: with the box's text on top
// that ran past one frame, 30 fps), so the bar keeps its text as during
// Sound. The box's own input is handled here
void ModSysOptBox(MenuContext* ctx, s32 cursorIdx, s32 x, s32 y, s32 w, s32 h,
                  s32 yGap, s32 bColorMode) {
    MenuContext* pop = &g_Menus[MENU_DG_CFG_SOUND];

#if defined(MOD_SYSOPT_KO)
    *(volatile u32*)(g_Pix[1] + 0x5BFC) = MAP_ROW_SHOWN() ? 10 : 8; // (dra.h KO_SYS_ROWS_ADDR: menu.c draws the rows' names)
#endif
    if (g_MenuStep == MOD_STEP_BOX) {
        if (pop->cursorW != POP_W || pop->unk1C == 2) {
            PopReset(pop); // closed: back to the System list
            g_MenuStep = MENU_STEP_SYSTEM;
        } else if (pop->unk1C == 0) {
            PopInput(pop);
            SysOptHint();
        }
    } else {
        g_SysOptHint = -1;
        MOD_RES->optScreen = 0; // (as it opens: not the last box's)
        if (pop->cursorW == POP_W) {
            PopReset(pop); // the menu left the box some other way (Start)
        }
        // the choice is final (the box closed, or the System screen or the
        // menu is closing, Start included): the banks follow
        SysOptBanks();
    }
    // (the box 2 px above the first row)
    func_800F5E68(
        ctx, SYS_ROW(cursorIdx), x, MOD_SYS_Y - 2, w, h, yGap, bColorMode);
    y = MOD_SYS_Y + ROW * 0x10;
#if !defined(MOD_SYSOPT_KO) // (KO: the 7th of menu.c's one 8px Hangul call, ko_str38)
    MenuDrawStr(SYSOPT_NAME(), 0x20, y, ctx);
#endif
#if !defined(MOD_SYSOPT_KO) // (KO: menu.c's one 8px Hangul call)
    MenuDrawStr(_S("Voices"), 0x20, y + 0x10, ctx);
    if (MAP_ROW_SHOWN()) {
        MenuDrawStr(_S("Minimap"), 0x20, y + 0x20, ctx);
        MenuDrawStr(_S("Music"), 0x20, y + 0x30, ctx);
    }
#endif
}

void ModSysOptSound(MenuContext* ctx) {
    s32 x = ctx->cursorX + 4;
    s32 y = ctx->cursorY + 4;

    if (ctx->cursorW != POP_W) {
        MenuSoundConfigDraw(ctx);
        return;
    }
    // only while the box's step is the menu's (else an orphan: reset)
    if (g_MenuStep != MOD_STEP_BOX) {
        PopReset(ctx);
        return;
    }
#if defined(MOD_SYSOPT_KO)
    if (g_PopKind == KIND_CHEAT) {
        s32 r;

        for (r = g_CheatTop; r < g_CheatTop + CHEAT_SHOWN; r++, y += 16) {
            KO_OPT_ADD(KO_OPT_CHEAT(r), x, y);
            if (r < MOD_SYS_NCHEAT) {
                KO_OPT_ADD((g_CheatMask >> r) & 1 ? ko_xset_on : ko_xset_off, x + VALUE_DX, y);
            }
        }
        KO_OPT_FLUSH(ctx);
        func_800F5E68(ctx, g_PopRow - g_CheatTop, ctx->cursorX + 2, ctx->cursorY + 2, POP_W - 4, 12, 4, 1);
        return;
    }
    if (!g_PopKind) { // (gathered here, drawn with the table's rows in one go)
        y += ROW_COSTUME * 16;
        D_8013784C = COSTUME_LOCKED() != 0;
        KO_OPT_ADD(ko_xset_r4, x, y);
        KO_OPT_ADD(MOD_ALU_GENYA() ? ko_xset_gen : ko_xset_def, x + VALUE_DX, y);
        D_8013784C = 0;
        KO_OPT_ADD(KO_OPT_CHEAT(-1), x, y + 16);
    }
#endif
    // the rows: the resident's table (src/pause_menu/options.c)
    MOD_RES->optDraw(ctx, g_PopKind, g_PopRow, POP_W, 0);
#if defined(MOD_PTBR)
    if (!g_PopKind) {
        y += LANG * 16;
        MenuDrawStr(MOD_PTBR_TEXT_PT() ? g_ModPtbrLangLabel : _S("Language"), x,
                    y, ctx);
        MenuDrawStr(
            g_ModPtbrLangName[MOD_PTBR_BLOB[2] != 0], x + VALUE_DX, y, ctx);
    }
#endif
}

// MENU_STEP_SYSTEM's cursor input: the list's 8 rows (10 with the Minimap
// and Music rows); X on "Extra settings", "Voices", "Minimap" or "Music"
// opens its box
// (as MenuShow does
// for Sound) and enters MOD_STEP_BOX. Its tap is consumed (MENU_STEP_SYSTEM
// would buzz). The info bar text follows our rows (it is shown after this)
void ModSysOptInput(s32* nav, u8 nOptions, u32 type) {
    MenuContext* pop = &g_Menus[MENU_DG_CFG_SOUND];
    s32 last = MAP_ROW_SHOWN() ? MUS_ROW : VOI_ROW;
    s32 row = SYS_ROW(*nav);

    if (row > last) {
        row = last; // (an older save's row, or the Minimap row gone)
    }
    MenuHandleCursorInput(&row, last + 1, type);
    g_SysRow = row;
    *nav = row > VOI_ROW ? VOI_ROW : row;
    SysOptBarText(row >= ROW ? row - ROW : 0);
    if (row >= ROW && (g_pads[0].tapped & SYSOPT_SELECT)) {
        g_PopKind = g_RowKind[row - ROW];
        g_PopRow = 0;
        pop->cursorX = POP_X;
        pop->cursorY = POP_Y;
        pop->cursorW = POP_W;
        pop->cursorH = POP_H;
        pop->unk1C = 3;
        pop->unk1D = 0;
        g_MenuStep = MOD_STEP_BOX;
        g_api.PlaySfx(SFX_UI_CONFIRM);
        g_pads[0].tapped = 0;
        g_pads[0].repeat = 0;
    }
}
#endif
