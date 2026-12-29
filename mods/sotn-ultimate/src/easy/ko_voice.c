// SPDX-License-Identifier: AGPL-3.0-or-later
// Links into: the resident module (tools/build_resident.sh). SOTN Ultimate (Korean build): see ko_voice.h. A voice starts as a
// command in DRA's sound ring (g_SoundCommandRingBuffer, src/dra/sound.c PlaySfx), as 1.6's own subtitles read it.
#include <game.h>
#include <sfx.h>
#include "ko_voice.h"
#include "ko_voice_str.h" // tools/gen_ko_voice.py

#define VO_RING 0x100 // (dra.h MAX_SND_COUNT)
extern s16 g_SoundCommandRingBufferWritePos;
extern s16 g_SoundCommandRingBuffer[];
extern s16 g_sfxRingBufferWritePos;
extern SfxRingBufferItem g_SfxRingBuffer[];
#define FLD_FIRST 0xE7 // (0x6E7, the first voice: the ring holds id - 0x600)

static s16 g_FldRead __attribute__((section(".data"))) = -1;
KoFldQ g_KoFldQ __attribute__((section(".data"))) = {0, 0}; // (not static: cc1 puts a static zero in .bss)

// g_KoVoLines, one after another (as g_KoSub8Lines): the voice id (2 bytes; + 0x4000: under the familiar, 0x8000: the next one
// goes on with it), a quarter of its frames, the two rows of text, each ended by a 0
static s16 g_VoRead __attribute__((section(".data"))) = -1;
static s16 g_VoTimer __attribute__((section(".data"))) = 0;
static const u8* g_VoLine __attribute__((section(".data"))) = NULL;
static s16 g_VoNew __attribute__((section(".data"))) = 0; // 1: g_VoLine is to be shown, 2: the line is over

static const u8* VoEnd(const u8* p) { // the byte after the 0
    while (*p++) {
    }
    return p;
}

// the line of a voice in a table, or NULL
static const u8* KoVoFind(const u8* p, const u8* end, s32 id) {
    for (; p < end; p = VoEnd(VoEnd(p + 3))) {
        if (((p[0] | (p[1] << 8)) & 0x3FFF) == id) {
            return p;
        }
    }
    return NULL;
}

// input/pad.c, at the frame's end: DRA's sound step, right after it, takes the commands out of the ring
void ModSubScan(void) {
    const u8* p;
    s32 id, i, w = g_sfxRingBufferWritePos;

    // the field voices: only their ids here (this is the vertical blank); the same one twice in a frame plays once
    if (g_FldRead < 0) {
        g_FldRead = w;
    }
    g_KoFldQ.time = g_Timer;
    g_KoFldQ.n = 0;
    while (g_FldRead != w) {
        id = g_SfxRingBuffer[g_FldRead].sndId;
        g_FldRead = (g_FldRead + 1) & (VO_RING - 1);
        for (i = 0; i < g_KoFldQ.n && g_KoFldQ.id[i] != id; i++) {
        }
        if (id >= FLD_FIRST && i == g_KoFldQ.n && i < KO_FLD_Q) {
            g_KoFldQ.id[g_KoFldQ.n++] = id;
        }
    }
    w = g_SoundCommandRingBufferWritePos;

    if (g_VoRead < 0) {
        g_VoRead = w;
    }
    while (g_VoRead != w) {
        id = g_SoundCommandRingBuffer[g_VoRead];
        g_VoRead = (g_VoRead + 1) & (VO_RING - 1);
        if (id == SET_UNK_90 && g_VoLine) { // (the voice was stopped)
            g_VoLine = NULL;
            g_VoNew = 2;
        }
        p = KoVoFind(g_KoVoLines, g_KoVoLines + sizeof(g_KoVoLines), id);
        if (p) {
            g_VoLine = p;
            g_VoNew = 1;
        }
    }
}

static const u8* KoVoTick(void) {
    s32 n = g_VoNew;

    g_VoNew = 0;
    if (n == 0 && g_VoLine && --g_VoTimer <= 0) {
        n = 2;
        if (g_VoLine[1] & 0x80) {
            g_VoLine = VoEnd(VoEnd(g_VoLine + 3));
            n = 1;
        }
    }
    if (n == 1) {
        g_VoTimer = g_VoLine[2] * 4;
        return g_VoLine;
    }
    if (n == 2) {
        g_VoLine = NULL;
        return KO_VO_STOP;
    }
    return NULL;
}

static const u8* KoVoCell(u16 code) {
    s32 i;

    for (i = 0; i < KO_VO_NAUX; i++) {
        if (g_KoVoCode[i] == code) {
            return &g_KoVoCell[i * 8];
        }
    }
    return NULL;
}

const KoVoice g_KoVoice = {KoVoTick, KoVoCell, KoVoFind, &g_KoFldQ};
