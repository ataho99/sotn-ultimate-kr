#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-or-later
# Korean trial: build_disc.sh copy + -DMOD_KO (menus reached by emucap
# memory writes — no TEST_START code in the game).
# Default output build/sotn_kr_P4_trial1.bin (+ auto .cue). build_disc.sh and
# build_cenp.sh are untouched. The trial never rewrites the tracked pad
# defines (MOD_DATA_PAD / MOD_DRA_PAD): the layout check below runs
# report-only, because shrinking those defines from a trial run would change
# the MOD_KO OFF build inputs. Expected result at this step: the check FAILs
# (ko_glyphs +2730B in DRA rodata does not fit the pads) — that output is the
# measurement the next step prescribes from. Do NOT run past the check.
# Copies the result to MOD_OUT (default build/sotn_kr_P4_trial1.bin).
set -euo pipefail
# Go and Rust may live in the author's home; make sure they are on PATH
if [ -f ~/.profile ]; then source ~/.profile; fi
cd "$(dirname "$0")/../../.."
# v1.5 port: game_mod.h includes this generated header (build_ptbr.py --header writes it; PT-BR is off in the KO build)
[ -f mods/sotn-ultimate/include/mod_ptbr_build.h ] ||
    printf '// Written by mods/sotn-ultimate/tools/build_ptbr.py --header\n' \
        > mods/sotn-ultimate/include/mod_ptbr_build.h
OUT=${MOD_OUT:-build/sotn_kr_P4_trial1.bin}
# 3491: a name that already exists is never overwritten (KO_ALLOW_OVERWRITE=1 to override)
if [ -e "$OUT" ] && [ "${KO_ALLOW_OVERWRITE:-0}" != 1 ]; then
    echo "ABORT: output $OUT already exists; pick a new name (KO_ALLOW_OVERWRITE=1 overrides)" >&2
    exit 4
fi
# gen_ko_splice.py defaults REPO to ${SOTN_KR} (main),
# so a worktree build spliced main's yamls, never the worktree's (NO4 KO run
# missing). Point every SOTN_KR consumer at the tree being built.
export SOTN_KR="${SOTN_KR:-$PWD}"
export KO_WK="${KO_WK:-$PWD/ko_data}"
export KO_FONTS="${KO_FONTS:-$KO_WK/fonts}"
# preflight: every static KO input problem (glyph coverage, keys, widths, slot sizes, cell budget, paths, entry
# offsets) listed at once in 1-3 min, before the long build. KO_SKIP_PREFLIGHT=1 skips; a rebuild (exec "$0") does not repeat it.
if [ "${KO_SKIP_PREFLIGHT:-0}" != 1 ] && [ "${KO_PREFLIGHT_DONE:-0}" != 1 ]; then
    python3 mods/sotn-ultimate/tools/ko_preflight.py || { echo "ABORT: ko_preflight found problems (list above; KO_SKIP_PREFLIGHT=1 skips)" >&2; exit 2; }
    export KO_PREFLIGHT_DONE=1
fi
# Korean trial flags. tools/builds/gen.py has no env passthrough for extra
# -D defines, so they are injected with a compiler wrapper first on PATH:
# only mipsel-linux-gnu-cpp evaluates #if (cc1/maspsx/as see preprocessed
# output), so wrapping cpp covers every C translation unit (DRA + overlays).
# Menus are reached by emucap memory writes, not by in-game grants.
KO_WRAPPERS=${MOD_WORK:-$PWD/build/mod-work}/ko_wrappers
mkdir -p "$KO_WRAPPERS"
# 재실행(exec "$0") 때도 PATH 선두의 ko_wrappers를 제외하고 진짜 cpp를 찾는다.
REALCPP=$(PATH="$(echo "$PATH" | tr ':' '\n' | grep -v ko_wrappers | paste -sd: -)" command -v mipsel-linux-gnu-cpp)
[ "$REALCPP" != "$KO_WRAPPERS/mipsel-linux-gnu-cpp" ] || { echo "ABORT: cpp wrapper would exec itself" >&2; exit 2; }
# KO_FIELD_VOICE=1 (default 0, ko_data/빌드레시피.env): the field voices (sound banks) are the Japanese PS1's for every Dub
# (gen_ps1jp_banks.py + game_mod.h MOD_FIELD_*_BANKS); 0 = the banks of 094_02 (PSP / JP / retail by Dub)
FV_DEFS=""
if [ "${KO_FIELD_VOICE:-0}" = 1 ]; then FV_DEFS="-DMOD_FIELD_JP_VOICE"; fi
# KO_DRAMA (095_36, ko_data/빌드레시피.env): only the DEFAULT of the one flag byte in SEL (g_ModDramaFlag, marker "DRMFLAG" + byte;
# 0 = five-line file select menu, 1 = six lines with Drama mode). The Drama code and picture are always built in; the assembling
# tool sets the byte on the disc image when the user's drama CD material is in.
DR_DEFS="-DMOD_DRAMA_DEFAULT=${KO_DRAMA:-0}"
echo "KO_DRAMA=${KO_DRAMA:-0} (flag byte default ${KO_DRAMA:-0})"
cat > "$KO_WRAPPERS/mipsel-linux-gnu-cpp" <<EOF
#!/usr/bin/env bash
exec "$REALCPP" "\$@" -DMOD_KO -DMOD_KO_EQUIP $FV_DEFS $DR_DEFS # KO trial: equipment_ko.h/accessories_ko.h gate (config_us.h); OFF builds never define it
EOF
chmod +x "$KO_WRAPPERS/mipsel-linux-gnu-cpp"
# v1.6: ninja's psx-cc rule (tools/builds/gen.py) runs plain "cpp -nostdinc", the tools' scripts mipsel-linux-gnu-cpp
REALCPP2=$(PATH="$(echo "$PATH" | tr ':' '\n' | grep -v ko_wrappers | paste -sd: -)" command -v cpp)
[ "$REALCPP2" != "$KO_WRAPPERS/cpp" ] || { echo "ABORT: cpp wrapper would exec itself" >&2; exit 2; }
sed "s#^exec \"$REALCPP\"#exec \"$REALCPP2\"#" "$KO_WRAPPERS/mipsel-linux-gnu-cpp" > "$KO_WRAPPERS/cpp"
chmod +x "$KO_WRAPPERS/cpp"
grep -q "^exec \"$REALCPP2\" .*-DMOD_KO " "$KO_WRAPPERS/cpp" || { echo "ABORT: the cpp wrapper has no -DMOD_KO" >&2; exit 2; }
# every compiler rule's preprocessor must be one of the two (a renamed one would build the English game without a word)
for KO_C in $(grep -hoE '[a-z0-9-]*cpp -(nostdinc|I|lang)' tools/builds/gen.py | cut -d' ' -f1 | sort -u); do
    [ -x "$KO_WRAPPERS/$KO_C" ] || { echo "ABORT: gen.py preprocesses with $KO_C, which has no KO wrapper" >&2; exit 2; }
done
export PATH="$KO_WRAPPERS:$PATH"
# Canary: the whole KO renderer hangs on -DMOD_KO reaching
# every DRA TU. Preprocess one TU through the wrapper and abort loudly if
# the KO branch is missing (a silent no-MOD_KO build hangs the menu).
# Canary flaked once with identical wrapper+sources; retry once
# and keep stderr so a real failure is diagnosable (was 2>/dev/null).
KO_CANARY_ERR=$(mktemp)
KO_CANARY_OUT=$(mktemp)
KO_CANARY_CMD="cpp -nostdinc -Isrc/dra -lang-c -Iinclude -Iinclude/psxsdk -undef -Dmips -D__GNUC__=2 -D__OPTIMIZE__ -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DNO_LOGS -DHACKS -DUSE_INCLUDE_ASM -D_internal_version_us -DSOTN_STR -E src/dra/66590.c"
KO_CANARY_OK=0
for KO_TRY in 1 2; do
    if eval "$KO_CANARY_CMD" 2>"$KO_CANARY_ERR" >"$KO_CANARY_OUT" && grep -q "0x801F2020" "$KO_CANARY_OUT"; then
        KO_CANARY_OK=1
        break
    fi
    sleep 5
done
if [ "$KO_CANARY_OK" != 1 ]; then
    echo "ABORT: MOD_KO wrapper is not applying (canary: no KO branch in 66590.c, tried x2)" >&2
    command -v mipsel-linux-gnu-cpp >&2
    head -20 "$KO_CANARY_ERR" >&2
    echo "--- wrapper: ---" >&2
    cat "$KO_WRAPPERS/mipsel-linux-gnu-cpp" >&2
    rm -f "$KO_CANARY_ERR" "$KO_CANARY_OUT"
    exit 2
fi
rm -f "$KO_CANARY_ERR" "$KO_CANARY_OUT"
# the work folder (mods/sotn-ultimate/tools/mod_work.py) and the node the builder's
# TypeScript runs on (22 or later)
export MOD_WORK=${MOD_WORK:-$PWD/build/mod-work}
export NODE=${NODE:-node}
# Retail dirt bytes are patched at fixed offsets; on the mod's moved layout
# they corrupt live data (see tools/dirt_patcher.py)
export SOTN_MOD_NO_DIRT=1
export MOD_KO_DUB=1 # KO trial: DUB spans in Korean (gen_menu_text.py)
export SYSOPT_DEFS="-DMOD_SYSOPT_JPPAD -DMOD_SYSOPT_KO $FV_DEFS" # ($FV_DEFS = -DMOD_FIELD_JP_VOICE when KO_FIELD_VOICE=1, game_mod.h) KO trial: Extra settings box uses the JP pad style (Circle = confirm, Cross = back), build_sysopt.sh
export MOD_KO_EQUIP=1 # KO trial: equipment descs in Korean (gen_ko_equip.py)
export MOD_KO=1 # KO trial: _mod_ko.h tables + check_stage_data ST0 KO allowlist

# Run a noisy build step with its output kept in build/us/mod_step.log: on a
# failure show its errors (else its tail) and stop; compile errors printed by
# a step that still succeeds are shown as a warning (before, >/dev/null hid
# them and a failed compile could look like "DRA code grew past its pad")
quiet() {
    local log=build/us/mod_step.log
    mkdir -p build/us
    if ! "$@" > "$log" 2>&1; then
        grep -iE "error|undefined reference" "$log" | head -40 >&2 ||
            tail -40 "$log" >&2
        echo "FAIL: $* (full output: $log)" >&2
        exit 1
    fi
    # cc1 reports as "file.c:123: message" (-w hides its warnings, so these
    # are errors; e.g. "`X' undeclared" dropped a statement from UpdateGame
    # and the build still passed, as the cc1 | as pipe exits with as)
    if grep -qiE "(parse|syntax) error|error:|^[^ :]+\.[ch]:[0-9]+: " "$log"; then
        echo "FAIL: $* printed errors (no image is made; 3491):" >&2
        grep -iE "(parse|syntax) error|error:|^[^ :]+\.[ch]:[0-9]+: " "$log" | head -10 >&2
        grep -iE "(parse|syntax) error|error:|^[^ :]+\.[ch]:[0-9]+: " "$log" \
            >> build/us/cc1_errors.log
        exit 1
    fi
}
rm -f build/us/cc1_errors.log

# P148f: relink bin/sotn-assets once up front. Every `go run` of the `build`
# subcommand self-copies its temp exe over bin/sotn-assets
# (tools/sotn-assets/deps/build_deps.go:108 ensureSotnAssets, via :44 <-
# build.go:21 <- main.go:53; trigger sotn.sh:2) and ninja implicit dep
# (tools/builds/gen.py:983) then re-extracts assets/done_us, clobbering
# xa_music_config.h with the retail table mid-build. Backdate bin mtime to
# done_us so ninja stays quiet (link deterministic: same go build twice ->
# same sha1 4bb3af58; Go sources unchanged since the earlier build, extract identical).
# P148m: trace dir via env (relink 로직 무수정, 경로만 환경값으로)
P148_TRACE_DIR=${P148_TRACE_DIR:-$PWD/build/p148_trace}
mkdir -p "$P148_TRACE_DIR"
date +"pre-relink %s.%N $(sha1sum bin/sotn-assets | cut -d' ' -f1) $(stat -c '%Y %i' bin/sotn-assets)" >> "$P148_TRACE_DIR/sha_trace.log"
go build -o bin/sotn-assets ./tools/sotn-assets
touch -r assets/done_us bin/sotn-assets
date +"post-relink %s.%N $(sha1sum bin/sotn-assets | cut -d' ' -f1) $(stat -c '%Y %i' bin/sotn-assets)" >> "$P148_TRACE_DIR/sha_trace.log"
: > "$P148_TRACE_DIR/relink.done"

# P148f 원인 확정 후 방법 변경: make disk(Makefile:212)가 내부에
# `SKIP_CHECK=1 ./sotn.sh build us`를 또 갖고 있어 go run 자가복사가
# 재발했다(호출 체인: build_ko_trial.sh:869 -> Makefile:212 -> sotn.sh:2
# -> build_deps.go:44/108 -> gen.py:983, 가드 ps 덤프로 확인).
# `go` 앞단에 심을 둬 `run *sotn-assets build`만 링크된 bin으로 직행시키고
# 나머지는 실제 go로 통과시킨다(리포지토리 파일 변경 없음, PATH만).
KO_GOSHIM=${MOD_WORK:-$PWD/build/mod-work}/ko_goshim
mkdir -p "$KO_GOSHIM"
# A rebuild (MOD_BUILD_RERUN exec) inherits PATH with ko_goshim first; take the real go from PATH without the shim,
# else the shim execs itself forever (build_assets 100% CPU spin)
REALGO=$(PATH="$(echo "$PATH" | tr ':' '\n' | grep -v ko_goshim | paste -sd: -)" command -v go)
KO_SOTNASSETS=$PWD/bin/sotn-assets
export KO_SOTNASSETS
cat > "$KO_GOSHIM/go" <<GOEOF
#!/bin/sh
if [ "\$1" = "run" ]; then
  case "\$2" in
    *sotn-assets) if [ "\$3" = "build" ]; then shift 2; exec "\$KO_SOTNASSETS" "\$@"; fi;;
  esac
fi
exec "$REALGO" "\$@"
GOEOF
chmod +x "$KO_GOSHIM/go"
export PATH="$KO_GOSHIM:$PATH"

# Pre-checks (2026-12-21: an overflow failed builds only after the whole
# game build). The resident's sizes against the last build's DRA (exit 3: an
# overflow, stop; anything else: it could not run, the real check later), then
# DRA alone (ninja's target) and its layout: a pad gone negative stops here.
# Both see the last build's generated headers: the real checks stay below
if [ -f build/us/dra.elf ]; then
    rc=0
    PRECHECK=1 bash mods/sotn-ultimate/tools/build_resident.sh > build/us/mod_precheck.log 2>&1 || rc=$?
    if [ "$rc" = 3 ]; then
        grep "FAIL resident" build/us/mod_precheck.log >&2
        echo "FAIL: resident pre-check (free space first; full output: build/us/mod_precheck.log)" >&2
        exit 1
    elif [ "$rc" = 0 ]; then
        grep "resident pre-check" build/us/mod_precheck.log
    else
        echo "WARN: resident pre-check could not run (build/us/mod_precheck.log)" >&2
    fi
    if ninja build/us/dra.elf > build/us/mod_precheck.log 2>&1; then
        neg=$(bash mods/sotn-ultimate/tools/check_dra_layout.sh 2>&1 |
            grep -E "MOD_(DATA|DRA)_PAD in [^ ]+ to -[0-9]+" || true)
        if [ -n "$neg" ]; then
            echo "$neg" >&2
            echo "FAIL: DRA pre-check: DRA grew past its pad (free space first)" >&2
            exit 1
        fi
        echo "DRA pre-check: OK"
    else
        grep -iE "error|undefined reference" build/us/mod_precheck.log | head -10 >&2 || true
        echo "WARN: DRA pre-check: DRA alone did not build (build/us/mod_precheck.log); the full build decides" >&2
    fi
fi

# DRA and SEL compile against include/lba_us.h (the disc's file sectors),
# which only make disk regenerates: when a disc file was added or resized,
# this build used stale sectors, so it starts again once (below make disk)
LBA_BEFORE=$(sha1sum include/lba_us.h 2>/dev/null || true)

python3 mods/sotn-ultimate/tools/gen_mod_layouts.py
# the inverted castle's area name banners (from the disc; shared banner font)
python3 mods/sotn-ultimate/tools/inv_names.py
# the Cursed Prison's doors in NO4 / NO0 (room table copies, doorway tiles)
# the generators below read the stages' generated headers (src/st/*/gen):
# in a clean tree, make them first (build_assets runs again further down)
[ -f src/st/no4/gen/layers.h ] || make build_assets >/dev/null
python3 mods/sotn-ultimate/tools/gen_prs_links.py
# the Castle Keep talks' scripts (the PSP's words, from the player's disc)
python3 mods/sotn-ultimate/tools/gen_keep_talk.py
# the Saturn's familiar card placements (NO2, ARE layouts, in place)
python3 mods/sotn-ultimate/tools/gen_card_layouts.py
.venv/bin/python mods/sotn-ultimate/tools/gen_mod_rooms.py
# the shaft's wall sconces (art, tables): src/st/np3/mod_sconce.h
.venv/bin/python mods/sotn-ultimate/tools/gen_np3_sconce.py
# Richter's / Maria's horse ride into the castle (art, tables):
# src/st/no3/mod_horse.h; its hoofbeats in NO3's bank: build/us/SD_ZKNO3;
# Richter's / Maria's NO3 bank with its neigh: build/us/NO3RIDE.BIN (its PSP
# dub part: gen_psp_sfx.py, below)
.venv/bin/python mods/sotn-ultimate/tools/gen_no3_horse.py
.venv/bin/python mods/sotn-ultimate/tools/gen_no3_sounds.py
# Saturn-only music: build/us/XA_STR1.unpacked (retail + new tracks),
# mod_xa_music.h; the loop caches' audio, build/us/mod_xa_cache_*.wav (the
# bank steps below take them: CEN's, the stages', the Entrance's)
.venv/bin/python mods/sotn-ultimate/tools/gen_saturn_music.py
# the Saturn's Maria boss fight in CEN (art, tables, scripts):
# mods/sotn-ultimate/src/characters/maria_saturn/mod_maria_boss_data.h; her sounds in CEN's bank:
# build/us/SD_ZKCEN.VH/.VB, src/st/cen/mod_cen_sfx.h (the builder's
# TypeScript, mods/sotn-ultimate/tools/builder/src/cen_sounds.ts, as gen_cen_sounds.py),
# with her fight music's loop cache (docs/sound_banks.md)
# (gen_cen_maria.py runs after build_assets below: it reads the CEN gen header)
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/cen_sounds.ts cen
.venv/bin/python mods/sotn-ultimate/tools/port_saturn_icons.py
python3 mods/sotn-ultimate/tools/gen_saturn_items.py
python3 mods/sotn-ultimate/tools/gen_saturn_enemies.py
# KO enemy names (g_EnemyDefs, Faerie Scroll popup + Library list) and relic names/descs from the
# translation table -> src/dra/gen/us/enemydefs_ko.h, enemydefs_mod_ko.h, ko_relic_str.h, ko_names_pad.h;
# review lists build/us/ko_enemy_names.tsv / ko_enemy_missing.tsv. Before gen_menu_text.py (MOD_KO_DUB
# leaves the KO enemy/relic strings alone).
python3 mods/sotn-ultimate/tools/gen_ko_names.py
# the PSP port's menu text picks: fixes in DRA's tables, and the strings that
# follow the Dub row (SEL's src/st/sel/mod_dub_text.h; checked below)
python3 mods/sotn-ultimate/tools/gen_menu_text.py
python3 mods/sotn-ultimate/tools/gen_ko_equip.py
python3 mods/sotn-ultimate/tools/gen_ko_cfg.py # System (config) screen strings -> src/dra/gen/us/ko_cfg_str.h
python3 mods/sotn-ultimate/tools/gen_ko_sub.py # familiar voice subtitles -> src/servant/ko_sub_str.h (094_15)
python3 mods/sotn-ultimate/tools/gen_ko_sub8.py # 100: the same lines as 8px rows + aux cells -> mods/sotn-ultimate/src/easy/sub_str.h (the new resident area)
python3 mods/sotn-ultimate/tools/gen_ring_art.py # 100: the transformation ring's release icon -> mods/sotn-ultimate/src/easy/ring_art.h
python3 mods/sotn-ultimate/tools/gen_ko_sound.py # Sound Mode strings -> mods/sotn-ultimate/src/main_menu/mod_sound_ko_str.h (094_12)
python3 mods/sotn-ultimate/tools/gen_ko_save.py # save-room texts -> src/dra/gen/us/ko_save_str.h
python3 mods/sotn-ultimate/tools/gen_ko_shop.py # Librarian shop label words / document names / descriptions -> src/st/lib/gen/ko_shop_str.h (0.9.4)
python3 mods/sotn-ultimate/tools/gen_ko_fieldmsg.py # stage message boxes (mist / sealed door / NO4 bridge) -> src/st/ko_field_msg.h
# the Saturn Librarian enemy list: src/st/lib/mod_bestiary.h
python3 mods/sotn-ultimate/tools/gen_saturn_bestiary.py
# the Saturn-only stages' sound banks: the Garden's build/us/SD_ZKTE1.VH/.VB
# (mod_gdn_sfx.h), the Prison's SD_ZKTE2 (mod_prs_sfx.h), the Hell Garden's /
# the Soul Prison's SD_ZKTE3 / SD_ZKTE4 (mod_rgdn_sfx.h / mod_rprs_sfx.h).
# The builder's TypeScript (mods/sotn-ultimate/tools/builder/src/stage_sounds.ts, as
# gen_gdn / gen_prs / gen_rgdn / gen_rprs_sounds.py)
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/stage_sounds.ts
# Saturn Maria's Entrance music (the Soul Prison's) loop cache in NO3's /
# NP3's banks: build/us/SD_ZKNO3, NO3RIDE.BIN's first part (in place),
# build/us/SD_ZKNP3 (gen_psp_sfx.py's dub banks are made from them)
# KO: the Japanese PS1's voices go into NO3's / the ride's / NP3's banks before the caches (the character banks are copies)
export KO_FIELD_VOICE=${KO_FIELD_VOICE:-0}
if [ "$KO_FIELD_VOICE" = 1 ]; then .venv/bin/python mods/sotn-ultimate/tools/gen_ps1jp_banks.py --entrance; fi
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/entrance_cache.ts
# the castle map blueprint with the Saturn's Garden cells: build/us/F_MAP.BIN
.venv/bin/python mods/sotn-ultimate/tools/paint_fmap.py disks/us/F_MAP.BIN disks/saturn/SUB_DISP.MAP build/us/F_MAP.BIN >/dev/null
.venv/bin/python mods/sotn-ultimate/tools/port_saturn_food.py
# the Saturn Muramasa's wave (weapon 56, Saturn balance: src/weapon/w_056.c)
.venv/bin/python mods/sotn-ultimate/tools/port_saturn_muramasa.py
# the New Game character select's portraits: src/st/sel/mod_charsel_gfx.h
.venv/bin/python mods/sotn-ultimate/tools/gen_title_portraits.py
# the main menu's Sound mode button: src/st/sel/mod_sel_soundmode_gfx.h
MOD_PTBR=0 .venv/bin/python mods/sotn-ultimate/tools/gen_sel_soundmode.py >/dev/null
python3 mods/sotn-ultimate/tools/patch_status_asm.py
python3 mods/sotn-ultimate/tools/stale_asm_guard.py # ninja cannot see INCLUDE_ASM .s files: drop objects older than their .s
# the Song Lyrics Card: the Saturn Yousei's singing rule in TT_005
# KO build: everything below (including build_assets' header rebuild and
# gen_cen_maria.py, which derives from the CEN gen header) must see retail
# yamls: an earlier build may have left KO-spliced yamls behind
# (incremental rebuilds do not re-extract). Restore first.
python3 mods/sotn-ultimate/tools/gen_ko_splice.py --restore-only
[ -f assets/boss/mar/cutscene_data.yaml.ko_retail ] && cp -f assets/boss/mar/cutscene_data.yaml.ko_retail assets/boss/mar/cutscene_data.yaml  # timing edits this unspliced yaml in place; psp_script reads it as retail
make build_assets >/dev/null
# v1.5 port: Richter's Ultimate stairs stances: src/ric/gen/mod_ric_stairs.h, from his own frames in assets/ric
.venv/bin/python mods/sotn-ultimate/tools/gen_ric_stairs.py
# KO build: gen_cen_maria.py derives the Saturn Maria scripts from the CEN
# cutscene gen header, so it runs here (retail-fresh after build_assets), not
# with the other gen tools above (a previous build may have left a
# KO-spliced header behind; see gen_ko_splice --restore-only).
.venv/bin/python mods/sotn-ultimate/tools/gen_cen_maria.py
# The PSP (Dracula X Chronicles) English dub and script next to the PS1 ones,
# toggled in game (Player Select "Dub" row, include/game.h MOD_PSP_DUB_ON);
# MOD_PSP_DUB=0 builds the PS1 dub and script only. Voices:
# build/us/psp_dub/dub.json (encoded from disks/psp/snd_e/XA), taken by
# repack_xa.py --dub (second streams, src/dra/mod_psp_xa.h). Script:
# psp_script.py plans the PSP copies (and the voice ids with no PSP version,
# which the dub leaves alone: hence dub, script, dub) and writes the
# overlays' mod_psp_script.h; --apply fills the copies further down
# 127: the KO prologue scroll blob (src/st/st0/prologue_scroll_ko.h) is generated from
# ko_data/번역/프롤로그스크롤_JP계열.tsv; run it every build (trial 124 fixed the table but the
# committed header kept the old name on screen)
python3 mods/sotn-ultimate/tools/gen_ko_scroll.py || { echo "ABORT: gen_ko_scroll failed"; exit 3; }
MOD_PSP_DUB=${MOD_PSP_DUB:-1}
DUB_FLAGS=""
if [ "$MOD_PSP_DUB" = 1 ]; then
    PSP_DUB_JP=${PSP_DUB_JP:-0} .venv/bin/python mods/sotn-ultimate/tools/psp_dub.py >/dev/null
    python3 mods/sotn-ultimate/tools/psp_script.py
    PSP_DUB_JP=${PSP_DUB_JP:-0} .venv/bin/python mods/sotn-ultimate/tools/psp_dub.py | grep -v "^  skipped"
    DUB_FLAGS="--dub build/us/psp_dub/dub.json"
    # v1.5 port: the prologue scroll per dub (ST0 mod_prologue_scroll.h)
    python3 mods/sotn-ultimate/tools/prologue_scroll.py
else
    python3 mods/sotn-ultimate/tools/psp_script.py --off
    python3 mods/sotn-ultimate/tools/prologue_scroll.py --off
fi
# the PSP dub's player grunts: build/us/ALK_PSP.BIN, RIH_PSP.BIN (Alucard's /
# Richter's vab 1 with the PSP clips, from disks/psp sd_alk/sd_rih.spk;
# src/dra/cd.c loads them instead of VAB/SD_ALK / SD_RIH+SD_MAR when
# MOD_PSP_DUB_ON()); MOD_PSP_DUB=0: the retail banks
if [ "$MOD_PSP_DUB" = 1 ]; then
    .venv/bin/python mods/sotn-ultimate/tools/gen_psp_grunts.py | grep -v "^  "
else
    .venv/bin/python mods/sotn-ultimate/tools/gen_psp_grunts.py --off
fi
# the PSP dub's stage / familiar banks: build/us/SFX_PSP.BIN (boss, enemy and
# familiar voices as the PSP plays them, from disks/psp snd_e/SE + PS.ELF's
# tone lists; cd.c loads them when MOD_PSP_DUB_ON()) + src/dra/mod_psp_sfx.h
if [ "$MOD_PSP_DUB" = 1 ]; then
    .venv/bin/python mods/sotn-ultimate/tools/gen_psp_sfx.py
else
    .venv/bin/python mods/sotn-ultimate/tools/gen_psp_sfx.py --off
fi
# the character sound banks (mods/sotn-ultimate/docs/sound_banks.md): their
# variants after BIN/NO3RIDE.BIN's ride parts, the table SEL and the pause menu
# apply (src/st/sel/mod_char_banks.h)
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/char_banks.ts
# The third dub, "JP" (Player Select Dub row; include/game.h MOD_JP_DUB_ON):
# Japanese voices with the PSP English script. Voices: build/us/jp_dub/dub.json
# (the PSP's Japanese files, disks/psp sound/XA; Maria's CEN scene: the
# Saturn's takes), repack_xa.py --dub-jp (third streams, table in SEL:
# src/st/sel/mod_jp_xa.h); banks: build/us/JP_SD.BIN (its grunts, the PSP
# Maria's voice, the PSP boss Maria's CEN bank, the stage / familiar banks
# whose Japanese clips differ: src/st/sel/mod_jp_sfx.h). MOD_PSP_DUB=0: no
# JP versions (the banks are still built: the file is on the disc)
if [ "$MOD_PSP_DUB" = 1 ]; then
    .venv/bin/python mods/sotn-ultimate/tools/psp_dub.py --set jp
    # again, now with the Japanese lines' lengths: the JP script copies (boxes
    # held for the Japanese voices, slower typing; psp_script.py jp_adjust)
    python3 mods/sotn-ultimate/tools/psp_script.py >/dev/null
    DUB_FLAGS="$DUB_FLAGS --dub-jp build/us/jp_dub/dub.json"
    .venv/bin/python mods/sotn-ultimate/tools/gen_psp_sfx.py --set jp | grep "^jp sfx:"
else
    .venv/bin/python mods/sotn-ultimate/tools/gen_psp_sfx.py --set jp --off
fi
.venv/bin/python mods/sotn-ultimate/tools/gen_psp_grunts.py --set jp | grep -v "^  "
# v1.5 port: the translation build machinery (PT-BR), off in the KO build
if [ "${MOD_PTBR:-0}" = 1 ]; then
    python3 mods/sotn-ultimate/tools/ptbr_script.py
else
    python3 mods/sotn-ultimate/tools/ptbr_script.py --off
fi
JP_MAR2=build/us/mod/mar2/sfx_jp
if [ ! -f "$JP_MAR2/SD_RIH.VB" ]; then
    cargo run --quiet --release --manifest-path tools/maria-sfx/Cargo.toml -- build \
        disks/psp/sound/SE/sd_mar2.spk "$JP_MAR2"
fi
python3 mods/sotn-ultimate/tools/gen_mar2_sounds.py "$JP_MAR2" build/us/MARIA2_SD_JP.BIN
.venv/bin/python mods/sotn-ultimate/tools/gen_cenp_sounds.py --set jp
# padded to CEN's bank size, as its PSP dub bank (build_cenp.sh)
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/cen_sounds.ts cenp-pad jp
python3 mods/sotn-ultimate/tools/gen_jp_sd.py
# The field voices (sound banks): the Japanese PS1's grafted into the US ones, for every Dub
# choice (build/us/SD_*.VH/.VB, which make disk takes over the retail files; needs JP_T1)
if [ "${KO_FIELD_VOICE:-0}" = 1 ]; then
    .venv/bin/python mods/sotn-ultimate/tools/gen_ps1jp_banks.py --check
else
    # (off: no field-voice files; a leftover of an earlier run would be taken over by make disk)
    .venv/bin/python mods/sotn-ultimate/tools/gen_ps1jp_banks.py --clean
fi
# Pack XA_STR1 (needs the fresh xa_music_config.h): build/us/XA_STR1.unpacked
# -> build/us/XA_STR1., rewrites the retail and mod XA configs; verifies
# itself (fails the build on any mismatch). --keep-all keeps the JP-only
# lines, --no-mono keeps dual-mono voices stereo
# The 15 PSP-Japanese voice slots take their sectors from the official Ultimate v1.4 image
# (fixed table ko_assets/voice_v14/table.tsv, sha-pinned) — a build step that runs AFTER psp_dub.py's
# cache every time, so a cache rebuild can never bring the old voice back.  VOICE_V14=0 skips.
if [ "$MOD_PSP_DUB" = 1 ] && [ "${PSP_DUB_JP:-0}" = 1 ] && [ "${VOICE_V14:-1}" != 0 ]; then
    V14_BIN="${V14_BIN:-build/v14/v14.bin}"
    [ -f "$V14_BIN" ] || { echo "ABORT: voice step needs V14_BIN ($V14_BIN missing); VOICE_V14=0 skips" >&2; exit 3; }
    python3 mods/sotn-ultimate/tools/voice_v14.py build/us/psp_dub/dub.json "$V14_BIN" mods/sotn-ultimate/ko_assets/voice_v14/table.tsv || { echo "ABORT: voice v14 step failed" >&2; exit 3; }
fi
# 0.9.2: the prologue Moonlight Nocturne takes the JP run 0x33D (the narration is mixed into that run);
# BGM_JP_RUN=0 keeps the US music-only run.  Needs the JP PS1 XA span (ko_data/recipe/p110_jp_xa_span.bin).
BGM_FLAGS=""
if [ "${BGM_JP_RUN:-1}" != 0 ]; then
    [ -f ko_data/recipe/p110_jp_xa_span.bin ] || { echo "ABORT: --swap-bgm needs ko_data/recipe/p110_jp_xa_span.bin (BGM_JP_RUN=0 skips)" >&2; exit 3; }
    BGM_FLAGS="--swap-bgm --swap-span ko_data/recipe/p110_jp_xa_span.bin"
fi
PSP_DUB_JP=${PSP_DUB_JP:-0} .venv/bin/python mods/sotn-ultimate/tools/repack_xa.py $DUB_FLAGS $BGM_FLAGS ${REPACK_XA_FLAGS:-}
# Guard vs stale GEN_H: snapshot repack's xa_music_config.h right after
# its self-verify. The ninja assets-build rewrites this file from retail yaml;
# the freshness assert before check_psp_dub catches a late clobber.
GENH_SHA=$(sha1sum src/dra/gen/us/xa_music_config.h | cut -d' ' -f1)
cp src/dra/gen/us/xa_music_config.h build/us/xa_music_config.h.repack # BGM fix: repack's song table, put back before DRA is compiled
# Saturn balance (equipment + enemy fields) as a runtime patch list for
# ModApplyBalance (src/dra/game_handlers.c, the Player Select Balance row)
python3 mods/sotn-ultimate/tools/gen_saturn_balance.py
# v1.5 port: the PT-BR build header (stub when PT-BR is off)
.venv/bin/python mods/sotn-ultimate/tools/build_ptbr.py --header
# KO build: cutscene KO splice. psp_script.py planning above reads the
# retail cutscene yamls, so this runs after all yaml readers: gen_ko_dlg.py
# bakes/verifies the 145 lines, gen_ko_splice.py rewrites the 11 stage
# cutscene yamls from v13 (0B pad + mod_data_edits.json), gen_ko_mar.py the
# Saturn Maria fight scripts, then gen headers are rebuilt from spliced yamls.
# The rebuild touches .assets_build_done_us after repack_xa, which would trip
# the restart guard below as a false positive (no Go tool changed, no
# re-extract, XA configs untouched -- verified by content-sha at line ~731);
# touch the XA outputs newer so only a genuine clobber restarts.
python3 mods/sotn-ultimate/tools/gen_ko_dlg.py > build/us/ko_dlg_bake.log
python3 mods/sotn-ultimate/tools/gen_ko_wrap.py
python3 mods/sotn-ultimate/tools/gen_ko_sheet2.py
# every KO string header + sheet-2 upload lists: glyph codes must be cells of the current glyph table
python3 mods/sotn-ultimate/tools/check_ko_text_codes.py || { echo "check_ko_text_codes FAILED" >&2; exit 1; }
python3 mods/sotn-ultimate/tools/gen_ko_promo.py
python3 mods/sotn-ultimate/tools/gen_ko_splice.py
# Voice-linked windows >= longest Dub lane (psp_dub + jp_dub) + margin; before the ST0 header snapshot
python3 mods/sotn-ultimate/tools/gen_ko_timing.py
# Every C-side entry offset (RCEN +0x129 pre-fight Shaft, DRE +0x49D, ...) still on its retail command after splice + timing (fail closed)
python3 mods/sotn-ultimate/tools/ko_entry_offsets.py || { echo "ko_entry_offsets FAILED (a KO tool moved a C entry offset: the scene would freeze)" >&2; exit 1; }
python3 mods/sotn-ultimate/tools/gen_ko_st0_snapshot.py
# KO cutscene windows keep the retail window count / speaker order / voice per window, <= window_lines lines (fail closed)
python3 mods/sotn-ultimate/tools/check_ko_cutscene_struct.py || { echo "check_ko_cutscene_struct FAILED" >&2; exit 1; }
python3 mods/sotn-ultimate/tools/gen_ko_mar.py
# Saturn Maria fight scripts get the same window rule (longest voice + margin): the copy gen_ko_mar.py patched, then this tree's copy (skipped when it has no MOD_KO branch)
python3 mods/sotn-ultimate/tools/gen_ko_timing.py --mar --hdr ${SOTN_KR}/mods/sotn-ultimate/src/characters/maria_saturn/mod_maria_boss_data.h
python3 mods/sotn-ultimate/tools/gen_ko_timing.py --mar
make build_assets >/dev/null
# Richter's stairs stance again: the header rebuild above wrote the retail sprite 195 (no arm) back into src/ric/gen/richter.h
.venv/bin/python mods/sotn-ultimate/tools/gen_ric_stairs.py
touch build/us/XA_STR1. build/us/XA_STR1.unpacked
# BGM fix (silent BGM): "make build_assets" above rewrote xa_music_config.h from the RETAIL
# yaml, so DRA was compiled with the retail song table (file/channel/LBA of the retail disc) while the
# disc's XA_STR1 is the repacked one -> CdlSetfilter file mismatch -> every XA song silent since an earlier build.
# Put repack's table back BEFORE DRA is compiled and fail if it is not what repack wrote.
cp build/us/xa_music_config.h.repack src/dra/gen/us/xa_music_config.h
if [ "$(sha1sum src/dra/gen/us/xa_music_config.h | cut -d' ' -f1)" != "$GENH_SHA" ]; then
    echo "FAIL xa_music_config.h restore (sha != repack's)" >&2
    exit 1
fi

# Build, then rebalance DRA's two pads: MOD_DATA_PAD keeps sound_data (and
# g_SfxScripts) at its retail address, MOD_DRA_PAD keeps the BSS there.
# The data pad goes first because it also moves everything after it.
SKIP_CHECK=1 quiet bin/sotn-assets build us
# v1.5 port: v1.5 changed the asset tool (tools/sotn-assets), so this build extracts the generated headers again and
# replaces repack_xa.py's XA configs. That case already has its restart below ("start again once, the tool is current
# then"), but the sha check right after this line failed first. Restart here, before the check.
if [ src/.assets_build_done_us -nt build/us/XA_STR1. ]; then
    echo "the asset build replaced the XA configs: building again"
    exec bash mods/sotn-ultimate/tools/build_ko_trial.sh "$@"
fi
# the compile must have used repack's table, not a regenerated retail one
if [ "$(sha1sum src/dra/gen/us/xa_music_config.h | cut -d' ' -f1)" != "$GENH_SHA" ]; then
    echo "FAIL xa_music_config.h changed during the DRA build (sha != repack's)" >&2
    exit 1
fi
python3 mods/sotn-ultimate/tools/check_xa_table.py dra || { echo "FAIL check_xa_table dra" >&2; exit 1; }
# A rebuilt asset tool (its Go source changed) makes that build extract the
# generated headers again, xa_music_config.h too, over repack_xa.py's
# configs: start again once (the tool is current then)
if [ src/.assets_build_done_us -nt build/us/XA_STR1. ]; then
    echo "the asset build replaced the XA configs: building again"
    exec bash mods/sotn-ultimate/tools/build_ko_trial.sh "$@"
fi
# Never balance pads blind: stop if the checker itself can't run
if ! { bash mods/sotn-ultimate/tools/check_dra_layout.sh 2>&1 || true; } | grep -q "dra_BSS_START"; then
    echo "check_dra_layout.sh did not run; refusing to continue" >&2
    exit 1
fi
dpad=$(bash mods/sotn-ultimate/tools/check_dra_layout.sh | grep -oE "MOD_DATA_PAD in [^ ]+ to -?[0-9]+" | grep -oE "\-?[0-9]+$" || true)
if [ -n "$dpad" ]; then
    if [ "$dpad" -lt 0 ]; then
        echo "DRA data grew past its pad: free more data first" >&2
        exit 1
    fi
    # KO trial: report-only (do NOT sed the tracked MOD_DATA_PAD define).
    bash mods/sotn-ultimate/tools/check_dra_layout.sh || true
    echo "KO trial: DRA data changed size (check wants MOD_DATA_PAD -> $dpad): the sound tables would move, stop here" >&2
    exit 1
fi
if bash mods/sotn-ultimate/tools/check_dra_layout.sh | grep -q "FAIL dra_DATA_END"; then
    bash mods/sotn-ultimate/tools/check_dra_layout.sh || true
    echo "KO trial: dra_DATA_END moved (ko_glyphs 2730B in DRA rodata); stop here for measurement" >&2
    exit 1
fi
pad=$(bash mods/sotn-ultimate/tools/check_dra_layout.sh | grep -oE "MOD_DRA_PAD in [^ ]+ to -?[0-9]+" | grep -oE "\-?[0-9]+$" || true)
if [ -n "$pad" ]; then
    if [ "$pad" -lt 0 ]; then
        echo "DRA code grew past its pad: free more dead code first" >&2
        exit 1
    fi
    # KO trial: report-only (do NOT sed the tracked MOD_DRA_PAD define).
    bash mods/sotn-ultimate/tools/check_dra_layout.sh || true
    echo "KO trial: check wants MOD_DRA_PAD -> $pad: stop here (build_autopad.sh sets it), the last check would refuse the disc" >&2
    exit 1
fi
# The KO renderer only exists with -DMOD_KO in every DRA TU.
# A silent no-MOD_KO link hangs the menu: abort here, not at the emulator.
# NOTE: never 'objdump | grep -q' here: script runs under 'set -o pipefail',
# so grep -q quitting early SIGPIPEs objdump and the check false-aborts.
# Dump to a file first, then grep the file.
KO_CHK_TMP=$(mktemp)
mipsel-linux-gnu-objdump -d build/us/src/dra/66590.c.o 2>/dev/null >"$KO_CHK_TMP" || { echo "ABORT: objdump 66590 failed" >&2; exit 2; }
if ! grep -q "v0,a0,4096" "$KO_CHK_TMP"; then
    echo "ABORT: 66590.c.o lacks the KO branch (stale or no-MOD_KO objects)" >&2
    ls -la build/us/src/dra/66590.c.o build/us/src/dra/menu.c.o >&2
    sha1sum build/us/src/dra/66590.c.o >&2
    head -20 "$KO_CHK_TMP" >&2
    rm -f "$KO_CHK_TMP"
    exit 2
fi
mipsel-linux-gnu-objdump -d build/us/src/dra/menu.c.o 2>/dev/null >"$KO_CHK_TMP" || { echo "ABORT: objdump menu failed" >&2; exit 2; }
if ! grep -q "0x801f" "$KO_CHK_TMP"; then
    echo "ABORT: menu.c.o lacks the KO hook call (stale or no-MOD_KO objects)" >&2
    rm -f "$KO_CHK_TMP"
    exit 2
fi
rm -f "$KO_CHK_TMP"
echo "OK   KO code in DRA objects (66590 wrapper + menu hook)"
# KO bytes of the asm boss scripts (bo2/bo5/bo6/rbo2/rbo6) into the
# linked BINs (plan from gen_ko_splice.py; empty while their rows are
# placeholders), before psp_script checks them and BO6RIC2 copies BO6
python3 mods/sotn-ultimate/tools/gen_ko_splice.py --apply-boss
# the PSP English script into the built overlays (before BO6RIC2 copies BO6)
if [ "$MOD_PSP_DUB" = 1 ]; then
    python3 mods/sotn-ultimate/tools/psp_script.py --apply
    python3 mods/sotn-ultimate/tools/prologue_scroll.py --apply
fi

# The Saturn's new stages (TE1.BIN / F_TE1.BIN slots); needs the WRP build
bash mods/sotn-ultimate/tools/build_gdn.sh
# the Cursed Prison (TE2.BIN / F_TE2.BIN slots)
bash mods/sotn-ultimate/tools/build_prs.sh
# the Soul Prison, the inverted castle's (TE4.BIN / F_TE4.BIN slots)
bash mods/sotn-ultimate/tools/build_rprs.sh
# the Hell Garden, the inverted castle's Garden (TE3.BIN / F_TE3.BIN slots)
bash mods/sotn-ultimate/tools/build_rgdn.sh
# KO area name cards (ko_data/cards/*.png): Korean cmpgfx bytes over the English slot of the linked stage BINs,
# zero padded to the same length; registered in mod_data_edits.json for check_stage_data (idempotent)
python3 mods/sotn-ultimate/tools/gen_ko_cards.py
# the Skeleton Leader's boss stage, the Garden's room 2 (TE5.BIN / F_TE5.BIN
# slots)
bash mods/sotn-ultimate/tools/build_slb.sh
# the release builder's copies of the stages' narrowing tables and the
# Prisons' sprite columns (tools/builder/src/column_tables.ts, numbers only)
.venv/bin/python mods/sotn-ultimate/tools/builder/gen_column_tables.py
# Left-hand copies of the weapons the mod changes (WEAPON1.BIN; the decomp
# links most of WEAPON1 from the retail asm). Weapon 21 throws food; weapon 17 (Pentagram /
# Bat Pentagram) follows the Balance row. 37 (Jewel / Stone sword: gold),
# 44 (Heart Refresh: hearts) and 52 (Alucard Shield: its Shield Rod spell
# spends MP) touch g_Status fields the mod moved by 0x14 (HAND_ITEMS_CAP):
# the retail left-hand copies would read the old offsets
# 000 (swords): the Saturn's Terminus Est / Mourneblade subtypes. 056
# (Muramasa): the Saturn's wave. 030 (Sword of Dawn), 040-042 (Monster Vials):
# their summons' hit groups and the vials' creature id (src/weapon/shared.h)
bash mods/sotn-ultimate/tools/build_weapon1.sh 021 017 037 044 052 001 004 005 014 031 033 000 056 007 030 040 041 042
python3 mods/sotn-ultimate/tools/check_weapon_hands.py
# the Saturn's new weapons 60-63: build/us/WEAPON2.BIN
python3 mods/sotn-ultimate/tools/build_saturn_weapons.py
# the Saturn's bestiary pictures: build/us/MONSTER2.BIN (its 18 new enemies) and
# build/us/MONSTER.BIN (retail, same size, 3 Saturn touch-ups). The builder's
# TypeScript (mods/sotn-ultimate/tools/builder, also run by the player's builder page); the
# internal Ghost Skull build still needs the Python (its extra record)
if grep -q "^#define MOD_OUTER_WALL_GHOST *$" include/game.h mods/sotn-ultimate/include/game_mod.h; then
    python3 mods/sotn-ultimate/tools/build_monster2.py
else
    $NODE mods/sotn-ultimate/tools/builder/node/monster2.ts
fi
# Richter's Saturn alternate costume: build/us/RIC2.BIN (RIC.BIN + new sheet)
.venv/bin/python mods/sotn-ultimate/tools/build_ric2.py
# KO: his cut moves after both files (the resident has no room to spare for them)
bash mods/sotn-ultimate/tools/build_ric_tail.sh || exit 1
# (Alucard's Genya-costume sprites, build/us/ARC_F3.BIN: below, once ARC_F2.BIN is whole)
# boss Richter in that coat: build/us/BO6RIC2.BIN (BO6.BIN + the RIC2 sheet)
.venv/bin/python mods/sotn-ultimate/tools/build_bo6ric2.py
# ... and the kneeling Richter after Shaft's orb (TOP): g_ModTopRic2
rm -f build/us/TOP.BIN && quiet ninja build/us/TOP.BIN # (the second pass after a disc geometry change would fill the already filled g_ModTopRic2 again)
(cd mods/sotn-ultimate/tools && python3 build_topric2.py)
# the TOP.BIN above is relinked from the English sources: put the Korean Castle Keep card back (gen_ko_cards.py, idempotent; the other cards are untouched)
python3 mods/sotn-ultimate/tools/gen_ko_cards.py
# the Saturn's playable Maria: build/us/MARIA.BIN (src/ric + -DMOD_MARIA_SAT);
# her packed graphics only when the generator or Saturn data changed (slow)
if [ ! -f build/us/mod/mar/mar_sprites.h ] ||
    [ mods/sotn-ultimate/tools/gen_mar_assets.py -nt build/us/mod/mar/mar_sprites.h ]; then
    .venv/bin/python mods/sotn-ultimate/tools/gen_mar_assets.py
fi
# her Saturn voice and sounds: build/us/MARIA_SD.BIN (her vab 1 and vab 2,
# loaded by src/dra/cd.c) and build/us/mod/mar/mar_sfx.h. The builder's
# TypeScript (mods/sotn-ultimate/tools/builder/src/mar_sounds.ts, also run by the player's
# builder page; ~1 s), ported from gen_mar_sounds.py
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/mar_sounds.ts build/us/MARIA_SD.BIN \
    build/us/mod/mar/mar_sfx.h | tail -1
# the same banks with the PSP dub's English lines: build/us/MARIA_SD_PSP.BIN
$NODE --no-warnings mods/sotn-ultimate/tools/builder/node/mar_sounds.ts --psp build/us/MARIA_SD_PSP.BIN | tail -1
# her PS1-dub bank: a copy of the PSP one (her select panel offers no PS1 dub)
cp build/us/MARIA_SD_PSP.BIN build/us/MARIA_SD_PS1.BIN
bash mods/sotn-ultimate/tools/build_mar.sh
# the PSP Maria (Maria "PSP" on the select screen): build/us/MARIA2.BIN
# (src/maria + mods/sotn-ultimate/src/characters/maria_psp glue) and her PSP voice build/us/MARIA2_SD.BIN
bash mods/sotn-ultimate/tools/build_mar2.sh
bash mods/sotn-ultimate/tools/build_ric_tail.sh || exit 1 # (hers)
# MARIA_SD_PS1 + the PSP Maria's PS1-dub bank after it, once build_mar2.sh
# has made MARIA2_SD.BIN (same layout, 0x42 sectors each;
# src/dra/cd.c MOD_MAR_SD_SECTORS): a copy of her PSP bank.
# The file is cut back to one bank first
cp build/us/MARIA2_SD.BIN build/us/MARIA2_SD_PS1.BIN
for f in MARIA_SD_PSP MARIA2_SD_PS1; do
    if [ "$(stat -c %s build/us/$f.BIN)" -ne $((0x42 * 0x800)) ]; then
        echo "FAIL build/us/$f.BIN is not 0x42 sectors"; exit 1
    fi
done
truncate -s $((0x42 * 0x800)) build/us/MARIA_SD_PS1.BIN
cat build/us/MARIA2_SD_PS1.BIN >> build/us/MARIA_SD_PS1.BIN
# the PSP Maria boss fight (Alucard's "Boss Maria: PSP" on the select
# screen): build/us/CENP.BIN, CEN with it in the Saturn fight's place
bash mods/sotn-ultimate/tools/build_cenp.sh
# her Saturn HUD art in F_GAME2's empty VRAM: build/us/F_GAME2.BIN
.venv/bin/python mods/sotn-ultimate/tools/gen_mar_hud.py
# the minimap's character frames: build/us/F_GAME.BIN, and into F_GAME2.BIN
.venv/bin/python mods/sotn-ultimate/tools/gen_minimap_frames.py
.venv/bin/python mods/sotn-ultimate/tools/build_ptbr.py --apply
# Original 8x8 English menu sheet re-baked with the small Hangul font (F_GAME/F_GAME2 +0x30000)
python3 mods/sotn-ultimate/tools/gen_ko_font8.py --patch
# the pause menu System screen's "Ultimate settings" (Alucard games): code
# after Alucard's sprites in build/us/ARC_F2.BIN (mods/sotn-ultimate/src/pause_menu/sysopt.c),
# against DRA's addresses (checked again after make disk below)
bash mods/sotn-ultimate/tools/build_sysopt.sh
python3 mods/sotn-ultimate/tools/check_ko_infobar.py || exit 1
python3 mods/sotn-ultimate/tools/gen_ko_voice.py || exit 1 # (after gen_ko_sub8.py: sub_str.h)
# the resident pack's code -> build/us/mod/newarea/code.bin (build_ko_area.py, below, puts it in place)
bash mods/sotn-ultimate/tools/build_newarea.sh
# the rumble patterns from this disc's sounds (every bank is final here):
# build/us/mod/resident/rumble_sfx.h, compiled into the resident module
.venv/bin/python mods/sotn-ultimate/tools/gen_sfx_rumble.py
# the "Heart maxed" caption from this disc's caption sheet (vessel.c):
# build/us/mod/resident/heart_maxed.h
.venv/bin/python mods/sotn-ultimate/tools/gen_heart_maxed.py
# the resident module (balance tables, Alucard's Ultimate features):
# build/us/ULTIMATE.BIN, against DRA's addresses (checked again below)
# the staff roll's additions: build/us/mod/credits/credits.bin and
# mods/sotn-ultimate/include/mod_credits.h (the resident module reads it)
python3 mods/sotn-ultimate/tools/gen_credits.py
# TOP was relinked above, after the first --apply: its PSP copies again
[ "$MOD_PSP_DUB" != 1 ] || python3 mods/sotn-ultimate/tools/psp_script.py --apply
# KO: the stages' glyph banks (and the songs) first: the "Full" copies below are made from the finished area files
python3 mods/sotn-ultimate/tools/ko_glyph_banks.py
bash mods/sotn-ultimate/tools/build_komenu.sh --alu
bash mods/sotn-ultimate/tools/build_ko_song.sh
python3 mods/sotn-ultimate/tools/ko_glyph_banks.py --apply
# the Screen "Full" code values (paul_met's Quality Hack) resolved against
# this build's overlays: build/us/mod/resident/fullscreen_patches.h
python3 mods/sotn-ultimate/tools/gen_fullscreen_patches.py
# ... and his area tiles in copies of the area files: build/us/FS.BIN
# (BIN/FS.BIN) and the resident's tables for it (made again below from the
# final area files)
python3 mods/sotn-ultimate/tools/gen_fullscreen_stages.py
# the Japanese dub's area banners (src/banners/): their files from the
# player's US and Saturn discs, and the resident's table for them
bash mods/sotn-ultimate/tools/build_jp_banners.sh
bash mods/sotn-ultimate/tools/build_resident.sh
# Richter's / the Marias' pause menu drawing (Ultimate balance), read into
# g_Pix[1] when it opens: after ARC_F2.BIN loaded part (src/pause_menu/charmenu.c)
.venv/bin/python mods/sotn-ultimate/tools/gen_ko_cm.py
# KO: one file per character (Korean text and both portraits do not fit the 24 KB): put together by build_komenu.sh (below)
CHARMENU_DEFS="-DMOD_CHARMENU_KO -DCM_MARIA" bash mods/sotn-ultimate/tools/build_charmenu.sh --only
CHARMENU_DEFS="-DMOD_CHARMENU_KO -DCM_RICHTER" bash mods/sotn-ultimate/tools/build_charmenu.sh
# ... and the staff roll's additions after it, code and text (src/credits/
# credits_roll.c; the resident's credits.c reads it before the ending)
bash mods/sotn-ultimate/tools/build_credits.sh
cat build/us/mod/credits/credits.bin >> build/us/ARC_F2.BIN
# ... and the pause menu Bestiary's screen after that (Gerardo's, ported:
# src/bestiary/bestiary.c; the resident reads it when the Bestiary opens)
bash mods/sotn-ultimate/tools/build_bestiary.sh --append
# ... and the Japanese dub's area banners after it (the resident reads them)
bash mods/sotn-ultimate/tools/build_jp_banners.sh --append
# KO: the three pause menu files (Alucard, Richter, the Marias), at the sectors src/dra/cd.c reads (the menu's glyphs first)
python3 mods/sotn-ultimate/tools/ko_glyph_banks.py
bash mods/sotn-ultimate/tools/build_komenu.sh --append
# W-007: Alucard's Genya-costume sprites: build/us/ARC_F3.BIN (the finished ARC_F2.BIN + Genya sheet)
.venv/bin/python mods/sotn-ultimate/tools/build_arcf3.py
# VAB/SD_MAR.VB grows with the field voices on: the unused retail ARC_F.BIN gives its sectors back (build_sysopt.sh removed any earlier one)
if [ "${KO_FIELD_VOICE:-0}" = 1 ]; then .venv/bin/python mods/sotn-ultimate/tools/gen_ps1jp_banks.py --arcf; fi
# v1.6: no Korean file of its own on the disc any more. Checked first: the glyph block's pins (KO_BLK, KO_SHA)
export KO_BLK=${KO_WK}/P4시험/ko_glyph_block_mgalmuri12_v14h.bin
export KO_SHA=8c267e791d396c1f17ec4d20d7d09027a996dad2c53a18cd537856191ec07625
python3 mods/sotn-ultimate/tools/check_ko_glyph.py || { echo 'check_ko_glyph FAILED' >&2; exit 1; }
# the stages' glyph banks, the songs after them, the resident pack: ko_banks makes them all and puts them in place
ko_banks() {
    python3 mods/sotn-ultimate/tools/ko_glyph_banks.py || exit 1
    bash mods/sotn-ultimate/tools/build_komenu.sh --alu || exit 1
    bash mods/sotn-ultimate/tools/build_ko_song.sh || exit 1
    python3 mods/sotn-ultimate/tools/ko_glyph_banks.py --apply || exit 1
    python3 mods/sotn-ultimate/tools/build_ko_area.py || exit 1
}
ko_banks
# Richter in the coat in the endings: build/us/SELRIC2.BIN (SEL.BIN + the
# RIC2 art); made again below from the final SEL
(cd mods/sotn-ultimate/tools && python3 build_selric2.py)
# the PSP's Maria Tactics demo: build/us/DEMOKEY.BIN slot 26 from the PSP disc
python3 mods/sotn-ultimate/tools/gen_psp_tactics.py
# TOP was relinked above, after the first --apply: fill its PSP copies now, not only after make disk
[ "$MOD_PSP_DUB" != 1 ] || python3 mods/sotn-ultimate/tools/psp_script.py --apply
# what the overlays hold after every patch above; compared below, after make disk
sha1sum build/us/*.BIN > build/us/before_disk.sha1
# KO_NO_DISK=1: every file, no disc image
if [ "${KO_NO_DISK:-0}" = 1 ]; then echo "KO_NO_DISK: every file is built, no disc image made"; exit 0; fi
cp include/lba_us.h build/lba_before.h; wc -c build/us/*.BIN > build/us/sizes_${MOD_BUILD_RERUN:-0}.txt
# (make disk, step by step: its build relinks an overlay now and then (NP3), which drops the glyph bank after it, and the
# sector table would be written from the shorter file: the banks go back before the table and before the image)
# (the same banks, not made again: a relinked file has lost its other patches too, and its bank would come out different)
ko_again() { bash mods/sotn-ultimate/tools/build_ric_tail.sh > /dev/null || exit 1; python3 mods/sotn-ultimate/tools/gen_ko_splice.py --apply-boss > /dev/null || exit 1; [ "$MOD_PSP_DUB" != 1 ] || python3 mods/sotn-ultimate/tools/psp_script.py --apply > /dev/null || exit 1; [ "$MOD_PSP_DUB" != 1 ] || python3 mods/sotn-ultimate/tools/prologue_scroll.py --apply > /dev/null || exit 1; python3 mods/sotn-ultimate/tools/gen_ko_cards.py > /dev/null || exit 1; python3 mods/sotn-ultimate/tools/ko_glyph_banks.py --apply > /dev/null || exit 1; }
SKIP_CHECK=1 quiet ./sotn.sh build us
ko_again
VERSION=us ./sotn.sh disk --lba-dry-run > include/lba_us.h.new && mv include/lba_us.h.new include/lba_us.h
quiet ninja
ko_again
VERSION=us quiet ./sotn.sh disk
if [ "$(sha1sum include/lba_us.h)" != "$LBA_BEFORE" ]; then
    diff build/lba_before.h include/lba_us.h | head -30 || true
    if [ "${MOD_BUILD_RERUN:-0}" -lt 3 ]; then # (v1.6: the Korean tails settle a pass later)
        echo "include/lba_us.h changed (disc files moved): building again"
        MOD_BUILD_RERUN=$((${MOD_BUILD_RERUN:-0} + 1)) exec bash "$0" "$@"
    fi
    echo "FAIL include/lba_us.h changed again and again" >&2
    exit 1
fi
# make disk relinks the overlays that include lba_us.h (SEL): patch them
# again and remake the image (BO6, copied into BO6RIC2 above, must not be
# among them: --check compares both)
if [ "$MOD_PSP_DUB" = 1 ]; then
    out=$(python3 mods/sotn-ultimate/tools/psp_script.py --apply;
          python3 mods/sotn-ultimate/tools/prologue_scroll.py --apply)
    echo "$out"
    if echo "$out" | grep -q "BIN"; then
        VERSION=us quiet ./sotn.sh disk
    fi
    python3 mods/sotn-ultimate/tools/psp_script.py --check
    python3 mods/sotn-ultimate/tools/prologue_scroll.py --check
fi
# make disk may also relink an overlay with an area name card (seen on ST0, depending on file times): put the
# Korean cards back, remake the image, and stop unless all of them are Korean
out=$(python3 mods/sotn-ultimate/tools/gen_ko_cards.py)
echo "$out"
if echo "$out" | grep -q "(spliced)"; then
    VERSION=us quiet ./sotn.sh disk
fi
out=$(python3 mods/sotn-ultimate/tools/gen_ko_cards.py --check)
if echo "$out" | grep -q "(spliced)" || ! echo "$out" | grep -q "(already Korean)"; then
    echo "FAIL area name cards are not Korean on the disc" >&2
    exit 1
fi
# (relinked files lost their glyph banks: put back)
ko_sha=$(sha1sum build/us/*.BIN | sha1sum)
ko_again
if [ "$(sha1sum build/us/*.BIN | sha1sum)" != "$ko_sha" ]; then VERSION=us quiet ./sotn.sh disk; fi
# 3877: SEL's zero-filled bss tail runs past 0x801E0000 (the map blueprint buffer): fill it with the blueprint's own top bytes
# so loading SEL restores them (patch_sel_maptail.py). After the last SEL patch, before SELRIC2 is made from it.
out=$(python3 mods/sotn-ultimate/tools/patch_sel_maptail.py --apply)
echo "$out"
if echo "$out" | grep -q patched; then
    VERSION=us quiet ./sotn.sh disk
fi
python3 mods/sotn-ultimate/tools/patch_sel_maptail.py --check
# (the movies write over the blueprint's top again: DRA's ModRestoreMapTop, from the resident pack's copy, build_ko_area.py)
# SELRIC2 from the final SEL (relinked and patched above)
out=$(cd mods/sotn-ultimate/tools && python3 build_selric2.py)
echo "$out"
if echo "$out" | grep -q changed; then
    VERSION=us quiet ./sotn.sh disk
fi
# FS.BIN from the final area files (patched above; same layout)
out=$(python3 mods/sotn-ultimate/tools/gen_fullscreen_stages.py --update)
echo "$out"
if echo "$out" | grep -q changed; then
    VERSION=us quiet ./sotn.sh disk
fi
# the per-area Full copies' sectors in the resident's tables vs this image
# (they are read from the last image when the tables are made: a copy that
# moved since would load the wrong sectors)
python3 mods/sotn-ultimate/tools/gen_fullscreen_stages.py --check || exit 1
# make disk relinks some overlays, which drops what was patched into them after the link. SEL, SELRIC2 and DRA are patched
# again above; any other file that no longer holds what it held before make disk lost a patch
lost=$(sha1sum -c --quiet build/us/before_disk.sha1 2>/dev/null | sed 's/: .*//' | grep -vE '/(SEL|SELRIC2|DRA)\.BIN$' || true)
if [ -n "$lost" ]; then
    echo "FAIL changed by make disk and not patched again: $(echo $lost)" >&2
    exit 1
fi
python3 mods/sotn-ultimate/tools/check_ric_stairs.py || exit 3
echo "OK   make disk: the patched files are as they were ($(wc -l < build/us/before_disk.sha1) files)"
# Raw-copied XA sectors keep retail addresses; fix them or music/voices break
python3 mods/sotn-ultimate/tools/fix_sector_headers.py build/sotn.us.bin
# cd.c's / SEL's literal sector numbers (not from lba_us.h) vs the image
python3 mods/sotn-ultimate/tools/check_cd_lba.py build/sotn.us.bin
# BGM fix: the disc's XA sectors (file/channel at XA_STR1+cd_addr+channel) must match the song table
python3 mods/sotn-ultimate/tools/check_xa_table.py image build/sotn.us.bin || { echo "FAIL check_xa_table image" >&2; exit 1; }

bash mods/sotn-ultimate/tools/check_dra_layout.sh
# MARIA2.BIN was linked against DRA symbols (build/us/mod/mar2/mod_syms.txt:
# g_ModSubwpnIcons, D_800A3B70, any moved one) before make disk relinked
# DRA: none may have moved
while read -r s _ a; do
    a=${a%;}
    want=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print "0x" $1}')
    if [ "$want" != "$a" ]; then
        echo "FAIL MARIA2 linked against $s $a (DRA has $want): run build_disc.sh again"
        exit 1
    fi
done < build/us/mod/mar2/mod_syms.txt
echo "OK   MARIA2 DRA symbols ($(wc -l < build/us/mod/mar2/mod_syms.txt))"
# the same for the resident pack's code
while read -r s _ a; do
    a=${a%;}
    want=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print "0x" $1}')
    if [ -n "$want" ] && [ "$want" != "$a" ]; then
        echo "FAIL newarea linked against $s $a (DRA has $want): run the build again"
        exit 1
    fi
done < build/us/mod/newarea/syms.txt
echo "OK   newarea DRA symbols ($(wc -l < build/us/mod/newarea/syms.txt)), $(stat -c %s build/us/mod/newarea/code.bin) B"
python3 mods/sotn-ultimate/tools/build_ko_area.py --check || exit 1
bash mods/sotn-ultimate/tools/build_ric_tail.sh --check || exit 1
python3 mods/sotn-ultimate/tools/ko_glyph_banks.py --check || exit 1
python3 mods/sotn-ultimate/tools/check_bss_odd.py || exit 1
# the same for the System screen options' code in ARC_F2.BIN
# (syms.txt also holds the cheats' derived values: ModHdEntry = HandleDamage, ModStairsA/B = func_80109990 + 0x2D2 / + 0x35E,
# and the two instruction words ModHdOrig0/1, which are not addresses: build_sysopt.sh already checked them against the built DRA)
while read -r s _ a; do
    a=${a%;}
    off=0; w=$s
    case "$s" in
        ModHdOrig0|ModHdOrig1) continue ;;
        ModHdEntry) w=HandleDamage ;;
        ModStairsA) w=func_80109990; off=$((0x2D2)) ;;
        ModStairsB) w=func_80109990; off=$((0x35E)) ;;
    esac
    want=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$w" '$3==s{print "0x" $1}')
    if [ -z "$want" ]; then # (a main SDK function: config/symbols.us.txt)
        want=$(awk -v s="$w" '$1==s{sub(/;/,"",$3); print tolower($3)}' config/symbols.us.txt)
    fi
    if [ -n "$want" ]; then want=$(printf '0x%08x' $((want + off))); fi
    a=$(printf '0x%08x' $((a)))
    if [ "$want" != "$a" ]; then
        echo "FAIL sysopt linked against $s $a (DRA has $want): run build_disc.sh again"
        exit 1
    fi
done < build/us/mod/sysopt/syms.txt
echo "OK   sysopt DRA symbols ($(wc -l < build/us/mod/sysopt/syms.txt)), ARC_F2.BIN $(stat -c %s build/us/ARC_F2.BIN) bytes"
# the same for the resident module (BIN/ULTIMATE.BIN)
while read -r s _ a; do
    a=${a%;}
    want=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print "0x" $1}')
    if [ -z "$want" ]; then
        want=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); print tolower($3)}' config/symbols.us.txt)
        a=$(echo "$a" | tr A-F a-f)
    fi
    if [ "$want" != "$a" ]; then
        echo "FAIL resident linked against $s $a (DRA has $want): run build_disc.sh again"
        exit 1
    fi
done < build/us/mod/resident/syms.txt
# DRA reads it from OFF_BIN_ULTIMATE (0 = not on the list of
# tools/sotn-assets/mods/lba.go: it would never be loaded)
if ! grep -qE "^#define OFF_BIN_ULTIMATE 0x[0-9A-F]+" include/lba_us.h; then
    echo "FAIL resident: OFF_BIN_ULTIMATE is not in include/lba_us.h"; exit 1
fi
echo "OK   resident DRA symbols ($(wc -l < build/us/mod/resident/syms.txt)), sector $(grep -oE "OFF_BIN_ULTIMATE 0x[0-9A-F]+" include/lba_us.h | cut -d" " -f2)"
# v1.5 port: the same for the character menu's code (its address is g_Pix + 0x2000)
while read -r s _ a; do
    a=${a%;}
    want=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print "0x" $1}')
    if [ -z "$want" ]; then
        want=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); print tolower($3)}' config/symbols.us.txt)
        a=$(echo "$a" | tr A-F a-f)
    fi
    if [ "$want" != "$a" ]; then
        echo "FAIL charmenu linked against $s $a (DRA has $want): run build_disc.sh again"
        exit 1
    fi
done < build/us/mod/charmenu/syms.txt
pix=$(printf "0x%08X" $((0x$(mipsel-linux-gnu-nm build/us/dra.elf | awk '$3=="g_Pix"{print $1}') + 0x2000)))
if [ "$pix" != "$(cat build/us/mod/charmenu/addr.txt)" ]; then
    echo "FAIL charmenu linked at $(cat build/us/mod/charmenu/addr.txt) (g_Pix[1] is $pix): run build_disc.sh again"
    exit 1
fi
echo "OK   charmenu DRA symbols ($(wc -l < build/us/mod/charmenu/syms.txt))"
# SEL writes DRA's stage table at a fixed address (src/characters/shared/char_banks.h)
lba=$(awk '$2 == "g_StagesLba" {print $1}' build/us/dra.map | head -1)
if [ "$lba" != "0x800a3ad8" ]; then
    echo "FAIL g_StagesLba is at $lba: set MOD_STAGES_LBA in mods/sotn-ultimate/src/characters/shared/char_banks.h" >&2
    exit 1
fi
echo "OK   g_StagesLba 0x800a3ad8 (the character sound banks)"
bash mods/sotn-ultimate/tools/check_no_dirt.sh
python3 mods/sotn-ultimate/tools/check_stage_data.py
if [ "$MOD_PSP_DUB" = 1 ]; then
    # Freshness assert: GEN_H must still be repack output. A late
    # assets-build clobbers it with retail values -> 483 cryptic FAILs.
    # Repack once more (deterministic: same XA bytes, no re-disk needed).
    if [ "$(sha1sum src/dra/gen/us/xa_music_config.h | cut -d' ' -f1)" != "$GENH_SHA" ] || [ src/.assets_build_done_us -nt build/us/XA_STR1. ]; then
        echo "GEN_H changed after repack (marker/XA/GENH: $(stat -c %y src/.assets_build_done_us build/us/XA_STR1. src/dra/gen/us/xa_music_config.h | tr '\n' ' ')): repacking once"
        PSP_DUB_JP=${PSP_DUB_JP:-0} .venv/bin/python mods/sotn-ultimate/tools/repack_xa.py $DUB_FLAGS $BGM_FLAGS ${REPACK_XA_FLAGS:-}
        GENH_SHA=$(sha1sum src/dra/gen/us/xa_music_config.h | cut -d' ' -f1)
    fi
    if [ "$(sha1sum src/dra/gen/us/xa_music_config.h | cut -d' ' -f1)" != "$GENH_SHA" ]; then
        echo "GEN_H still stale after repack: refusing check_psp_dub" >&2
        exit 1
    fi
    python3 mods/sotn-ultimate/tools/check_psp_dub.py
fi
python3 mods/sotn-ultimate/tools/check_status_shift.py | tail -1
# (every string SEL still writes over must be the one it was made for)
python3 mods/sotn-ultimate/tools/check_menu_text.py || { echo "ABORT: SEL's menu text lands on other strings" >&2; exit 3; }
# KO trial only: menu text check is report-only. The trial replaces
# relic/spell names (Sprite Card, Nosedevil Card slots) with KO codes
# (F040..F09A, bytes f0 40..f0 9a), so a mismatch vs retail bytes is
# expected. Tag each mismatch row: [KO expected] when the DRA bytes contain
# a KO code, else [UNEXPECTED] (any UNEXPECTED still fails the build).
if ! menu_out=$(python3 mods/sotn-ultimate/tools/check_menu_text.py 2>&1); then
    echo "$menu_out"
    if ! echo "$menu_out" | python3 -c '
import re, sys
out = sys.stdin.read()
body = out.split("FAIL menu text:", 1)[1] if "FAIL menu text:" in out else out
print("KO trial: menu text mismatches (expected: relic/spell names replaced):")
unexpected = False
for row in body.strip().split(";"):
    row = row.strip()
    if not row:
        continue
    ko = False
    try:
        import json as _json
        _br = _json.load(open("src/dra/gen/us/ko_jp_bundle_rows.json", encoding="utf-8"))
        _bset = {("0", i * 52) for i in _br.get("equip", [])} | {("1", i * 32) for i in _br.get("acc", [])}
        _tm = re.search(r"table (\d+) \+0x([0-9A-Fa-f]+)", row)
        if _tm and (_tm.group(1), int(_tm.group(2), 16)) in _bset:
            ko = True  # #240: KO bundle-pointer row (name lives in KO_JP.BIN, loaded at menu-open)
    except Exception:
        pass
    m = re.search(r"DRA has ([0-9a-fA-F]+)", row)
    if m:
        hx = m.group(1).lower()
        for i in range(0, len(hx) - 3, 2):
            hi = hx[i:i+2]
            if hi in ("f0", "f1", "f2", "f3"):
                lo = int(hx[i+2:i+4], 16)
                if (hi == "f0" and 0x40 <= lo) or hi in ("f1", "f2") or (hi == "f3" and lo <= 0x47):
                    ko = True  # #240: full KO map F040-F347 (names use F1xx/F2xx too)
                    break
    if not ko:
        unexpected = True
    print(("[KO expected] " if ko else "[UNEXPECTED] ") + row)
sys.exit(1 if unexpected else 0)
'; then
        echo "KO trial: UNEXPECTED menu text mismatch (not a KO replacement)" >&2
        exit 1
    fi
else
    echo "$menu_out"
fi
python3 mods/sotn-ultimate/tools/check_music_loops.py build/sotn.us.bin || exit 1
# splat's absolute addresses inside moved symbols (stale = broken asm
# cutscenes; fix: check_abs_syms.py --write, then build again)
python3 mods/sotn-ultimate/tools/check_abs_syms.py || true
echo "--- files that differ from retail:"
sha1sum -c config/check.us.sha 2>/dev/null | grep -v ": OK$" || true

if [ -s build/us/cc1_errors.log ]; then
    echo "FAIL: compiler errors before the image copy (build/us/cc1_errors.log); no image is made" >&2
    sort -u build/us/cc1_errors.log | head -10 >&2
    exit 1
fi
# an emulator holding the disc open blocks the copy: write a second name
if ! cp build/sotn.us.bin "$OUT" 2>/dev/null; then
    echo "$OUT is in use: writing ${OUT%.bin}2.bin instead"
    OUT="${OUT%.bin}2.bin"
    cp build/sotn.us.bin "$OUT"
fi
# its cue sheet names the bin (the main disc's .cue already exists)
cue="${OUT%.bin}.cue"
if [ ! -f "$cue" ]; then
    printf 'FILE "%s" BINARY\r\n  TRACK 01 MODE2/2352\r\n    FLAGS DCP\r\n    INDEX 01 00:00:00\r\n' \
        "$(basename "$OUT")" > "$cue"
fi
# 3491: runs on EVERY build (it used to sit inside the "no cue yet" block and was skipped on a same-name rebuild)
# The linked image must carry the KO fetch (else the menu hangs).
# addiu v0,a0,4096 (n = ch-0xF000) near sltiu *,*,KO_GLYPH_COUNT (dra.h; v14c 819 = 0x333) in func_80106A28.
if ! python3 - build/sotn.us.bin <<'PYEOF'
import re, sys
d = open(sys.argv[1], 'rb').read()
cnt = int(re.search(r"#define KO_GLYPH_COUNT (\d+)", open('src/dra/dra.h', encoding='utf-8').read()).group(1))
# (any registers: addiu r,r,4032 = imm 1000 op 9; sltiu r,r,count = op 0xB; the pair within 128 bytes)
A = [m.start() for m in re.finditer(rb'\x00\x10.[\x24-\x27]', d, re.S)]
B = [m.start() for m in re.finditer(re.escape(cnt.to_bytes(2, 'little')) + rb'.[\x2c-\x2f]', d, re.S)]
a, b = next(((x, y) for x in A for y in B if 0 < abs(x - y) < 432), (-1, -1))
# raw image offsets -> payload offsets (2048 of every 2352 B sector): the pair can straddle a sector boundary when DRA's code moves (EDC/ECC bytes in between)
log = lambda o: (o // 2352) * 2048 + max(0, min(2048, o % 2352 - 24))
ok = a >= 0 and b >= 0 and abs(log(a) - log(b)) < 128
sys.exit(0 if ok else 1)
PYEOF
then
    echo "ABORT: image lacks the KO fetch pair (bad link)" >&2
    exit 2
fi
echo "OK   KO fetch pair in image"
echo "copied to $OUT"
# The Japanese Konami logo movie (LOGO15XA.STR) is the LAST build step, in the repo
# (it used to be an out-of-repo post step and silently dropped out of the next build).
# JP_T1 = the Japanese disc's Track 1 (.bin, or the .ecm — decoded with tools/unecm.c).
if [ "${JP_MOVIE:-1}" != 0 ]; then
    JP_T1="${JP_T1:-build/jp_t1/jp_t1.bin}"
    [ -f "$JP_T1" ] || { echo "ABORT: JP movie step needs JP_T1 ($JP_T1 missing); JP_MOVIE=0 skips" >&2; exit 3; }
    python3 mods/sotn-ultimate/tools/jp_movie.py "$OUT" "$JP_T1" || { echo "ABORT: JP movie step failed" >&2; exit 3; }
fi
# The shipped title / loading / 1792-caption art (F_TITLE0 F_TITLE1 F_SEL F_GAME F_GAME2, sha-pinned in ko_assets/title46)
# goes in as a build step too — no replacement may live outside the build.  TITLE_RESTORE=0 skips.
if [ "${TITLE_RESTORE:-1}" != 0 ]; then
    python3 mods/sotn-ultimate/tools/title_restore.py "$OUT" mods/sotn-ultimate/ko_assets/title46 || { echo "ABORT: title restore failed" >&2; exit 3; }
fi
if [ -s build/us/cc1_errors.log ]; then
    echo "CC1 ERRORS: $(sort -u build/us/cc1_errors.log | wc -l) lines (build/us/cc1_errors.log)"
else
    echo "OK   no compiler errors in the build steps"
fi
