# SOTN Ultimate 한국어화 — v0.9.6a 베타

[SOTN Ultimate](https://github.com/renanbianchi/sotn-ultimate)에 한국어를 넣는 비공식 포크입니다. 원작자의 작업이 아닙니다. 계획은 [ROADMAP.md](ROADMAP.md) 에 있습니다.

게임 플레이와 원판의 느낌은 그대로 두고, 번역과 함께 원판에 있었을 법한 것만 더합니다. 새로 넣는 메뉴·화면도 원판 그림 조각과 화면 틀을 다시 써서 만듭니다.

A fork of SOTN Ultimate that adds Korean; gameplay and look stay as in the original, and additions reuse the game's own art and screens. **v0.9.6a (beta, built on Ultimate v1.6)** is installed from a single web page — you supply your own discs; this repository and the page contain no game data. The original mod is by renanbianchi; this fork is unofficial.

**웹 패처: https://ataho99.github.io/sotn-ultimate-kr/** (크롬·엣지 최신판, 설치 없음 · GitHub Pages 는 `ko` 브랜치의 `docs/` 폴더에서 게시)

> 0.9.6a 는 0.9.6 과 같은 얼티밋 1.6 바탕입니다. 0.9.6 을 쓰던 분은 [릴리스](https://github.com/ataho99/sotn-ultimate-kr/releases/tag/v0.9.6a-beta)의 작은 패치 파일(xdelta)로 올려도 되고, 같은 재료로 웹 패처에서 새로 만들어도 됩니다. 0.9.5 이전을 쓰던 분은 얼티밋 1.6 이미지로 웹 패처에서 새로 만드세요.
>
> 기존 저장은 게임 안 세이브 방에서 한 것이면 그대로 이어집니다. 저장이 안 보이면 쓰던 메모리 카드 파일을 새 이미지의 카드 이름으로 복사하세요. 에뮬레이터의 상태 저장은 이어지지 않습니다.

**[💖 후원](https://litt.ly/smash99)** — 작업 후원입니다. 게임 파일은 배포하지 않습니다.

## 화면

에뮬레이터에서 찍은 화면입니다(2배 확대).

| 타이틀 | 알루카드 간편조작 — R2 변신 링 |
|---|---|
| <img src="docs/screens/title.png" width="400" alt="타이틀"> | <img src="docs/screens/ring.png" width="400" alt="R2 변신 링"> |
| 워프 지도 (도서카드 · 워프 방) | 지도에서 고른 워프 방에 도착 |
| <img src="docs/screens/warp_map.png" width="400" alt="워프 지도"> | <img src="docs/screens/warp_arrive.png" width="400" alt="워프 방 도착"> |
| 지역 이름 카드 | 사역마 음성 자막 |
| <img src="docs/screens/cards.png" width="400" alt="지역 이름 카드"> | <img src="docs/screens/familiar.png" width="400" alt="사역마 음성 자막"> |
| 사역마 음성 자막 — 검마 | |
| <img src="docs/screens/familiar_sword.png" width="400" alt="검마 음성 자막"> | |

## 진행 상황 (2027-01-01)

| 단계 | 상태 |
|---|---|
| 준비 · 원작 재현 · 조사 · 설계 · 한글 출력 시험 (P0–P4) | 완료 — 원작 v1.4 기준 |
| 원문 추출 · 용어집 (P5) | 완료 — 원문 1,715행, 용어는 일본판 기준 |
| 번역 · 삽입 (P6) | 완료(v0.9 범위) — 메뉴·장비·아이템·유물·주문·대사·저장 문구 한글 |
| **배포 (P7)** | **v0.9.6a 베타** — 웹 패처(재료 검사 → 조립 → 지문 확인) |
| 얼티밋 업데이트 반영 (P8) | 얼티밋 v1.6 반영 |

- 번역은 원문에서 새로 했습니다. 기존 PS1 한글패치 문장은 쓰지 않았고, 제작진은 크레딧에 「참고」로 밝힙니다.
- 글꼴: [MGalmuri](https://github.com/MonadABXY/mgalmuri-font)(OFL) · [Galmuri](https://github.com/quiple/galmuri)(OFL) · 그림 속 한글(지역 이름 카드 새 그림)은 코트라 손글씨체(KOTRA). 타이틀 아래 두 줄(영문·숫자)은 성곡체 — 국민대학교.
- 작업 브랜치: `ko` · 얼티밋 업데이트 반영 브랜치: `sotn-ultimate`

### 0.9.6a 에서 바뀐 것

| 항목 | 내용 |
|---|---|
| 리히터 조작 | 하이점프는 **L1**, 블레이드 대시는 **△**, 아이템 크래시는 **R1**, 소울 플라이는 **R2**(공중, 얼티밋 밸런스). 두 밸런스 모두 같은 버튼이고, 하이점프와 블레이드 대시는 뛰는 중에도 됩니다. 원래 커맨드도 그대로 쓸 수 있습니다. 알루카드와 마리아의 조작은 그대로입니다 |
| 버튼 설정 | 리히터의 버튼 설정에 하이점프와 블레이드 대시가 들어가서 원하는 버튼으로 바꿀 수 있습니다. 리히터의 버튼을 바꿔 둔 저장은 처음 한 번 새 기본값으로 돌아갑니다 |
| 빠져 있던 것을 채움 | 리히터 버튼 설정에서 돌려차기와 소울 플라이의 한글 이름 |
| 메모리 | 게임 안에서만 쓰는 한글 글자 206개를 구역 파일로 옮겨, 남는 자리가 9,118바이트에서 13,040바이트로 늘었습니다([메모리 지도](docs/memory/memory-0.9.6a.png)) |

### 0.9.6 에서 더한 것

| 항목 | 내용 |
|---|---|
| 얼티밋 1.6 | 얼티밋 밸런스(알루카드 · 리히터 · 두 마리아), 리히터와 마리아의 레벨, 미니맵, 도감, 전체 화면, 듀얼쇼크 진동과 아날로그 스틱, 리히터 새 기술(스핀 킥 · 2단 점프 · 소울 플라이), 새턴 구역의 새 그림, 끊기지 않는 새턴 음악. 추가 설정의 새 항목과 도감 설명, 사서의 성우 인사말이 한글로 나옵니다 |
| 싸우는 중의 자막 | 싸우는 중에 하는 말과 게임 오버 때 보스가 하는 말에 한글 자막. 주인공과 보스의 짧은 외침은 그 머리 위에 뜹니다(0.9.5k 까지는 나오지 않았습니다) |
| 리히터 하이점프 | 버튼 하나로 하이점프, 공중에서도 가능. 뛴 뒤에 2단 점프를 한 번 더 할 수 있습니다(0.9.6 에서는 ↑ + △, 0.9.6a 부터 L1) |
| 고친 것 | 영어로 나오던 뒤집힌 성의 구역 이름을 한글로 · 겐야 의상으로 박쥐가 되면 머리와 발이 하얗게 나오던 것 · PS1 더빙에서 반요정의 노래만 영어로 나오던 것 · 뒤집힌 성 외벽의 이름을 일본판에 맞춰 「이계 측 외벽」으로 · 저장을 불러온 뒤 「낫토」의 이름이 비어 보이던 것 · 금 반지와 은 반지의 설명을 원문대로 번갈아 읽는 한 문장으로 · 리히터가 계단 가운데서 위를 보고 설 때 팔이 빠져 보이던 것 |

### 0.9.5 공개 뒤에 더한 것 (0.9.5a ~ 0.9.5k)

| 항목 | 내용 |
|---|---|
| 알루카드 의상 「겐야」 | 메뉴의 설정 → 추가 설정 → 의상에서 기본 / 겐야를 고릅니다. 놀다가 바꿔도 되고 새 게임을 시작할 때 고를 수도 있습니다. 옷과 메뉴 얼굴, 대화 얼굴이 함께 바뀌고 저장에 남습니다(엔딩 대화의 얼굴은 알루카드 그대로입니다) |
| 워프 지도 | 매지컬 티켓(도서카드)을 쓰거나 워프 방에서 ↑ 를 누르면 성 지도가 열립니다. 손에 들었든 홀더에 두었든 티켓은 도서관과 가 본 워프 방, 워프 방에서는 가 본 워프 방 중에서 고릅니다. 방향키로 고르고 ○ · □ 로 결정, 취소는 없습니다. 도착은 원래 워프처럼 게이트에서 |
| 하이점프 | ↑ + 백대시 버튼, 공중에서도 가능. 하이점프를 할 때마다 2단 점프를 다시 쓸 수 있습니다 |
| 지역 이름 | 지역에 들어올 때마다 나옵니다 |
| 보스 | 데스 1형태와 가짜 랄프 · 그랜트 · 사이파의 체력을 올렸습니다 |
| 표기 · 글꼴 | 알루카드 · 알루카트 표기, 타이틀 아래 두 줄 성곡체 |
| 고친 것 | 제보받은 멈춤 · 빈 대사창 · 깨진 이름 상자 · 자막 누락 (판별 내용은 [Releases](../../releases)) |

### v0.9.5 에서 새로 들어간 것

v0.9.3 대비 주요 항목입니다.

| 항목 | 내용 |
|---|---|
| 알루카드 간편조작 | R1 을 누른 채 □ · ○ · ✕ · △ 로 스펠, 앉아서 R1 + 버튼으로 나머지 스펠, R2 + 방향으로 변신(박쥐 · 늑대 · 안개) 링. 링 아래 칸으로 변신 해제 · 못 얻은 변신은 회색 · 열리고 닫힐 때 효과 · 링이 열린 동안 게임 감속 · 안개로 변신한 직후 R2 를 쥐고 있어도 안개가 방향키대로 움직임 · R2 를 누르기 전부터 누르고 있던 방향은 선택으로 받지 않음. 늘 켜져 있음 |
| 마리아 직접 발동 | 새턴 마리아는 R1 + 버튼 4종, R2 + 버튼 4종으로 필살기. PSP 마리아(L2)는 **작업 중**. 리히터는 0.9.6a 부터 R1 조합 대신 버튼 하나로 씁니다(위 「0.9.6a 에서 바뀐 것」) |
| 사역마 음성 자막 | 8픽셀 한글 자막이 사역마 몸 아래에서 따라다님 |
| 노래 자막 | 노래 재생 중 12px 한글 두 줄, 글자마다 꽃잎처럼 나타나고 사라지는 효과(가사 자막 삽입: 야상곡 PS1·PSP판, I Am the Wind). 놀 때와 도서관 사운드 테스트에서 나오고, 제작진 글이 올라갈 때는 나오지 않음 |
| 타이틀 화면 | 한글 로고 · 버전 줄 · Presented by smash99 줄 |
| 사운드 모드 | 한글 곡명 33곡 · 곡 설명 29곡 |
| 지역 이름 카드 | 새 그림(영문 줄 + 구분선 + 한글 줄, 한글은 코트라 손글씨체) |
| 추가 설정(Extra settings) | 스크롤 메뉴 · 치트 10종 · 8px 한글 팝업 |
| 사역마 목록 화면 | 한글 이름 7종(박쥐 · 고스트 · 요정 · 아기 악마 · 검마 · 반요정 · 코악마) · 유물 이름 표기 맞춤 |
| 그 밖의 한글 | PS1 일본어 필드 음성(끝 다듬기) · 프롤로그 스크롤 글자 2배 폭 · 더빙 라벨 Saturn → STN · 상점·사서 한글 이름 · 저장 문구 가운데 정렬 |
| 얼티밋 v1.5 반영 | v1.4 → v1.5 변경 109개 파일 중 100개 반영, 7개는 겹쳐서 한글판 쪽을 택함, 1개 일부 반영, 1개는 생성물 |
| 상주 메모리 확장 | 새 상주 구역을 만들어 추가 기능을 얹을 자리를 마련. 버전마다 쓰는 자리를 그린 [메모리 지도](docs/memory/memory-0.9.6a.png) |

---

# 한글판 v0.9.6a 사용·제작 안내


## ⚠ 법적 고지

- 이 저장소와 웹 패처에는 **게임 ROM·디스크 이미지·원본 음성·그림·대사 원문이 들어 있지 않습니다.** 앞으로도 넣지 않습니다(`.gitignore` 로 디스크 이미지 확장자 제외).
- 패치는 **본인이 가진 정품 디스크에서 만든 이미지**를 재료로 넣었을 때만 결과물을 만듭니다. 재료는 사용자 브라우저 안에서만 읽고, 외부 서버로 전송하지 않습니다. 페이지가 바깥과 주고받는 것은 만든 횟수뿐입니다(깃허브 릴리스의 작은 파일을 한 번 부르고, 그 수를 읽어 보여 줍니다).
- 원작과 얼티밋 모드의 권리는 각 권리자에게 있습니다. 이 프로젝트는 비영리 팬 번역입니다.
- 이슈·PR 에 ROM·디스크 이미지·세이브 외 원본 파일을 첨부하지 마세요.

## 빠른 시작 (플레이어용)

1. **재료를 준비합니다.** 아래 「재료」 표의 파일 3개입니다(얼티밋 1.6 의 bin 과 cue, 일본 PS1 의 트랙 1). 전부 필수이고, 판본이 다르면 패처가 진행하지 않습니다. 파일 이름은 달라도 됩니다.
2. **웹 패처 페이지를 엽니다.** 크롬·엣지(최신판) 권장 — 그 밖의 브라우저는 지원 대상이 아닙니다.
3. **재료를 고릅니다**(「폴더 선택」 또는 「파일 선택」) **→ 「한글 이미지 만들기」.** 재료 검사 → 조립 → 결과 지문 확인까지 자동입니다. 실패하면 `REJECT <종류>: <사유>` 가 나옵니다(아래 「리젝트」).
4. **`SOTN_Ultimate_v1.6_KR_v0.9.6a.bin` 과 `.cue` 를 저장해 같은 폴더에 두고 `.cue` 를 에뮬레이터에서 엽니다.** 저장 뒤 「임시 파일 지우기」를 누르면 브라우저 안의 작업 사본이 지워집니다. 이상한 곳은 이슈로 제보해 주세요.

### 재료 (왜 필요한가)

| 파일 | 판본 | 왜 필요한가 |
|---|---|---|
| 얼티밋 1.6 이미지 `.bin` + `.cue` | 얼티밋 공식 **v1.6** 결과물, 677,667,648B · 288,124섹터 · bin md5 `bb540de60ee3b245ae793847ffef39ab` · sha1 `6569a8e715d0636ff3ae410678119d9a16b105f4` · crc32 `de1ed682` | 바탕 이미지. 얼티밋의 공식 빌더 페이지(`builder.html`, [v1.6 릴리스](https://github.com/renanbianchi/sotn-ultimate/releases/tag/v1.6) 첨부)에 본인의 디스크를 넣어 직접 만든 것입니다. v1.5 이미지로는 만들 수 없습니다. 지문이 다르면 리젝트 |
| 일본 PS1 트랙 1 `.bin` | 일본 PS1 v1.2 (SLPM-86023) 의 트랙 1 · 545,440,560B · 231,905섹터 | 1997년 일본 성우 음성으로 PS1 음성 칸을 만듭니다. v1.2 만 받습니다. 트랙 2(음악)와 cue 는 필요 없습니다 |

### 리젝트 (고정 문구)

| 상황 | 출력 |
|---|---|
| 재료 없음 | `REJECT 없음: …` |
| 지문 다름 | `REJECT 지문다름: …` (필요한 판본 안내 포함) |
| 델타 적용 실패·결과 불일치 | `REJECT 적용실패: …` · `REJECT 불일치: …` → 화면의 로그를 그대로 이슈에 붙여 주세요 |

## 직접 빌드하기 (제작용)

저장소의 웹 패처와 재료만 있으면 배포판과 **바이트 동일**한 결과가 나옵니다. 소스에서 이미지를 새로 빌드하는 것은 제작자 환경 한정입니다. 절차와 해시는 [BUILD.md](BUILD.md) 를 보세요.

## 버그·오타 제보

[Issues](../../issues) 에서 양식 3종 중 고릅니다.

- **버그** — 판본·에뮬·위치·증상
- **번역 오류** — 화면·원문·현재 번역·제안
- **질문**

스크린샷·세이브는 도움이 됩니다. **ROM·디스크 이미지는 첨부하지 마세요.**

## 판본 비교 · 얼티밋 · 이 한글판

> 각 줄 끝 `[출처]` 는 아래 「출처」 목록 번호입니다. `—` 는 확인 가능한 출처를 찾지 못한 칸입니다(추측으로 채우지 않았습니다).

### 1. 원작 판본별 차이

| | **PS1 일본판**<br>(1997) | **PS1 북미/유럽판**<br>(1997) | **새턴판**<br>(1998) | **PSP 수록판**<br>(2007) |
|:--|:--|:--|:--|:--|
| **발매** | 1997-03-20<br>the Best<br>1998-03-19<br>v1.0 ~ v1.2 (주1)<br>[W1] | 북미 1997-10-03<br>유럽 1997-11<br>Greatest Hits<br>1998 [W1] | 일본 전용<br>1998-06-25 [W1] | 북미 2007-10-23<br>일본 2007-11-08<br>유럽 2008-02-18<br>[W1] |
| **음성** | 일본어 (원본)<br>성우 (주2)<br>[C1] | 영어 재녹음 [W1]<br>게임오버 음성<br>없음 (주3) | 일본어판 [W1] | 일본 외: 새 영어<br>음성, 일본어<br>선택 가능 [W1] |
| **번역** | 원문 | 뉘앙스가 다름<br>오프닝·지역명<br>새로 씀 (주4)<br>[T1][W1] | 일본어판 [W1] | 일본 외: 새 대본 [W1] |
| **플레이어블** | 알루카드 +<br>리히터 [C1] | 알루카드 +<br>리히터 [C1] | + 마리아 (보스도)<br>리히터 처음부터<br>[W1] | + 마리아 (보스도)<br>새 기술 [W1] |
| **지역·보스** | 기준판 | 치명적 버그<br>1건 수정 [W1] | 저주받은 감옥<br>지하 정원<br>+ 신규 보스 [W1] | — |
| **아이템·<br>사역마** | 기준판 | 사역마 Sprite·<br>Nosedevil 빠짐 [T1] | 새턴 전용 아이템<br>세 번째 손<br>[W1] | 빠졌던 사역마<br>복원, 영어판<br>Nocturne [W1] |
| **음악** | 기준판 | 사운드 테스트 추가 [W1] | 이전 작품 곡<br>리믹스 [W1] | 엔딩 곡 교체<br>(주5) [W1] |
| **화면·로딩** | — | — | 화면에 늘림<br>디더링 · 로딩 잦음<br>(주6) [W1] | — |
| **타이틀** | 기준판 | 로고·타이틀·<br>로딩 화면이<br>다름 [T1] | — | — |
| **조작** | ○ 확인 · ✕ 취소 | ✕ 확인 · △ 취소 [T1] | — | — |

**주석**

1. 일본판: 일본 1997-03-20 · 「PlayStation the Best」 1998-03-19 [W1]. 디스크 안 SLPM_860.23 파일 날짜로 v1.0(1997-02-19) · v1.1(1997-03-06) · v1.2(1998-01-19) 로 구분 — v1.1 은 불 늑대의 카르마 코인 미드롭 수정 + 윙 스매시 연속 사용 추가, v1.2 는 사운드 설정(타이틀에서 Select) 추가이며 「the Best」·「PSOne Books」 및 영어판도 이 빌드 [T1].
2. 일본판 성우: 알루카드 오키아유 료타로 · 리히터 야나다 키요유키 · 마리아 시이나 헤키루(어린 시절)/요코야마 치사(성인) · 드라큘라 와카모토 노리오 [C1].
3. 영어판: 현지화는 Jeremy Blaustein(녹음 현장엔 없었음) [W1]. 일본판의 게임오버 음성(마리아·서큐버스·리히터·데스)은 영어판에 없음 [T1].
4. 영어판 번역: 오프닝 글을 새로 씀, 지역명 변경(예: "Olrox's Room" → "Olrox's Quarters", "Catacomb" → "Catacombs") [T1]. 번역 문구 추가: "What is a man?" 등 [W1].
5. PSP 수록판: 마무리 곡 「I Am the Wind」 → 「Mournful Serenade」(야마네 미치루) [W1].
6. 새턴판: 해상도를 활용하지 않고 화면에 늘림(스프라이트 왜곡), 반투명을 디더링으로 대체, 다른 판보다 로딩이 잦고 길다 [W1].

PSP 수록판 = 「드라큘라 X 크로니클」 수록판. 이후 이식(한 줄): Xbox 360 XBLA 2007-03-21 · PSone Classics(PSN) 2007-07 · 「Castlevania Requiem」(PS4) 2018-10-26 · Android/iOS 2020-03-04 (크로니클판 기반) [W1]

### 2. 얼티밋 · 이 한글판 한눈에

> 얼티밋 칸의 「(v1.3)」「(v1.4)」「(v1.5)」「(v1.6)」 는 도입·수정 버전 표기입니다. 깃허브 Releases 에는 v1.3 부터 올라와 있어 v1.0 ~ v1.2 는 「—」 입니다. 버전이 안 적힌 항목은 깃허브에 도입 버전이 적혀 있지 않은 것입니다 [U2][U3].

| | **원작 PS1 북미판** | **얼티밋** (최신 v1.6)<br>이 한글판의 기반 = v1.6 | **이 한글판** |
|:--|:--|:--|:--|
| **기반** | PS1 북미<br>(SLUS-00067) | 북미 PS1<br>+ 새턴·PSP<br>추가분 [U2] | 얼티밋 v1.6 위에 얹음<br>(v0.9.6a) |
| **플레이어블** | 알루카드 +<br>리히터 [C1] | + 새턴 마리아<br>+ PSP 마리아 (보스도) [U2]<br>새턴 마리아 버튼 배치 (v1.4)<br>리히터·마리아<br>전용 일시정지 메뉴 (v1.5)<br>리히터·마리아 레벨 (v1.6) [U3] | — |
| **지역·보스** | 기준판 | 지하 정원 · 저주받은 감옥<br>+ 거꾸로 성 · 새턴 적·보스 [U2]<br>입구 성 첫 방문에<br>새턴 샤프트 (v1.4)<br>뒤집힌 성 14곳의 이름,<br>새턴 구역 새 그림 (v1.6) [U3] | 워프 지도로 이동<br>지역 이름을 들어올 때마다<br>(뒤집힌 성 포함, v0.9.6)<br>일부 보스 체력 상향 |
| **음성** | 영어 재녹음 [W1] | PSP 영어 더빙(기본)<br>· PS1 · 일본어 더빙 [U2]<br>일본어 더빙 음높이 (v1.3)<br>프롤로그 더빙별 (v1.5) [U3] | PSP · SATURN · PS1 세 칸<br>모두 일본어 (v0.9) |
| **번역** | 영어 새 대본 [T1] | PSP 영어 수정 대본 [U2]<br>일본어 더빙용 2009<br>재번역 대사 (v1.5)<br>(아이템·유물·적 이름은<br>북미판 그대로) [U3] | 일본판 기준 전면 재번역<br>(대사는 의역 허용, v0.9) |
| **밸런스** | PS1 값 | 새턴 / PS1 선택 [U2]<br>새턴 밸런스 추가 (v1.3)<br>클래식 / 얼티밋 옵션<br>리히터·마리아 (v1.5)<br>알루카드 PS1 / 새턴 /<br>얼티밋 세 가지 (v1.6) [U3] | — |
| **이동·전투** | — | 달리기 · 신속의 신발<br>공격해도 안 멈춤,<br>영혼 훔치기·암흑 변신 (v1.4)<br>세이브 방 달리기 (v1.5)<br>말 타기 효과음 (v1.3)<br>리히터 스핀 킥 · 2단 점프 ·<br>소울 플라이 (v1.6) [U3] | ↑ + 백대시 하이점프(공중 포함)<br>하이점프 뒤 2단 점프<br>리히터 하이점프 L1 ·<br>블레이드 대시 △ ·<br>아이템 크래시 R1 (v0.9.6a) |
| **메뉴·설정** | — | 추가 설정(Extra settings),<br>코스튬·버전 전환 (v1.5)<br>미니맵 · 도감 · 전체 화면 ·<br>타이틀로 나가기 (v1.6) [U3] | 추가 설정 하위 화면 한글<br>(알루카드·리히터·마리아)<br>리히터·마리아 일시정지 메뉴 한글 (v0.9.5)<br>치트: 알루카드 10종 ·<br>리히터·마리아 무한 체력·하트<br>(새턴 마리아는 MP 도) (v0.9.5)<br>1.6 새 메뉴와 도감 한글 (v0.9.6)<br>「타이틀로 나가기」 메뉴는 뺌:<br>START + SELECT 를 길게 누름 |
| **음악·사운드** | 사운드 테스트<br>추가 [W1] | 새턴 음악 [U2]<br>새턴 음악 루프 멈춤을<br>조용한 곳으로 (v1.4)<br>사운드 모드 곡명 (v1.5)<br>끊기지 않는 반복 (v1.6) [U3] | 사운드 모드 화면<br>한글 곡명 44곡 중 33곡<br>(일본 제목 없는 11곡은 영어 유지)<br>· 곡 설명 29곡 (v0.9.5) |
| **조작** | ✕ 확인 · △ 취소 [T1] | 듀얼쇼크 스틱 · 진동 (v1.6) [U3] | ○ 결정 · ✕ 취소<br>(일본판식, v0.9) |
| **자막** | — | — | 컷신 자막 길이를<br>음성에 맞춤<br>싸우는 중 · 게임 오버 자막 (v0.9.6) |
| **글꼴** | — | — | M갈무리 12px<br>갈무리 8px<br>(아래 「글꼴」 참고) |
| **추가 요소** | — | 새턴 독점 내용<br>+ PSP 추가분 [U2]<br>빌더: 디스크별 선택 버튼,<br>덤프 크기 검사 (v1.4) [U3] | 한글 타이틀 · Now Loading<br>오프닝 자막<br>「1792년 트란실바니아 지방」<br>사역마 이름 한글 7종<br>사역마·노래 자막 (v0.9.5) |
| **수정** | — | v1.3 ~ v1.6<br>릴리스 노트의 버그 수정<br>(Releases 참고) [U3] | — |
| **알려진<br>제한** | — | 우드랜드 실드 조합:<br>새턴 밸런스만 (v1.4),<br>양쪽 밸런스 (v1.5)<br>새턴 음악 0.5초 멈춤 (v1.4)<br>선스톤·문스톤은 플레이 시간<br>(v1.3 ~ v1.5) [U3] | — |

한글판의 도입 버전(v0.9 / v0.9.5)은 한글판 자체 기록 기준입니다. 자세한 변경은 아래 「3. 얼티밋이 구현한 것」 · 「4. 이 한글판이 더한 것」.

### 3. 얼티밋(sotn-ultimate)이 구현한 것

- **한 장의 PS1 디스크에 합친 것**: 북미 PS1(SLUS-00067)을 바탕으로, 새턴판 독점 내용(지하 정원·저주받은 감옥과 각각의 거꾸로 성, 새턴 적·보스·아이템·유물·음악, 플레이어블 새턴 마리아)과 PSP 크로니클판 추가분(PSP 영어 음성·수정 대본, 일본어 음성, PSP 마리아(플레이어블·선택 보스))을 가져왔습니다. 밸런스 옵션(새턴 값/PS1 값)과 다수의 수정이 들어 있습니다. [U1]
- **원본 무포함 · 사용자 빌드**: 저장소에 게임 데이터는 없고, 사용자가 세 디스크(PS1 북미 · 새턴 일본 T-9527G v1.400 · PSP 북미 ULUS-10277)로 빌더 페이지에서 직접 만듭니다. 결과 디스크는 릴리스의 MD5 로 확인합니다. [U1]
- **소스**: sotn-decomp 포크(2026-10-14 `698aab2` 기준), AGPL-3.0-or-later. [U1][U2]
- **더빙 선택**: 처음 세이브(소매 세이브)는 PSP 더빙으로 시작하고, PS1 더빙·일본어 더빙(PSP 영어 대본)을 고를 수 있습니다. [U1: 개발자 노트 플래그표]
- **v1.6 (2026-12-22, 커밋 `ff61d7e`, 최신)**: 얼티밋 밸런스 확장, 리히터·마리아 레벨, 미니맵, 도감, 전체 화면, 듀얼쇼크 스틱과 진동, 리히터 새 기술, 새턴 구역 새 그림, 끊기지 않는 새턴 음악 외 — 표 2 에 반영. 한글판 v0.9.6 과 v0.9.6a 의 바탕입니다. [U3]
- **v1.5 (2026-11-21, 커밋 `5c5173b`)**: 리히터·마리아 전용 일시정지 메뉴, 클래식 / 얼티밋 밸런스 옵션, 코스튬·버전 전환, 일본어 더빙 2009 재번역 대본, 신속의 신발 잔상·세이브 방 달리기, 게임오버 드라큘라 대사 복원 외 수정 다수 — 항목별로는 위 표 2 에 반영. 한글판 v0.9.5 는 v1.5 변경을 반영했습니다. [U3]
- **v1.4 (2026-11-08, 커밋 `22a9c6d`)**: 입구 성 첫 방문 새턴 샤프트 · 새턴 마리아 버튼 배치(Sakitoshi) · 신속의 신발 개선 · 리히터·마리아 기본 스테레오 외 — 표 2 에 반영. [U3]
- **v1.3 (2026-11-03, 커밋 `df11991`)**: 새턴 밸런스 추가(쥬얼 소드 등) · 말 타기 효과음 · 일본어 더빙 음높이 · 소스 공개(AGPL) 외 — 표 2 에 반영. v1.0 ~ v1.2 는 깃허브 Releases 에 없음(—). [U3]
- 크레딧: Konami · sotn-decomp(Xeeynamo) · sozud · Knight0fDragon(새턴 영어 번역 v1.021) · Castlevania Wiki · Redump. [U1]

### 4. 이 한글판이 더한 것

얼티밋 위에 얹은 변경만 적습니다(원문은 전부 새로 만든 것).

- **일본판 기준 전면 재번역** — 이름뿐 아니라 대사·설명 문장까지 일본판 원문 기준, 대사는 의역 허용. 기존 한글패치를 재료로 쓰려던 계획은 접고 전부 재번역. 지명은 기존 한패판 표기를 따름(예외).
- **장비·아이템 이름은 일본판 기준**, 가타카나 이름은 음차가 기본(영문판 이름 옮겨 적기 아님).
- **한글 글꼴 M갈무리·갈무리(두 가지)** — 대사는 MGalmuri12 로 12px 그대로 직출력(엔진의 16→12 압축 건너뜀), 메뉴는 8px(MGalmuri8·Galmuri7). 대사창 화자 이름은 영문 대문자 유지(DRACULA 식). 쓰인 곳·출처·라이선스는 아래 「글꼴」 절.
- **Dub 선택 = PSP(기본) · SATURN · PS1 세 칸, 모두 일본어 음성** — 영어 음성 칸은 없음. PSP 칸에는 PSP 전용 대사(일본어 PSP 본)가 별도로 연결됨.
- **PS1 칸 일본어 음성 = 일본 PS1 v1.2(SLPM-86023) 원판에서** — 그래서 재료로 일본 PS1 디스크가 하나 더 필요합니다.
- **새턴 배경음악 7곡은 얼티밋 원판에 든 같은 곡을 그대로 사용**(재인코드 안 함).
- **조작키**: ○ 결정 · ✕ 취소(일본판식). 리히터·마리아 일시정지 메뉴도 같은 조작입니다.
- **컷신 자막 타이밍**: 자막 표시 길이를 음성 길이에 맞췄습니다.
- **타이틀·로딩 화면**: 한글 로고와 버전 줄이 들어간 타이틀, 한글 로고의 Now Loading 화면, 오프닝 「1792년 트란실바니아 지방」 자막을 넣었습니다.
- **워프 지도** — 도서카드와 워프 방에서 지도를 열어 갈 곳을 고릅니다. 새 화면을 만들지 않고 원판의 지도 화면을 그대로 씁니다.

**출처**
- [W1] Wikipedia, *Castlevania: Symphony of the Night* — Versions and re-releases (2026-11-18 열람) https://en.wikipedia.org/wiki/Castlevania:_Symphony_of_the_Night
- [U1] renanbianchi/sotn-ultimate README (태그 v1.4) https://github.com/renanbianchi/sotn-ultimate
- [U2] 같은 저장소 개발자 노트(포크 기준 커밋·라이선스)
- [U3] 같은 저장소 Releases 페이지 v1.6 (2026-12-26 열람) · v1.5 · v1.4 · v1.3 (2026-11-23 열람; 페이지에는 연도 없이 「21 Nov」 「08 Nov」 「03 Nov」 만 표시, 연도는 2026 으로 적음) https://github.com/renanbianchi/sotn-ultimate/releases
- [T1] The Cutting Room Floor, *Castlevania: Symphony of the Night (PlayStation)* — Japanese revisions · Japanese vs. North American (2026-11-19 열람) https://www.tcrf.net/Castlevania:_Symphony_of_the_Night_(PlayStation)
- [C1] Castlevania Wiki, *Castlevania: Symphony of the Night* — Japanese voice cast · playable characters (2026-11-19 열람) https://castlevania.fandom.com/wiki/Castlevania:_Symphony_of_the_Night

## 글꼴

이 한글판의 한글·영문·숫자 글리프는 **네 글꼴**로 만들었습니다 — 글자 칸(대사·메뉴 등)은 M갈무리·갈무리, **그림으로 구운 지역 이름 카드의 한글은 코트라 손글씨체**, 타이틀 아래 두 줄은 성곡체입니다(이 저장소의 빌드 스크립트·변환 도구와 그림 파일 기준 — 다른 글꼴 시험분은 들어 있지 않습니다).

| 쓰인 곳 | 글꼴 · 크기 | 방식 |
|---|---|---|
| 컷신 대사의 한글·영문·숫자·문장부호, 화자 이름표, 파일 선택 저장 이름, 저장실 문구, 팝업, 손 칸 머리글, 상태·장비 화면의 큰 한글 라벨(12×16) | **MGalmuri12** (M갈무리 12px) | 12×15 셀 958개를 1비트로 구워 넣음(블록 `ko_glyph_block_mgalmuri12_v14h`). 대사는 엔진의 16→12 압축을 건너뛰고 12px 그대로 직출력 |
| 장비 이름과 메뉴 8px 판(422셀) | **MGalmuri8** 셀(M갈무리 8px) — 그 판에 없는 글자는 **Galmuri7** 8px | 8×8 셀, 1:1 |
| 메뉴의 영문·숫자·기호 8×8 시트 | **Galmuri7** 8px (mono) | 원판 시트를 다시 구움(셀 위치·8px 폭 그대로) |
| 지역 이름 카드(뒤집힌 성 포함) · 엘리베이터 문구 등 **그림 속 한글**(원판 영문 카드 아래 한글 한 줄) | **코트라 손글씨체** (KOTRA) | 글자 모양을 그림으로 구움(16px 안팎, 가로 1px 굵게, 원판 카드 영역 안에 맞춤) — 글꼴 칸(셀)이 아니라 그림 파일 `ko_data/cards/*.png` |
| 타이틀 화면 아래 두 줄(버전 표기·제작자 표기) | **성곡체**(성곡 세리프) — 국민대학교 | 글자 모양을 타이틀 그림에 구움(12px). 글꼴 파일은 저장소·배포물에 넣지 않음(CC BY-ND, 로고·크레딧 사용) |

| 글꼴 | 제작 | 출처 | 라이선스 |
|---|---|---|---|
| M갈무리 (MGalmuri) | Monad ABXY — 갈무리를 수정한 파생 글꼴 | https://github.com/MonadABXY/mgalmuri-font | SIL OFL 1.1 · Copyright (c) 2026 Monad ABXY · Copyright (c) 2019-2025 Lee Minseo (quiple) |
| 갈무리 (Galmuri) v2.40.4 | 이민서 (Lee Minseo, quiple) | https://github.com/quiple/galmuri | SIL OFL 1.1 · Copyright (c) 2019-2025 Lee Minseo (quiple@quiple.dev) |
| 코트라 손글씨체 (KOTRA 손글씨) | KOTRA(대한무역투자진흥공사) 배포 서체 | KOTRA 공식 배포 | 이용 조건은 KOTRA 안내를 따름(원문 확인 중) |

- 글꼴 파일(TTF) 자체는 이 저장소·웹 패처에 넣지 않았고, 글리프를 도트로 구운 결과만 한글판 이미지에 들어갑니다.
- 라이선스 원문은 저장소 `licenses/fonts/` 에 둡니다: `MGalmuri-OFL.txt`, `Galmuri-OFL.txt`. 글꼴 파일을 함께 배포하게 되면 그 꾸러미에도 같은 원문을 넣어야 합니다. 코트라 손글씨체는 글꼴 파일을 저장소에 두지 않으며(글자 모양만 그림에 들어 있음), 이용 조건 원문은 확인되는 대로 같은 곳에 적습니다.

## 저장소 구성

[폴더 안내](폴더안내.md) 참조. 상류(sotn-decomp 얼티밋) 소스 트리 구조를 그대로 두고, 한글화 데이터(`ko_data/`)·조립 도구(`ko_patcher/`)·웹 패처 게시본(`docs/`)을 더했습니다.

## 한글화 흐름

```
[제작자] 소스 빌드: src/ + mods/sotn-ultimate/ + ko_data/ ─► 한글 이미지
                                   │  ko_patcher/assemble/gen_v4.py (재료 대비 델타 생성)
                                   ▼
[사용자] 재료 3개 ─► 웹 패처 (docs/index.html): 재료 검사 → 조립 → 델타 적용 → 지문 확인
                                   ▼
                      SOTN_Ultimate_v1.6_KR_v0.9.6a.cue / .bin
```

상세는 `BUILD.md`(제작·검증)와 `ko_patcher/web/README.md`(웹 패처)를 보세요.

## 요구 환경

- 크롬·엣지 최신판 (브라우저 임시 저장소 OPFS 사용)
- 디스크 여유 약 4GB (재료 약 1.2GB + 브라우저 임시 작업 사본 약 1.4GB + 저장본 0.7GB) — 재료와 저장 위치는 로컬 디스크 권장
- 별도 설치 없음 — 외부 라이브러리 없이 자체 구현(SHA-1·Adler-32·VCDIFF 디코더)

## 번역 수정 방법 (번역가용)

번역 오류는 이슈의 「번역 오류」 양식(화면 · 원문 · 현재 번역 · 제안)으로 알려 주세요. 번역 데이터를 직접 고쳐 PR 을 보내는 방법은 첫 공개 이후 이 절에 추가합니다.

## 저작권 / 라이선스

- 원작·얼티밋 모드의 저작권은 각 권리자에게 있습니다. ROM·그래픽·음성 원본은 포함하지 않습니다.
- 이 저장소 전체(도구·스크립트·번역 데이터)는 **GNU AGPL-3.0-or-later** 하나로 배포합니다(Ultimate 모드의 AGPL 을 승계). 전문은 `LICENSE` 파일을 보세요.
- 웹 패처는 외부 라이브러리를 쓰지 않습니다(자체 코드, AGPL-3.0-or-later). 델타 파일은 표준 VCDIFF(RFC 3284) 형식이며 xdelta 3.2.2(Apache-2.0)로 만들었습니다 — xdelta 코드는 웹 패처에 들어 있지 않습니다.
- 한글 글꼴 **M갈무리**(Monad ABXY, 갈무리 수정판)와 **갈무리**(이민서 quiple)는 SIL OFL 1.1 입니다. 자세한 내용은 위 「글꼴」 절.

---

# SOTN Ultimate (PS1 Version)

A mod of *Castlevania: Symphony of the Night* for the PlayStation that brings
the Sega Saturn version's exclusive content and the PSP *Dracula X Chronicles*
additions to the PS1, on one CD. **This repository contains no game data**:
players build the game from their own discs with the builder page on the
[Releases](https://github.com/renanbianchi/sotn-ultimate/releases) page.

The mod lives in [`mods/sotn-ultimate`](mods/sotn-ultimate); its
[README](mods/sotn-ultimate/README.md) covers the discs it takes, building
from source, the tests, how it sits on top of sotn-decomp (the developer
notes), the licence and the credits.

---

# About sotn-decomp (upstream)

The text below is sotn-decomp's own README.

# Castlevania: Symphony of the Night Decompilation

A work-in-progress decompilation of Castlevania Symphony of the Night for Sony PlayStation 1, Sony PlayStation Portable and Sega Saturn. It aims to recreate the source code from the existing binaries using static and/or dynamic analysis. The code compiles byte-for-byte to the same binaries of the game, effectively being a matching decompilation.

It currently supports the following versions of the game:

* `us` the reference build with the serial number SLUS-00067
* `hd` an unreleased PS1 Japanese build found in Castlevania: Dracula X Chronicles game data
* `pspeu` European build from Castlevania: Dracula X Chronicles
* `saturn` the port created by an external development team

This repo does not include any assets or assembly code necessary for compiling the binaries. A prior copy of the game is required to extract the required assets.

## Useful links

* [Build guide](https://github.com/Xeeynamo/sotn-decomp/wiki/Build)
* [Decompilation guide](https://github.com/Xeeynamo/sotn-decomp/wiki/Decompilation)
* [Progress report](https://sotn.xee.dev/)
* [decomp.dev progress](https://decomp.dev/Xeeynamo/sotn-decomp)

Decompiling a game is a mastodontic task. If you have some basic programming skills, please join us in this journey. Any contribution will be very appreciated!

[![Join to our Discord server](https://discord.com/api/guilds/1079389589950705684/widget.png?style=banner2)](https://sotn-discord.xee.dev/)

## Special thanks

This project is possible thanks to the hard work of tools provided by the Decompilation community:

* [mips2c](https://github.com/matt-kempster/m2c) from @matt-kempster to decompile MIPS assembly into C. This has proven to be more accurate than Hexrays IDA and Ghidra.
* [splat](https://github.com/ethteck/splat) from @ethteck to disassemble code and extract data with a symbol map. This tool provides the fundamentals of the SOTN decomp.
* [asm-differ](https://github.com/simonlindholm/asm-differ) from @simonlindholm to know how the decompiled code compares to the original binary.
* [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) from @simonlindholm to pick different versions of the same code that better matches the original binary.
* [maspsx](https://github.com/mkst/maspsx) by @mkst to replicate the customized assembler used in the official PSX SDK.
* [decomp.me](https://github.com/decompme/decomp.me/) by @ethteck, @nanaian and @mkst to provide a collaborative decompilation site to share and contribute to work-in-progress decompiled functions.
* [frogress](https://github.com/decompals/frogress) by @ethteck to store and retrieve progression data.
* [esa-new](https://github.com/mkst/esa-new) by @mkst as an inspiration on how to set-up a PS1 decompilation project.
* [oot](https://github.com/zeldaret/oot) as an inspiration of what it is possible to achieve with a complete decompiled video game.
