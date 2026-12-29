// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the voices no text box shows (the Librarian's, the sword's, the Nose Devil's, the Sprite's ...):
// which line is up is worked out in the resident (ko_voice.c), drawn by the familiars' subtitles' code (newarea_sub.c)
// the sounds of one frame a field voice's line may belong to (ko_voice.c ModSubScan writes, newarea_sub.c FldTick reads)
#define KO_FLD_Q 6
typedef struct {
    u32 time; // g_Timer of that frame
    s16 n;
    s16 id[KO_FLD_Q];
} KoFldQ;
typedef struct {
    const u8* (*tick)(void); // every frame of play: a line to show, KO_VO_STOP: none any more, NULL: as it was
    const u8* (*cell)(u16 code);   // the 8 B cell of a character the plate lacks, or NULL
    const u8* (*find)(const u8* p, const u8* end, s32 id); // a voice's line in a table (ko_voice.c)
    KoFldQ* fld;
} KoVoice;
#define KO_VO_STOP ((const u8*)1)
#define KO_VOICE ((const KoVoice*)MOD_RES->soundTracks) // (the resident header's word 1.6 has its Sound mode list in; ours is in SEL and LIB)
