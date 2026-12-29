// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate: included by src/st/lib/e_shop.c (at file scope, in place,
// after the Sound test's track tables)
//
// The Japanese voice cast's messages in the Librarian's menu, with the JP
// dub: an "Interviews" row above Exit opens the Sound test's
// window with them alone (the Sound test itself stays retail's). The Japanese
// release's sound test (音楽鑑賞) played eight messages recorded in August 1995
// (「平成７年８月に収録され たものです。」); the US release kept their XA
// streams (include/sfx.h JP_VO_*_MESSAGE, US configs 0x344-0x34B) but nothing
// played them, and the XA repack muted them
// (mods/sotn-ultimate/tools/repack_xa.py JP_IDS). Each plays with English
// subtitles (their Japanese transcribed, translated by hand: a draft to check;
// the text and its times are all here).
//
// Data only in .rodata and BSS: the overlay's .data must not move (its
// cutscene script is checked at its retail address, mod_psp_script.h).
#if defined(MOD_ULTIMATE) && VERSION == VER_US
// the Sound test plays the title screen's Sound mode list (the resident's
// g_ModSoundTracks: its order and names, the Saturn and PSP tracks, both
// Nocturnes; 2026-12-11, after Gerardo (aquagon)'s add-on, which
// does the same with a copy of the list)
#define MOD_LIB_TRACKS MOD_SOUND_TRACKS
#if defined(MOD_KO)
// (the list itself is here, not in the resident: SEL has its own with the Korean names, and only the Sound test is left)
#define g_ModSoundTracks g_LibTracks
#define MOD_SOUND_TRACKS_ATTR __attribute__((section(".rodata")))
#include "sound_tracks.c"
#undef g_ModSoundTracks
#define MOD_LIB_LIST g_LibTracks
#else
#define MOD_LIB_LIST (MOD_RES->soundTracks)
#endif
#define MOD_LIB_CAST 8
#define MOD_LIB_ROWS 7
#define MOD_LIB_FPS 60 // (cue times below in frames: seconds x 60)
#define T(s) ((u16)((s) * MOD_LIB_FPS))

typedef struct {
    u16 t;         // start, frames into the message (the last: its end)
    const char* a; // its lines (b NULL: one line; a NULL: the end)
    const char* b;
} ModLibCue;

#if defined(MOD_KO)
// (from the Japanese recordings, heard twice: parakeet-ja and whisper; the times are the recordings' own)
static const ModLibCue g_LibCue0[] = {
    // 서큐버스 역의 / 후카미 리카입니다.
    {T(0.0), "\xF0\x61\xF0\x8B\xF1\x8E\xF0\x68\x00\xF1\xCC\xF0\x7C\xFF\x00", "\xF0\xF0\xF2\x06\xF0\x57\x00\xF0\x50\xF2\x06\xF0\xDD\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 소리를 잔뜩 냈더니 / 배가 고파졌어요.
    {T(2.0), "\xF0\x65\xF0\x50\xF0\xC6\x00\xF2\xDE\xF0\x26\x00\xF2\x6C\xF1\x3C\xF1\x36\xFF\x00", "\xF0\xA8\xF0\x40\x00\xF0\xBD\xF0\x92\xF2\xE5\xF0\x71\xF0\x78\x0E\xFF\x00"},
    // 누가 밥 좀 사 주세요.
    {T(5.5), "\xF1\x33\xF0\x40\x00\xF1\x8C\x00\xF2\xE6\x00\xF0\xAB\x00\xF0\x82\xF1\xAE\xF0\x78\x0E\xFF\x00", NULL},
    {T(7.6), NULL, NULL}};
static const ModLibCue g_LibCue1[] = {
    // 시이나 헤키루입니다.
    {T(0.0), "\xF0\x69\xF0\x7D\xF0\x9F\x00\xF2\x45\xF0\xE4\xF1\x67\xF0\xDD\xF1\x36\xF0\x49\x0E\xFF\x00", NULL},
    // 클리어하신 분, / 축하드려요.
    {T(1.8), "\xF0\xE3\xF0\x50\xF0\x71\xF0\xA3\xF0\x6A\x00\xF1\x9B\x0C\xFF\x00", "\xF2\x00\xF0\xA3\xF0\xB2\xF1\x63\xF0\x78\x0E\xFF\x00"},
    // 긴 여행이었죠, / 긴 여정이었죠.
    {T(5.5), "\xF1\x0D\x00\xF0\xD7\xF2\x42\xF0\x7D\xF1\xC9\xF2\xE9\x0C\xFF\x00", "\xF1\x0D\x00\xF0\xD7\xF0\x81\xF0\x7D\xF1\xC9\xF2\xE9\x0E\xFF\x00"},
    // 밥은 꼬박꼬박 / 챙겨 드시면서 하셨나요?
    {T(9.6), "\xF1\x8C\xF1\xD9\x00\xF2\x64\xF0\x58\xF2\x64\xF0\x58\xFF\x00", "\xF1\xF9\xF2\x81\x00\xF0\xB2\xF0\x69\xF1\x81\xF0\x61\x00\xF0\xA3\xF2\xBB\xF0\x9F\xF0\x78\x1F\xFF\x00"},
    // 한숨도 안 자고 / 밤늦게까지 한다든가...
    {T(13.5), "\xF0\x95\xF2\xBE\xF1\x41\x00\xF0\x6E\x00\xF1\xDE\xF0\xBD\xFF\x00", "\xF2\xAB\xF0\x24\xF0\xBC\xF1\x11\xF0\x85\x00\xF0\x95\xF0\x49\xF1\x46\xF0\x40\x0E\x0E\x0E\xFF\x00"},
    // 이래저래 몇 시간씩 / 걸려서 하셨을 텐데요.
    {T(18.1), "\xF0\x7D\xF1\x59\xF0\xDE\xF1\x59\x00\xF3\xE0\x00\xF0\x69\xF0\xAE\xF0\x20\xFF\x00", "\xF0\xF7\xF1\x63\xF0\x61\x00\xF0\xA3\xF2\xBB\xF0\xB4\x00\xF3\xB8\xF1\x3F\xF0\x78\x0E\xFF\x00"},
    // 3킬로쯤 홀쭉해졌다든가 / 그런 건 아니시죠?
    {T(23.1), "\x13\xF0\xE5\xF0\xA0\xF0\x22\x00\xF0\x98\xF0\x21\xF0\xB9\xF2\xE5\xF0\x49\xF1\x46\xF0\x40\xFF\x00", "\xF1\x08\xF1\x5E\x00\xF0\xBB\x00\xF0\x6C\xF1\x36\xF0\x69\xF2\xE9\x1F\xFF\x00"},
    // 그래도 한 번 더, 이번엔 / 다른 방식으로 도전해도
    {T(27.5), "\xF1\x08\xF1\x59\xF1\x41\x00\xF0\x95\x00\xF0\xCC\x00\xF1\x3C\x0C\x00\xF0\x7D\xF0\xCC\xF1\xCA\xFF\x00", "\xF0\x49\xF0\xC5\x00\xF0\xCA\xF1\xB8\xF0\xDC\xF0\xA0\x00\xF1\x41\xF1\xE4\xF0\xB9\xF1\x41\xFF\x00"},
    // 재미있을지 몰라요.
    {T(31.0), "\xF1\xE3\xF0\x57\xF1\xDD\xF0\xB4\xF0\x85\x00\xF0\x56\xF0\x4B\xF0\x78\x0E\xFF\x00", NULL},
    // 그럼, 정말로 / 축하드립니다.
    {T(34.2), "\xF1\x08\xF1\x60\x0C\x00\xF0\x81\xF1\x76\xF0\xA0\xFF\x00", "\xF2\x00\xF0\xA3\xF0\xB2\xF3\x3B\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 마지막엔 다 같이 / "코나미" 하고 외쳐 볼까요?
    {T(37.2), "\xF0\x52\xF0\x85\xF1\x73\xF1\xCA\x00\xF0\x49\x00\xF2\xEC\xF0\x7D\xFF\x00", "\x02\xF0\x8A\xF0\x9F\xF0\x57\x02\x00\xF0\xA3\xF0\xBD\x00\xF1\xD3\xF2\xF9\x00\xF0\x5B\xF1\x11\xF0\x78\x1F\xFF\x00"},
    // 갑니다. 하나, 둘, 셋!
    {T(40.4), "\xF0\xF4\xF1\x36\xF0\x49\x0E\x00\xF0\xA3\xF0\x9F\x0C\x00\xF2\x83\x0C\x00\xF0\x25\x01\xFF\x00", NULL},
    // 코나미!
    {T(43.4), "\xF0\x8A\xF0\x9F\xF0\x57\x01\xFF\x00", NULL},
    {T(45.1), NULL, NULL}};
static const ModLibCue g_LibCue2[] = {
    // 리히터 역의 / 야나다 키요유키입니다.
    {T(0.0), "\xF0\x50\xF2\x4E\xF2\x1E\x00\xF1\xCC\xF0\x7C\xFF\x00", "\xF1\xC5\xF0\x9F\xF0\x49\x00\xF0\xE4\xF0\x78\xF0\x7B\xF0\xE4\xF0\xDD\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 자네, 게임만 / 하고 있지 말고
    {T(2.5), "\xF1\xDE\xF1\x2C\x0C\x00\xF0\xBC\xF1\xDB\xF1\x74\xFF\x00", "\xF0\xA3\xF0\xBD\x00\xF1\xDD\xF0\x85\x00\xF1\x76\xF0\xBD\xFF\x00"},
    // 가끔은 몸도 / 단련하자고.
    {T(5.6), "\xF0\x40\xF1\x1A\xF1\xD9\x00\xF2\xA3\xF1\x41\xFF\x00", "\xF0\xC0\xF2\x96\xF0\xA3\xF1\xDE\xF0\xBD\x0E\xFF\x00"},
    // 충실한 일생을 / 보내시길 바랍니다.
    {T(8.5), "\xF2\xFD\xF1\xB9\xF0\x95\x00\xF0\x7F\xF1\xA9\xF0\xB4\xFF\x00", "\xF0\xA5\xF1\x23\xF0\x69\xF1\x0E\x00\xF1\x8A\xF3\xE2\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 그럼.
    {T(11.7), "\xF1\x08\xF1\x60\x0E\xFF\x00", NULL},
    {T(13.2), NULL, NULL}};
static const ModLibCue g_LibCue3[] = {
    // 겉보기엔 18세, / 실제로는 400세인
    {T(0.0), "\xF3\x03\xF0\xA5\xF0\x46\xF1\xCA\x00\x11\x18\xF1\xAE\x0C\xFF\x00", "\xF1\xB9\xF1\xE7\xF0\xA0\xF0\xBF\x00\x14\x10\x10\xF1\xAE\xF0\x7E\xFF\x00"},
    // 알루카드 역을 맡은 / 오키아유 료타로입니다.
    {T(3.2), "\xF0\x6F\xF1\x67\xF2\x06\xF0\xB2\x00\xF1\xCC\xF0\xB4\x00\xF3\x5D\xF1\xD9\xFF\x00", "\xF0\x77\xF0\xE4\xF0\x6C\xF0\x7B\x00\xF0\x9D\xF0\x8D\xF0\xA0\xF0\xDD\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 꽤나 정말 멋있는, / 뭐라고 할까요,
    {T(7.3), "\xF1\x16\xF0\x9F\x00\xF0\x81\xF1\x76\x00\xF1\x7E\xF1\xDD\xF0\xBF\x0C\xFF\x00", "\xF2\xA7\xF0\x4B\xF0\xBD\x00\xF3\x18\xF1\x11\xF0\x78\x0C\xFF\x00"},
    // 아름다운 사람이죠.
    {T(11.3), "\xF0\x6C\xF0\x4F\xF0\x49\xF0\xDB\x00\xF0\xAB\xF1\x57\xF0\x7D\xF2\xE9\x0E\xFF\x00", NULL},
    // 대사도 제법 / 중후했고요,
    {T(13.3), "\xF0\x4A\xF0\xAB\xF1\x41\x00\xF1\xE7\xF1\x90\xFF\x00", "\xF0\xA6\xF0\xF0\xF3\x19\xF0\xBD\xF0\x78\x0C\xFF\x00"},
    // 야나다 씨하고 / 팽팽하게 맞섰는데
    {T(16.9), "\xF1\xC5\xF0\x9F\xF0\x49\x00\xF1\xC1\xF0\xA3\xF0\xBD\xFF\x00", "\xF0\x27\xF0\x27\xF0\xA3\xF0\xBC\x00\xF1\x79\xF2\xBA\xF0\xBF\xF1\x3F\xFF\x00"},
    // 이런 걸 제 입으로 / 말해도 되는 걸까요?
    {T(20.5), "\xF0\x7D\xF1\x5E\x00\xF0\xF7\x00\xF1\xE7\x00\xF0\xDD\xF0\xDC\xF0\xA0\xFF\x00", "\xF1\x76\xF0\xB9\xF1\x41\x00\xF2\x80\xF0\xBF\x00\xF0\xF7\xF1\x11\xF0\x78\x1F\xFF\x00"},
    // 아주 재미있었습니다.
    {T(22.6), "\xF0\x6C\xF0\x82\x00\xF1\xE3\xF0\x57\xF1\xDD\xF1\xC9\xF2\xC0\xF1\x36\xF0\x49\x0E\xFF\x00", NULL},
    // 여러분도 재미있게 / 즐기셨나요?
    {T(24.4), "\xF0\xD7\xF1\x5D\xF1\x9B\xF1\x41\x00\xF1\xE3\xF0\x57\xF1\xDD\xF0\xBC\xFF\x00", "\xF0\x23\xF0\x46\xF2\xBB\xF0\x9F\xF0\x78\x1F\xFF\x00"},
    {T(27.1), NULL, NULL}};
static const ModLibCue g_LibCue4[] = {
    // 사토 마사하루입니다.
    {T(0.0), "\xF0\xAB\xF2\x22\x00\xF0\x52\xF0\xAB\xF0\xA3\xF1\x67\xF0\xDD\xF1\x36\xF0\x49\x0E\xFF\x00", NULL},
    // 게임 깨서 다행이구먼.
    {T(1.6), "\xF0\xBC\xF1\xDB\x00\xF1\x13\xF0\x61\x00\xF0\x49\xF2\x42\xF0\x7D\xF0\x44\xF1\x7D\x0E\xFF\x00", NULL},
    // 벌써 끝난 건가?
    {T(3.8), "\xF2\xAD\xF0\xD5\x00\xF2\x68\xF2\x6A\x00\xF0\xBB\xF0\x40\x1F\xFF\x00", NULL},
    // 다음에 또 / 어디선가 만나세.
    {T(5.8), "\xF0\x49\xF0\xAC\xF0\x74\x00\xF2\x88\xFF\x00", "\xF0\x71\xF1\x4A\xF1\xAA\xF0\x40\x00\xF1\x74\xF0\x9F\xF1\xAE\x0E\xFF\x00"},
    {T(7.7), NULL, NULL}};
static const ModLibCue g_LibCue5[] = {
    // 액션 게임용 대사는 / 정말 지치는군!
    {T(0.0), "\xF0\x70\xF1\xB1\x00\xF0\xBC\xF1\xDB\xF1\xD5\x00\xF0\x4A\xF0\xAB\xF0\xBF\xFF\x00", "\xF0\x81\xF1\x76\x00\xF0\x85\xF2\x02\xF0\xBF\xF1\x02\x01\xFF\x00"},
    {T(4.9), NULL, NULL}};
static const ModLibCue g_LibCue6[] = {
    // 마리아 역의 / 요코야마 치사입니다.
    {T(0.0), "\xF0\x52\xF0\x50\xF0\x6C\x00\xF1\xCC\xF0\x7C\xFF\x00", "\xF0\x78\xF0\x8A\xF1\xC5\xF0\x52\x00\xF2\x02\xF0\xAB\xF0\xDD\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 오늘 아침 화장실에 / 시계를 빠뜨렸어요.
    {T(2.1), "\xF0\x77\xF3\xC5\x00\xF0\x6C\xF2\x04\x00\xF0\x99\xF0\x80\xF1\xB9\xF0\x74\xFF\x00", "\xF0\x69\xF0\xFB\xF0\xC6\x00\xF1\xA2\xF2\x8B\xF2\x98\xF0\x71\xF0\x78\x0E\xFF\x00"},
    // 누가 좀 건져 주세요.
    {T(5.3), "\xF1\x33\xF0\x40\x00\xF2\xE6\x00\xF0\xBB\xF2\xE4\x00\xF0\x82\xF1\xAE\xF0\x78\x0E\xFF\x00", NULL},
    // 거짓말이에요. / 제가 직접 건졌어요.
    {T(7.1), "\xF0\xF6\xF2\xED\xF1\x76\xF0\x7D\xF0\x74\xF0\x78\x0E\xFF\x00", "\xF1\xE7\xF0\x40\x00\xF1\xF1\xF3\xAB\x00\xF0\xBB\xF2\xE5\xF0\x71\xF0\x78\x0E\xFF\x00"},
    {T(9.6), NULL, NULL}};
static const ModLibCue g_LibCue7[] = {
    // 야나미 죠지라고 합니다. / 이젠 젊지 않지요.
    {T(0.0), "\xF1\xC5\xF0\x9F\xF0\x57\x00\xF2\xE9\xF0\x85\xF0\x4B\xF0\xBD\x00\xF2\x3F\xF1\x36\xF0\x49\x0E\xFF\x00", "\xF0\x7D\xF2\xE2\x00\xF2\xE1\xF0\x85\x00\xF2\xC5\xF0\x85\xF0\x78\x0E\xFF\x00"},
    // 오랫동안 쭉 / 해 오고 있습니다.
    {T(5.8), "\xF0\x77\xF1\x5C\xF0\x9C\xF0\x6E\x00\xF0\x21\xFF\x00", "\xF0\xB9\x00\xF0\x77\xF0\xBD\x00\xF1\xDD\xF2\xC0\xF1\x36\xF0\x49\x0E\xFF\x00"},
    // 대체로 바보 역이 / 많습니다만,
    {T(8.5), "\xF0\x4A\xF0\x88\xF0\xA0\x00\xF1\x8A\xF0\xA5\x00\xF1\xCC\xF0\x7D\xFF\x00", "\xF1\x75\xF2\xC0\xF1\x36\xF0\x49\xF1\x74\x0C\xFF\x00"},
    // 올해는 더워도 너무 / 더워서 두 손 들었어요.
    {T(11.8), "\xF1\xCF\xF0\xB9\xF0\xBF\x00\xF1\x3C\xF0\xB3\xF1\x41\x00\xF1\x27\xF0\xC7\xFF\x00", "\xF1\x3C\xF0\xB3\xF0\x61\x00\xF0\xC2\x00\xF0\x66\x00\xF1\x47\xF1\xC9\xF0\x71\xF0\x78\x0E\xFF\x00"},
    // 어떻게든 여름을 / 나 보려고 했는데
    {T(17.6), "\xF0\x71\xF2\x87\xF0\xBC\xF1\x46\x00\xF0\xD7\xF0\x4F\xF0\xB4\xFF\x00", "\xF0\x9F\x00\xF0\xA5\xF1\x63\xF0\xBD\x00\xF3\x19\xF0\xBF\xF1\x3F\xFF\x00"},
    // 이젠 나이가 있어서 / 어쩔 도리가 없이
    {T(21.9), "\xF0\x7D\xF2\xE2\x00\xF0\x9F\xF0\x7D\xF0\x40\x00\xF1\xDD\xF0\x71\xF0\x61\xFF\x00", "\xF0\x71\xF2\xF1\x00\xF1\x41\xF0\x50\xF0\x40\x00\xF0\xD6\xF0\x7D\xFF\x00"},
    // 녹초가 돼 버렸어요.
    {T(25.0), "\xF1\x2F\xF0\xB7\xF0\x40\x00\xF2\x7F\x00\xF1\x8E\xF2\x98\xF0\x71\xF0\x78\x0E\xFF\x00", NULL},
    // 누가 좀 살려 주세요.
    {T(27.5), "\xF1\x33\xF0\x40\x00\xF2\xE6\x00\xF0\xCF\xF1\x63\x00\xF0\x82\xF1\xAE\xF0\x78\x0E\xFF\x00", NULL},
    // 그래도 슬슬 / 9월이니까요,
    {T(31.8), "\xF1\x08\xF1\x59\xF1\x41\x00\xF1\xB7\xF1\xB7\xFF\x00", "\x19\xF2\xD5\xF0\x7D\xF1\x36\xF1\x11\xF0\x78\x0C\xFF\x00"},
    // 어떻게든 되지 않을까 / 싶기는 한데
    {T(34.8), "\xF0\x71\xF2\x87\xF0\xBC\xF1\x46\x00\xF2\x80\xF0\x85\x00\xF2\xC5\xF0\xB4\xF1\x11\xFF\x00", "\xF3\xA3\xF0\x46\xF0\xBF\x00\xF0\x95\xF1\x3F\xFF\x00"},
    // 나이가 나이인지라,
    {T(39.1), "\xF0\x9F\xF0\x7D\xF0\x40\x00\xF0\x9F\xF0\x7D\xF0\x7E\xF0\x85\xF0\x4B\x0C\xFF\x00", NULL},
    // 어떻게도 안 될지 / 모르겠네요.
    {T(41.5), "\xF0\x71\xF2\x87\xF0\xBC\xF1\x41\x00\xF0\x6E\x00\xF3\x39\xF0\x85\xFF\x00", "\xF1\x83\xF1\x6D\xF2\x59\xF1\x2C\xF0\x78\x0E\xFF\x00"},
    // 네, 이렇습니다. / 안녕히 계세요.
    {T(44.9), "\xF1\x2C\x0C\x00\xF0\x7D\xF2\x94\xF2\xC0\xF1\x36\xF0\x49\x0E\xFF\x00", "\xF0\x6E\xF2\x72\xF2\x4E\x00\xF0\xFB\xF1\xAE\xF0\x78\x0E\xFF\x00"},
    {T(48.7), NULL, NULL}};
#else
static const ModLibCue g_LibCue0[] = {
    {T(0.0), _S("I'm Rika Fukami,"), _S("who played the Succubus.")},
    {T(2.0), _S("I used my voice so much"), _S("that I got hungry.")},
    {T(5.5), _S("Somebody treat me to dinner!"), NULL},
    {T(7.6), NULL, NULL}};
static const ModLibCue g_LibCue1[] = {
    {T(0.0), _S("Hi, I'm Hekiru Shiina."), NULL},
    {T(2.6), _S("Congratulations to everyone"), _S("who cleared the game!")},
    {T(6.2), _S("It was a long journey,"), _S("a long road, wasn't it?")},
    {T(9.7), _S("Did you remember to eat"), _S("while you played?")},
    {T(13.5), _S("No sleep, playing"), _S("late into the night...")},
    {T(18.5), _S("you must have put in"), _S("hours and hours.")},
    {T(23.1), _S("You didn't waste away and"),
     _S("lose three kilos, did you?")},
    {T(27.6), _S("But taking it on again,"), _S("a different way this time,")},
    {T(31.0), _S("could be fun too."), NULL},
    {T(34.2), _S("So, congratulations, really."), NULL},
    {T(37.2), _S("To finish, shall we shout"), _S("'Konami' together?")},
    {T(40.4), _S("Here we go!"), _S("One, two, three...")},
    {T(43.7), _S("Konami!"), NULL},
    {T(45.1), NULL, NULL}};
static const ModLibCue g_LibCue2[] = {
    {T(0.0), _S("I'm Kiyoyuki Yanada,"), _S("who played Richter.")},
    {T(2.9), _S("You there. Don't just"), _S("play games all day...")},
    {T(6.1), _S("train your body once"), _S("in a while, too.")},
    {T(9.3), _S("I hope you lead"), _S("a fulfilling life.")},
    {T(12.0), _S("Farewell."), NULL},
    {T(13.2), NULL, NULL}};
static const ModLibCue g_LibCue3[] = {
    {T(0.0), _S("I'm Ryotaro Okiayu."), _S("I played Alucard:")},
    {T(3.6), _S("18 to look at,"), _S("400 in truth.")},
    {T(8.1), _S("He's really cool...how"), _S("should I put it,")},
    {T(10.6), _S("a beautiful man, isn't he?"), NULL},
    {T(13.3), _S("His lines were pretty"), _S("understated too,")},
    {T(16.9), _S("and I was up against"), _S("Mr. Yanada...")},
    {T(20.5), _S("should I even be saying"), _S("this about myself?")},
    {T(22.8), _S("It was a lot of fun."), NULL},
    {T(24.8), _S("Did you all enjoy it?"), NULL},
    {T(27.1), NULL, NULL}};
static const ModLibCue g_LibCue4[] = {
    {T(0.0), _S("I'm Masaharu Sato."), NULL},
    {T(2.0), _S("Glad you finished the game."), NULL},
    {T(4.0), _S("Done already?"), NULL},
    {T(6.0), _S("Let's meet again somewhere."), NULL},
    {T(7.7), NULL, NULL}};
static const ModLibCue g_LibCue5[] = {
    {T(0.0), _S("Phew...action-game lines"), _S("wear you out!")},
    {T(4.9), NULL, NULL}};
static const ModLibCue g_LibCue6[] = {
    {T(0.0), _S("I'm Chisa Yokoyama,"), _S("who played Maria.")},
    {T(2.8), _S("This morning I dropped"), _S("my watch in the toilet.")},
    {T(6.0), _S("Somebody please fish it out."), NULL},
    {T(7.8), _S("Just kidding."), _S("I fished it out myself.")},
    {T(9.6), NULL, NULL}};
static const ModLibCue g_LibCue7[] = {
    {T(0.0), _S("My name is Joji Yanami,"), _S("and I am no longer young.")},
    {T(5.8), _S("I've been at this"), _S("a long, long time.")},
    {T(8.6), _S("Mostly I get cast as fools."), NULL},
    {T(11.8), _S("This year it's been hot,"), _S("so hot. It's done me in.")},
    {T(17.8), _S("I meant to get through"), _S("the summer somehow,")},
    {T(21.9), _S("but at my age, there's"), _S("nothing to be done.")},
    {T(25.8), _S("I'm all worn out."), NULL},
    {T(29.4), _S("Somebody help me, please."), NULL},
    {T(32.5), _S("Still, it'll be"), _S("September soon,")},
    {T(35.5), _S("so I expect things"), _S("will work out...")},
    {T(39.8), _S("but I'm getting on,"), _S("you know,")},
    {T(41.6), _S("so maybe nothing will help."), NULL},
    {T(46.1), _S("Well, that's how it is."), _S("Goodbye.")},
    {T(48.7), NULL, NULL}};
#endif
#undef T

static const ModLibCue* const g_LibCues[MOD_LIB_CAST] = {
    g_LibCue0, g_LibCue1, g_LibCue2, g_LibCue3,
    g_LibCue4, g_LibCue5, g_LibCue6, g_LibCue7};
// (each with the role the list names: Japanese Wikipedia's cast list and
// Dengeki Online; Sato is also the Ferryman and Death, Shiina young Maria)
#if defined(MOD_KO)
static const char* const g_LibCastName[MOD_LIB_CAST] = {
    "\xF0\xF0\xF2\x06\xF0\x57\x00\xF0\x50\xF2\x06\x00\x08\xF0\x61\xF0\x8B\xF1\x8E\xF0\x68\x09\xFF\x00", // 후카미 리카 (서큐버스)
    "\xF0\x69\xF0\x7D\xF0\x9F\x00\xF2\x45\xF0\xE4\xF1\x67\x00\x08\xF0\x78\xF0\x81\x09\xFF\x00", // 시이나 헤키루 (요정)
    "\xF1\xC5\xF0\x9F\xF0\x49\x00\xF0\xE4\xF0\x78\xF0\x7B\xF0\xE4\x00\x08\xF0\x50\xF2\x4E\xF2\x1E\x09\xFF\x00", // 야나다 키요유키 (리히터)
    "\xF0\x77\xF0\xE4\xF0\x6C\xF0\x7B\x00\xF0\x9D\xF0\x8D\xF0\xA0\x00\x08\xF0\x6F\xF1\x67\xF2\x06\xF0\xB2\x09\xFF\x00", // 오키아유 료타로 (알루카드)
    "\xF0\xAB\xF2\x22\x00\xF0\x52\xF0\xAB\xF0\xA3\xF1\x67\x00\x08\xF0\xAB\xF0\x61\x09\xFF\x00", // 사토 마사하루 (사서)
    "\xF1\xD2\xF2\x06\xF1\x83\xF2\x22\x00\xF1\x2E\xF0\x50\xF0\x77\x00\x08\xF0\xB2\xF0\x4B\xF2\x16\xF0\x4B\x09\xFF\x00", // 와카모토 노리오 (드라큘라)
    "\xF0\x78\xF0\x8A\xF1\xC5\xF0\x52\x00\xF2\x02\xF0\xAB\x00\x08\xF0\x52\xF0\x50\xF0\x6C\x09\xFF\x00", // 요코야마 치사 (마리아)
    "\xF1\xC5\xF0\x9F\xF0\x57\x00\xF2\xE9\xF0\x85\x00\x08\xF0\x6D\xF0\x52\x09\xFF\x00", // 야나미 죠지 (악마)
};
#else
static const char* const g_LibCastName[MOD_LIB_CAST] = {
    _S("Rika Fukami (Succubus)"),    _S("Hekiru Shiina (Fairy)"),
    _S("Kiyoyuki Yanada (Richter)"), _S("Ryotaro Okiayu (Alucard)"),
    _S("Masaharu Sato (Librarian)"), _S("Norio Wakamoto (Dracula)"),
    _S("Chisa Yokoyama (Maria)"),    _S("Joji Yanami (Demon)")};
#endif

// the message playing's start (BSS: set when the window opens; the playing
// one's index, g_LibCastOn, is after the words: the stage's BSS is packed
// unaligned, a byte before them put g_LibBox at an odd address and the
// Sound test crashed on it, 2026-12-18)
static u32 g_LibCastT0;
// the subtitles' box (the window's last 5 primitives: a half-blended dark
// blue fill and a grey frame, as the menus'), centred above the minimap's
// place (the same with the minimap off; 2026-12-09, mock A at B's
// width); NULL in the Sound test
static Primitive* g_LibBox;
// its width: the widest line of all the messages, plus a margin, centred
// (one box for all of them; 2026-12-09: the text overflowed a fixed
// one); its height: two lines
#define LIB_BOX_PAD 8
#define LIB_BOX_Y0 147
#define LIB_BOX_Y1 179
#define LIB_SUB_Y 153 // two lines (one: centred in the box)
#if defined(MOD_KO)
#define LIB_SUB_DY 14
#else
#define LIB_SUB_DY 11
#endif

// the main menu's row (D_us_80181310's format: a left margin, the text;
// no margin: a character wider than "Enemy list", its margin 1 put it right
// of centre, in the menu and in the label the menu shrinks to;
// 2026-12-09)
#if defined(MOD_KO)
static const char g_LibMenuMessages[] = "\x06\xF0\x7E\xF0\xAB\xF1\x76"; // 인사말 (as D_us_80181310)
#else
static const char g_LibMenuMessages[] =
    "\000"
    "Interviews";
#endif

static const char* ModLibMenuStr(s32 i) {
    return i == MOD_LIB_ROW_MESSAGES ? g_LibMenuMessages : D_us_80181310[i];
}

// with the JP dub, the row goes above Exit (the lists' last row)
static void ModLibMenuRows(Entity* self) {
    s32 n = self->ext.et_801B15C0.unk84;

    if (!MOD_JP_DUB_ON()) {
        return;
    }
    self->ext.et_801B15C0.unk88[n] = self->ext.et_801B15C0.unk88[n - 1];
    self->ext.et_801B15C0.unk88[n - 1] = MOD_LIB_ROW_MESSAGES;
    self->ext.et_801B15C0.unk84 = n + 1;
}

// the Sound test's entity (func_us_801B8A00): params 1 = the messages
#define MOD_LIB_IS_CAST(self) ((self)->params == 1)
static s32 ModLibCount(Entity* self) {
    return MOD_LIB_IS_CAST(self) ? MOD_LIB_CAST : MOD_LIB_TRACKS;
}
// the list's last first row
#define MOD_LIB_LAST (ModLibCount(self) - MOD_LIB_ROWS)

static const char* ModLibName(Entity* self, s32 i) {
    return MOD_LIB_IS_CAST(self) ? g_LibCastName[i]
                                 : MOD_LIB_LIST[i].name;
}

// the pick: retail's track, or a message (its XA voice:
// JP_VO_FUKAMI_RIKA_MESSAGE on, in order) and its subtitles' start
// MU_NOCTURNE plays the PSP's English recording with the PSP dub (both dub
// bits clear) and the Japanese one otherwise (src/dra/sound.c ModXaConfig,
// as its stream starts or loops): as the title's Sound mode does, its two
// rows set the dub bits for the one picked while it plays; the player's
// own come back before any other track and as the Sound test closes
#define MOD_LIB_DUB_BITS (MOD_FLAG_PS1_DUB | MOD_FLAG_JP_DUB)
static u32 g_LibDubKeep; // 0x100 | the player's dub bits, while forced
// the message playing (its index + 1; 0: none), after the words above
static u8 g_LibCastOn;
static void ModLibDubRestore(void) {
    if (g_LibDubKeep) {
        MOD_STATUS_FLAGS = (MOD_STATUS_FLAGS & ~MOD_LIB_DUB_BITS) |
                           (g_LibDubKeep & MOD_LIB_DUB_BITS);
        g_LibDubKeep = 0;
    }
}

static void ModLibPlay(Entity* self, s32 i) {
    u16 id;

    if (!MOD_LIB_IS_CAST(self)) {
        ModLibDubRestore();
        id = MOD_LIB_LIST[i].id;
        if ((id & 0x7FFF) == MU_NOCTURNE) {
            g_LibDubKeep = 0x100 | (MOD_STATUS_FLAGS & MOD_LIB_DUB_BITS);
            MOD_STATUS_FLAGS &= ~MOD_LIB_DUB_BITS;
            if (id == MOD_SOUND_NOCTURNE_JP) {
                MOD_STATUS_FLAGS |= MOD_FLAG_JP_DUB;
            }
        }
        g_api.PlaySfx(id & 0x7FFF);
        return;
    }
    g_api.PlaySfx(JP_VO_FUKAMI_RIKA_MESSAGE + i);
    g_LibCastOn = i + 1;
    g_LibCastT0 = g_GameTimer;
}

static s16 ModLibWidth(const char* s);

// the window's primitives, as it opens (func_us_801B8A00 step 0)
static void ModLibInit(Entity* self) {
    Primitive* p;
    const ModLibCue* c;
    s32 i, n, w, x0, x1;

    g_LibCastOn = 0;
    g_LibBox = NULL;
    if (!MOD_LIB_IS_CAST(self)) {
        return;
    }
    for (n = 0, p = &g_PrimBuf[self->primIndex]; p; p = p->next) {
        n++;
    }
    for (i = 0, p = &g_PrimBuf[self->primIndex]; i < n - 5; i++) {
        p = p->next;
    }
    for (w = 0, i = 0; i < MOD_LIB_CAST; i++) {
        for (c = g_LibCues[i]; c->a; c++) {
            n = ModLibWidth(c->a);
            w = n > w ? n : w;
            if (c->b) {
                n = ModLibWidth(c->b);
                w = n > w ? n : w;
            }
        }
    }
    x0 = 128 - w / 2 - LIB_BOX_PAD;
    x1 = 128 + (w + 1) / 2 + LIB_BOX_PAD;
    g_LibBox = p;
    p->type = PRIM_G4;
    PRED(p) = 0;
    PGRN(p) = 0;
    PBLU(p) = 0x40;
    p->x0 = p->x2 = x0;
    p->x1 = p->x3 = x1;
    p->y0 = p->y1 = LIB_BOX_Y0;
    p->y2 = p->y3 = LIB_BOX_Y1;
    p->priority = 0x1FB;
    p->drawMode = DRAW_HIDE;
    for (i = 0; i < 4; i++) {
        p = p->next;
        p->type = PRIM_LINE_G2;
        p->r0 = p->r1 = p->g0 = p->g1 = p->b0 = p->b1 = 0x80;
        p->x0 = i == 3 ? x1 : x0;
        p->x1 = i == 2 ? x0 : x1;
        p->y0 = i == 1 ? LIB_BOX_Y1 : LIB_BOX_Y0;
        p->y1 = i == 0 ? LIB_BOX_Y0 : LIB_BOX_Y1;
        p->priority = 0x1FC;
        p->drawMode = DRAW_HIDE;
    }
}

static void ModLibBox(s32 on) {
    Primitive* p = g_LibBox;
    s32 i;

    if (!p) {
        return;
    }
    p->drawMode = on ? DRAW_TPAGE | DRAW_COLORS | DRAW_TRANSP : DRAW_HIDE;
    for (i = 0; i < 4; i++) {
        p = p->next;
        p->drawMode = on ? DRAW_DEFAULT : DRAW_HIDE;
    }
}

// prims drawn by the 8 px font from p (func_us_801B1064), at priority pr:
// 0x11 the list (drawn into the box's off-screen picture between its
// environment prims at 0x10 and 0x13), 0x1FC on the screen
static Primitive* ModLibText(
    Primitive* p, s16 x, s16 y, const char* s, u16 pr) {
    Primitive* q = func_us_801B1064(p, x, y, s, 0x196);

    for (; p != q && p != NULL; p = p->next) {
        p->priority = pr;
    }
    return q;
}

// a line's width as func_us_801B1064 draws it: a space 4 px, i and l 7,
// an apostrophe 6, the others 8 (the game's strings end 0xFF 0x00)
static s16 ModLibWidth(const char* s) {
    s16 w = 0;
    u8 ch;

    while ((ch = *s++) != 0xFF) {
#if defined(MOD_KO)
        if ((ch & 0xFC) == 0xF0) { // (a Hangul pair)
            s++;
            w += 12;
            continue;
        }
#endif
        w += !ch                              ? 4
             : ch == CH('i') || ch == CH('l') ? 7
             : ch == CH('\'')                 ? 6
                                              : 8;
    }
    return w;
}

// func_us_801B8958: the list's 7 rows, then the subtitles of the message
// playing (centred, near the screen's bottom), then the rest hidden
static void ModLibDraw(Primitive* prim, Entity* self) {
    const ModLibCue* c;
    s16 y;
    s32 i, j, t, on;

    y = 16;
    j = self->ext.et_801B6F30.unk82;
    for (i = 0; i < MOD_LIB_ROWS; i++, j++) {
        prim = ModLibText(prim, 16, y, ModLibName(self, j), 0x11);
        y += 12;
    }
    on = 0;
    if (g_LibCastOn) {
        t = g_GameTimer - g_LibCastT0;
        c = g_LibCues[g_LibCastOn - 1];
        while (c[1].a && c[1].t <= t) {
            c++;
        }
        if (!c->a || (!c[1].a && c[1].t <= t)) {
            g_LibCastOn = 0; // (its end)
        } else {
            on = 1;
#if defined(MOD_KO) // (12 px characters)
            y = c->b ? LIB_SUB_Y - 1 : LIB_SUB_Y + 6;
#else
            y = c->b ? LIB_SUB_Y : LIB_SUB_Y + 5;
#endif
            prim =
                ModLibText(prim, 128 - ModLibWidth(c->a) / 2, y, c->a, 0x1FD);
            if (c->b) {
                prim = ModLibText(
                    prim, 128 - ModLibWidth(c->b) / 2, y + LIB_SUB_DY, c->b, 0x1FD);
            }
        }
    }
    ModLibBox(on);
    while (prim != NULL && prim != g_LibBox) {
        prim->drawMode = DRAW_HIDE;
        prim = prim->next;
    }
}
#endif
