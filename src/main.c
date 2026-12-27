/* N: four parts in the manner of M (Intelligent Music, 1987), played through PRISM's engines. N is M one letter
 * on, and N for Note. Made with foma.
 *
 * Each part has a pattern: up to 32 steps of a note or a chord (REC, then the keys; SEL a rest). It plays them in
 * its ORDER (SEQ REV PEND RAND URN DRNK SHUF), each with the chance DENSITY, moved by TRANS, at its TIME (1/4..1/32);
 * and three cycles, each 1..16 steps long and each of its own length, so they drift against each other and the
 * pattern: DUR (1..5 times the time base to the next note), ART (how long it sounds: 15 % .. legato), ACC (how
 * loud); or, in place of any of them, one of OSC's four knobs, a note at a time. And each is a Markov chain of two states, its own steps and a figure of n even hits in m beats (TUPLET;
 * MKV in the code): the other parts keep the beat.
 *   VAR (HOME)    the main screen: PTRN DENS ORDER TRANS TUPL of the four parts together, six cells each (a..f), X-Y, SNAP 1-6.
 *                 The keys (KEY_DO): a black one picks the row, white G A B C D E its cell a..f (SEL + key keeps what is on now in it;
 *                 one held 0.3 s, then others: a route); > on, || rests, ? by lot, the row's (SEL: all five); F G A B on the left the
 *                 mutes (a part plays on unheard, and sends no notes), on the right SNAP 1-6 (SEL stores), TAP (the tempo), TOP (all
 *                 from their first steps at the next bar), UNDO (before the last snapshot). KNOB1..4 the row's number of part 1..4,
 *                 at once and into the cell that is on (PTRN: the level, 100 as it is; TUPL: CHANCE, with SEL RATIO); SELECT X,
 *                 ALGORITHM Y (on every page but the sound's). PTRN's cells are the parts' patterns: 516 notes (a rest counts as
 *                 one) for all six in a memory. SAVE keeps the levels, not the mutes
 *   (a page's button again: the tab's next page; SEL + it: the one before)
 *   VAR MOVES (HOME x2) how the rows go by themselves: ROW, its WAY (SEQ PEND ROUTE RAND) EVERY (bars) and CHANCE
 *                 (that it moves when they are over; else it stays for as many again); SEL + KNOB4: TAKE
 *   CH (HOME x3)  the four parts' steps; ORDER DENSITY TRANS TIME of the part on the panel; the keys play it
 *                 (OSC, SELECT to DRUMS: a kit, a drum on each of the 12 keys of every octave; TRANS tunes it)
 *   CYC (SEQ)     its three cycles: CYCLE STEP LEVEL LENGTH; SEL + CYCLE (or SEL + the cycle's key): what it moves, DUR ART ACC or OSC's KNOB1..4
 *                 (-3..+3 about the knob). The keys: white the step 1..16 (SEL: the cycle ends there), F# G# A# the cycle, C# D# the level
 *                 down and up, the last black one held: without the cycles
 *   PAT (SEQ x2)  its pattern, as a piano roll: SCROLL STEP NOTE LENGTH; the keys: the step's note, or chord, then the
 *                 next step; SEL alone a rest. SEL + SELECT: the group a..f to see and edit, heard or not; PAT and TOOLS stay on it, and on the
 *                 one they were opened at, whatever plays, until both are left. SEL + the keys C D E F G A: copies it into group a..f
 *                 (one that is not there yet: all four parts')
 *   TOOLS (SEQ x3) the whole pattern: ROTATE PITCH SPREAD REVERSE; the keys F G A B copy it into
 *                 part 1..4, C puts a rest in at the frame (OCT moves it), D takes the step out,
 *                 E empties the pattern (SEL: the four parts'; it asks)
 *   OSC (EDIT)    its sound; VOICE (EDIT x2) INVERT WIDTH GLIDE DRIVE; its matrix (EDIT x3); ENV LFO as PRISM
 *   COND (ARP)    conducting: X and Y (SELECT, ALGORITHM, or CC 16 / 17) and AUTO, which moves them by itself in a box: RANGE X Y EVERY
 *                 AUTO; while it goes SELECT and ALGORITHM move the box
 *   MAP (ARP x2)  how far X and Y each move a part's DENSITY TRANS ACC ART TIME TUPL,
 *                 and two of OSC's knobs (SEL + PARAM: which): CH PARAM X AMT Y AMT; in the middle they change nothing
 *   GLOBAL (GLO)  TEMPO SYNC SWING (50..75 %, all four parts; the memory's; SEL + it: the memory goes at TEMPO x1 or x2, and the screen says so) and the OUTPUT: LINE for audio gear, MOD for a modular rig (+12 dB, limited)
 *   TEMPO RANGE (GLO x2) the tempo goes between LOW and HIGH, TEMPO between them: BY OFF, COND's X -X
 *                 Y -Y, or WALK: by itself, every EVERY to another place near. Each memory its own; SYNC INT only
 *   TUPLET (SEQ x4) CH, RATIO (3:2 = 3 hits in 2 beats ..), CHANCE to go into it, STAY to go on with it; the keys
 *                 F G A B: a figure in part 1..4 at the next place for one, on and on while held (or CC 23..26)
 *   SNAP (ARP x3) 16 snapshots on the white keys: a key recalls, SHIFT + key stores. RECALL (now, or at the next bar; for every memory), and
 *                 how they go by themselves while it plays: WAY (SEQ REV PEND RAND) EVERY (bars) LAST (from 1 to which), the memory's own;
 *                 one called by hand, UNDO: on from there. The black keys, where VAR has them: > on, || rests, ? by lot
 *   KEYS (FX held; FX tapped: it stays, until FX again or a page) VAR's keys and knobs, with their names, over any page. They
 *                 are there without FX on COND MAP GLOBAL TEMPO RANGE and VAR MOVES too
 *   CH, playing   the keys move the part on the panel, from C4, until it stops (not the drums)
 *   SHIFT + OCT   the part on the panel (1..4); OCT alone: the keyboard's octave for it (what it plays and writes, not the pattern; not the drums)
 *   SEL + PRESETS  TEMPO, on every page (also GLOBAL's KNOB1, and TAP); every header has the tempo: green while TEMPO RANGE moves it
 *   PLAY          start / stop     REC  record its pattern (the old one stays until the first note; SEL, let go with
 *                 nothing else touched, a rest); SHIFT + REC: empty it (it asks)
 *   MIDI out      part n on channel n
 *
 * The chip has no FPU: everything here is integers (Q15 levels, 32-bit phases). */
#include "fm1.h"

/* ================================================================ data */

enum { E_WAVE, E_SUPER, E_VA, E_FM, E_ADD, E_CHIP, E_CHIPARP, E_DRUM, E_COUNT };
static const char *const ENAME[E_COUNT] = {"WAVE", "SUPER", "VA", "FM", "ADD", "CHIP", "CHIPARP", "DRUMS"};
/* the parts' colours, on every page: 1 blue, 2 orange, 3 violet, 4 pink (red is for REC and MOD) */
static const uint16_t CHCOL[4] = {RGB(90, 200, 255), RGB(255, 170, 60), RGB(190, 150, 255), RGB(255, 110, 190)};
static const uint16_t CHLIT[4] = {RGB(215, 244, 255), RGB(255, 232, 190), RGB(238, 228, 255), RGB(255, 215, 238)}; /* it sounds */
static const uint16_t CHDRK[4] = {RGB(24, 84, 112), RGB(116, 70, 14), RGB(78, 56, 118), RGB(116, 36, 82)};
#define COL_REC RGB(255, 70, 60)
#define COL_GO RGB(130, 255, 140)
static const char *const ELABEL[E_COUNT][2] = {{"MORPH", "WARP"},   {"DETUNE", "MIX"}, {"PWM", "DETUNE"}, {"INDEX", "RATIO"},
                                               {"BRIGHT", "ODD"},   {"WAVE", "COLOR"}, {"WAVE", "COLOR"},
                                               {"TUNE", "DECAY"}};
static int is_chip(int e) { return e == E_CHIP || e == E_CHIPARP; }

/* ---- DRUMS: a drum on each note of the octave, near where General MIDI has them from C2 (36) up */
enum { K_BD, K_RS, K_SD, K_CP, K_MA, K_LT, K_CH, K_MT, K_CB, K_HT, K_OH, K_CY, KIT };
static const char *const KNAME[KIT] = {"BD", "RS", "SD", "CP", "MA", "LT", "HH", "MT", "CB", "HT", "OH", "CY"};

/* ---- CHIP: an 8-bit chip voice in the manner of the C64's sound chip. TIMBRE picks the waveform; COLOR is the
 * pulse width, the crush (fewer bits, a lower rate) or the partner's ratio (RING, SYNC), as the waveform takes */
enum { C_TRI, C_SAW, C_PULSE, C_NOISE, C_TRISAW, C_SAWPUL, C_RING, C_SYNC, C_COUNT };
static const char *const CNAME[C_COUNT] = {"TRI", "SAW", "PULSE", "NOISE", "TRI&SAW", "SAW&PUL", "RING", "SYNC"};
static const char *const CCOLOR[C_COUNT] = {"CRUSH", "CRUSH", "WIDTH", "CRUSH", "CRUSH", "WIDTH", "RATIO", "RATIO"};
static int chip_mode(int v) { return v * C_COUNT >> 7; }
#define CHIP_ARP_FRAMES 882 /* CHIPARP: a chord note each 1/50 s, as the old games did */

typedef struct {
  const char *name;
  uint8_t n;
  int8_t iv[4];
} chord_t;
/* the last "chord", POLY, is not one: a voice a key (4 voices), each with its own envelope and filter */
#define CHORD_COUNT 17
#define CH_POLY 16
static const chord_t CHORDS[CHORD_COUNT] = {
    {"UNISON", 1, {0}},          {"OCTAVE", 2, {0, 12}},        {"FIFTH", 2, {0, 7}},          {"POWER", 3, {0, 7, 12}},
    {"MAJOR", 3, {0, 4, 7}},     {"MINOR", 3, {0, 3, 7}},       {"SUS2", 3, {0, 2, 7}},        {"SUS4", 3, {0, 5, 7}},
    {"MAJ7", 4, {0, 4, 7, 11}},  {"MIN7", 4, {0, 3, 7, 10}},    {"DOM7", 4, {0, 4, 7, 10}},    {"MIN9", 4, {0, 3, 10, 14}},
    {"ADD9", 4, {0, 4, 7, 14}},  {"DIM", 3, {0, 3, 6}},         {"AUG", 3, {0, 4, 8}},         {"QUARTAL", 4, {0, 5, 10, 15}},
    {"POLY", 1, {0}},
};

/* PG_COUNT: the sound's pages of 4 values; then the matrix, and the arpeggiator and sequencer (kept apart from
 * the presets) */
enum { PG_MAIN, PG_ENV, PG_LFO, PG_GLO, PG_LFO2, PG_COUNT, PG_MTX = PG_COUNT, PG_ARP, PG_SEQ, PG_MKV, PG_CYC, PG_COND, PG_SNAP, PG_PAT, PG_VAR, PG_MOVE, PG_KEYS, PG_TOOLS, PG_MAP, PG_RANGE, NPAGES };
static const char *const PGLONG[NPAGES] = {"OSC", "ENV", "LFO", "VOICE", "LFO2", "MTX", "GLOBAL", "CH", "TUPLET", "CYC", "COND", "SNAP", "PAT", "VAR", "VAR MOVES", "KEYS", "TOOLS", "MAP", "TEMPO"};
static const uint8_t PGBTN[NPAGES] = {BTN_EDIT, BTN_ENV, BTN_LFO, BTN_EDIT, BTN_LFO, BTN_EDIT, BTN_GLO, BTN_HOME, BTN_SEQ, BTN_SEQ, BTN_ARP, BTN_ARP, BTN_SEQ, BTN_HOME, BTN_HOME, BTN_FX, BTN_SEQ, BTN_ARP, BTN_GLO};
/* the buttons' pages: LFO2 is the LFO's second page (LFO again) */
#define TABS 7
static const uint8_t TAB_PAGE[TABS] = {PG_VAR, PG_MAIN, PG_ENV, PG_LFO, PG_ARP, PG_COND, PG_CYC};
/* PG_VAR is the main screen (HOME); PG_SEQ, Pascal's page, CH (HOME again); PG_ARP the clock's, now GLOBAL; PG_GLO (its place in patch_t) is VOICE */
#define PG_PAS PG_SEQ
#define PG_CLK PG_ARP
/* a tab's pages, in order: its button again goes to the next, with SEL to the one before, and round */
#define PG_NONE 255
#define GROUP 4
static const uint8_t TAB_GROUP[TABS][GROUP] = {{PG_VAR, PG_MOVE, PG_PAS, PG_NONE}, {PG_MAIN, PG_GLO, PG_MTX, PG_NONE}, {PG_ENV, PG_NONE, PG_NONE, PG_NONE},
                                              {PG_LFO, PG_LFO2, PG_NONE, PG_NONE}, {PG_CLK, PG_RANGE, PG_NONE, PG_NONE}, {PG_COND, PG_MAP, PG_SNAP, PG_NONE},
                                              {PG_CYC, PG_PAT, PG_TOOLS, PG_MKV}};
static int pat_pg(int pg) { return pg == PG_PAT || pg == PG_TOOLS; }
static int tab_len(int t) {
  int n = 0;
  while (n < GROUP && TAB_GROUP[t][n] != PG_NONE) {
    n++;
  }
  return n;
}
static int tab_at(int t, int pg) { /* which of tab t's pages pg is; -1 none */
  for (int i = 0; i < GROUP; i++) {
    if (TAB_GROUP[t][i] == pg) {
      return i;
    }
  }
  return -1;
}

/* ---- the LFO's shapes */
enum { L_SINE, L_TRI, L_SAWUP, L_SAWDN, L_SQUARE, L_SH, L_SMOOTH, L_COUNT };
static const char *const LNAME[L_COUNT] = {"SINE", "TRI", "SAW+", "SAW-", "SQUARE", "S&H", "SMOOTH"};
static int lfo_shape(int v) { return v * L_COUNT >> 7; }

/* ---- the arpeggiator and the sequencer */
enum { A_UP, A_DOWN, A_UPDN, A_RAND, A_ORDER, A_COUNT };
#define RATES 6
static const uint8_t RATE_TICKS[RATES] = {24, 12, 8, 6, 4, 3}; /* MIDI clock ticks a step: 24 a beat */
static const char *const RATE_S[RATES] = {"1/4", "1/8", "1/8T", "1/16", "16T", "1/32"};
#define STEPS 16
static const char *const NOTE_S[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static int arp_mode(int v) { return v * A_COUNT >> 7; }
static int arp_rate(int v) { return v * RATES >> 7; }
static int arp_oct(int v) { return (v >> 5) + 1; }
/* TEMPO in the store: 0..127 as N 0.1 .. 0.12 had it, 40..240 BPM with gaps; from 128 on the 73 BPM those leave out */
#define TEMPOS (128 + 73)
static const uint8_t TEMPO_GAP[TEMPOS - 128] = {
    42, 45, 48, 50, 53, 56, 59, 61, 64, 67, 70, 72, 75, 78, 81, 83, 86, 89, 92,
    94, 97, 100, 103, 105, 108, 111, 113, 116, 119, 122, 124, 127, 130, 133, 135, 138, 141, 144,
    146, 149, 152, 155, 157, 160, 163, 166, 168, 171, 174, 176, 179, 182, 185, 187, 190, 193, 196,
    198, 201, 204, 207, 209, 212, 215, 218, 220, 223, 226, 229, 231, 234, 237, 239};
static int seq_bpm(int v) { return v < 128 ? 40 + v * 200 / 127 : TEMPO_GAP[v < TEMPOS ? v - 128 : 0]; }
static int bpm_val(int bpm) { /* and back */
  int v = 0;
  while (v < TEMPOS - 1 && seq_bpm(v) != bpm) {
    v++;
  }
  return v;
}
static int seq_len(int v) { return 1 + v * (STEPS - 1) / 127; }
static int len_val(int n) { return ((n - 1) * 127 + STEPS - 2) / (STEPS - 1); } /* the knob value for n steps */
static int gate_q8(int v) { return 13 + v * 243 / 127; } /* 5 % .. 100 % (100 %: to the next step) */

/* ---- the parts' order, and the cycles' levels */
enum { O_SEQ, O_REV, O_PEND, O_RAND, O_URN, O_DRNK, O_SHUF, O_COUNT };
static const char *const ONAME[O_COUNT] = {"SEQ", "REV", "PEND", "RAND", "URN", "DRNK", "SHUF"};
/* 0..126: one of the first six, as it always was; 127: SHUF */
static int m_order(int v) { return v == 127 ? O_SHUF : v * O_SHUF >> 7; }
static int ord_val(int o) { return o == O_SHUF ? 127 : (2 * o + 1) * 64 / O_SHUF; }
static int m_dens(int v) { return v * 100 / 127; }            /* % */
static int m_trans(int v) { return v < 40 ? -24 : v > 88 ? 24 : v - 64; } /* semitones, 64: none */
#define PSTEPS 32 /* a pattern: up to 32 steps */
#define CYCN 16   /* a cycle: up to 16 */
enum { C_DUR, C_ART, C_ACC };
/* a cycle's level: 0..4, or one of them by lot each time; ACC's also a rest. (3 bits in the store: 7 is free) */
#define LV_LOT 5
#define LV_REST 6
/* what a cycle moves ("to"): C_DUR C_ART C_ACC, or from C_TONE OSC's KNOB1..4: there a level is 0..6 for -3..+3 about the knob's own place, 7 one of
 * them by lot */
#define C_TONE 3
#define C_TO 7
#define TONE_LOT 7
#define TONE_MID 3
#define TONE_STEP 18 /* a level, of the knob's 0..127 */
static int lv_max(int to) { return to >= C_TONE ? TONE_LOT : to == C_ACC ? LV_REST : LV_LOT; }
static int lv_ok(int to, int v) { return v <= lv_max(to) ? v : v % 5; }
static int lv_lot(int to) { return to >= C_TONE ? TONE_LOT : LV_LOT; }
static const char *const CYNAME[3] = {"DUR", "ART", "ACC"};
static const uint16_t ART_Q8[5] = {38, 90, 141, 205, 256}; /* 15 35 55 80 % and legato */
static const uint8_t ACC_V[5] = {40, 64, 88, 108, 127};
enum { SY_INT, SY_EXT, SY_NOTE, SY_COUNT };
static const char *const SYNAME[SY_COUNT] = {"INT", "EXT", "NOTE"};
static int clk_sync(int v) { return v * SY_COUNT >> 7; }
static const char *const CL[4] = {"TEMPO", "SYNC", "SWING", "OUTPUT"};
/* ---- MKV: a figure is n even hits in m beats, inside a bar */
#define MK_MIX 7 /* RATIO: another of them each time */
static const uint8_t MK_N[MK_MIX] = {3, 3, 3, 4, 5, 5, 7};
static const uint8_t MK_M[MK_MIX] = {2, 1, 4, 3, 2, 4, 4};
static const char *const MK_S[MK_MIX + 1] = {"3:2", "3:1", "3:4", "4:3", "5:2", "5:4", "7:4", "MIX"};
static const uint8_t MK_MIXED[8] = {0, 0, 0, 1, 3, 4, 5, 6}; /* what MIX draws from */
#define MK_LV 31                                            /* CHANCE and STAY: 0..31 for 0..100 % */
typedef struct {
  uint8_t ratio, chance, stay;
} mk_t;
static int mk_pct(int v) { return v * 100 / MK_LV; }
/* kept in the bits the octave (0..7) and the cycles' lengths (1..16) leave, in a memory and in a snapshot: 0 in one
 * from before N 0.3, which is CHANCE 0 */
static void mk_pack(uint8_t *oct, uint8_t *clen, const mk_t *K) {
  *oct = (uint8_t)((*oct & 7) | K->chance << 3);
  clen[0] = (uint8_t)((clen[0] & 31) | K->ratio << 5);
  clen[1] = (uint8_t)((clen[1] & 31) | (K->stay >> 2) << 5);
  clen[2] = (uint8_t)((clen[2] & 31) | (K->stay & 3) << 5);
}
static mk_t mk_unpack(const uint8_t *oct, const uint8_t *clen) {
  mk_t K = {(uint8_t)(clen[0] >> 5), (uint8_t)(*oct >> 3), (uint8_t)((clen[1] >> 5) << 2 | (clen[2] >> 5 & 3))};
  return K;
}
static const uint8_t MK_KEY[4] = {0, 2, 4, 6}; /* on the MKV page F G A B: a figure in part 1..4 */
#define CC_MKV 23                              /* MIDI CC 23..26: the same, 64 and up a key held */

static const char *const PL[4] = {"ORDER", "DENSITY", "TRANS", "TIME"};
#define PAS_RST_NOTE 24 /* C1: MIDI RST, every part from the start */
typedef struct { /* a pattern */
  uint8_t note[PSTEPS][4]; /* each step a note or a chord (MIDI notes, 0 none); all 0: a rest */
  uint8_t len;             /* the steps recorded, 0..32 */
} pat_t;
typedef struct {
  uint8_t k[4];         /* ORDER DENSITY TRANS, 0..127; and the level ^ LEVEL0 */
  uint8_t cyc[3][CYCN]; /* a level each step (LV_*) */
  uint8_t to[3];        /* what each moves; DUR ART ACC each by one at most */
  uint8_t flat[3];      /* DUR ART ACC while no cycle moves it: its level */
  uint8_t clen[3];      /* their lengths, 1..16 */
  uint8_t oct;          /* 0..7: 4 the pattern as written, else octaves up or down: only by a snapshot of before N 0.19 */
  uint8_t rate;         /* TIME: 1/4 .. 1/32, 0..127 */
} pas_t;
#define TRACKS 4
#define LEVEL0 100 /* MIX: the level that changes nothing */

/* ---- COND: X and Y move these of each part, each by its own amounts (64 none, 1..127 = -63..+63) */
enum { V_DENS, V_TRANS, V_ACC, V_ART, V_TIME, V_COUNT, V_MKV = V_COUNT, V_ALL }; /* (MKV: CHANCE; kept apart) */
static const char *const VNAME[V_ALL] = {"DENS", "TRANS", "ACC", "ART", "TIME", "TUPL"};
typedef struct {
  uint8_t a[TRACKS][V_COUNT][2]; /* part, variable, X or Y */
} cond_t;
#define CC_COND_X 16 /* MIDI CC 16: X; 17: Y */

/* ---- SNAP: how the four parts are played (not their notes, sounds or cycle levels), and where X and Y are */
#define SNAPS 16
/* ---- VAR: rows of six cells; a cell is that number of all four parts (PTRN: their patterns, grp[]) */
enum { R_DENS, R_ORDER, R_TRANS, R_TUPL, R_PTRN, VROWS };
/* from the top of the screen: */
static const uint8_t ROW_LIST[] = {R_PTRN, R_DENS, R_ORDER, R_TRANS, R_TUPL};
#define ROW_N ((int)sizeof ROW_LIST)
#define PTRN_START 1 /* a pattern group comes in 1: at its first step, 0: where the one before was */
#define SNAP_PTRN 1  /* a snapshot 1: brings its pattern group, 0: leaves the one on */
#define VCELLS 6
enum { W_SEQ, W_PEND, W_ROUTE, W_RAND, W_COUNT };
enum { TK_NOW, TK_BEAT, TK_BAR, TK_COUNT };
static const char *const VRNAME[VROWS] = {"DENS", "ORDER", "TRANS", "TUPL", "PTRN"};
static const char *const WNAME[W_COUNT] = {"SEQ", "PEND", "ROUTE", "RAND"};
static const char *const TKNAME[TK_COUNT] = {"NOW", "BEAT", "BAR"};
#define EVERYS 5
static const uint8_t EVERY[EVERYS] = {0, 1, 2, 4, 8}; /* bars */
typedef struct {
  uint8_t cell[VROWS][VCELLS][TRACKS]; /* DENS, TRANS: the knob's 0..127; ORDER: O_*; TUPL: ratio << 5 | chance;
                                        * PTRN: nothing here */
  uint8_t there[VROWS];                /* bit c: cell c is kept */
  uint8_t route[VROWS][VCELLS], rlen[VROWS];
  uint8_t way[VROWS], every[VROWS]; /* W_*; which of EVERY */
  uint8_t take;                     /* TK_* */
  uint8_t chance[VROWS];            /* 0..MK_LV: that the row moves when its time has come */
  uint8_t ptrn;                     /* in a memory only: PTRN's cell on, 1..6 */
} var_t;
#define ROW_BITS (VCELLS + VCELLS * 3 + 3 + 2 + 3)
#define VAR_BITS (VCELLS * TRACKS * (7 + 3 + 7 + 8) + 4 * ROW_BITS + 2)
#define VAR_BYTES ((VAR_BITS + 7) / 8)
#define VAR2_BITS (ROW_BITS + VCELLS * TRACKS * 7 + ROW_BITS + 3 + TRACKS * 7) /* PTRN; the cell on; and what VEL had up to N 0.10: a
                                                                                   * row and a number a part (VEL_WAS) */
#define VEL_WAS 100 /* VEL: ACC as it is. (0.10 reads it) */
#define VAR2_BYTES ((VAR2_BITS + 7) / 8)
/* ---- SNAP by itself */
enum { SA_SEQ, SA_REV, SA_PEND, SA_RAND, SA_COUNT };
static const char *const SANAME[SA_COUNT] = {"SEQ", "REV", "PEND", "RAND"};
#define SA_LAST 6 /* LAST, as a memory begins */
#define SHOWS 8   /* (N 0.9 .. 0.26's SHOW: its place in the store) */
/* ---- COND's AUTO: every so often X and Y go a little way, inside a box: RANGE each way from its middle */
#define AEVERYS 6
static const uint8_t AEVERY[AEVERYS] = {1, 2, 4, 8, 16, 32}; /* beats */
static const char *const AENAME[AEVERYS] = {"1BEAT", "2BEAT", "1BAR", "2BAR", "4BAR", "8BAR"};
/* ---- TEMPO RANGE: from TEMPO down to LOW and up to HIGH, and what moves it there (BY) */
enum { TB_OFF, TB_X, TB_NX, TB_Y, TB_NY, TB_WALK, TB_COUNT };
static const char *const TBNAME[TB_COUNT] = {"OFF", "X", "-X", "Y", "-Y", "WALK"};
/* ---- SWING: every second step of the time base late, 50 % (0) .. 75 % of the two; one a memory */
#define SWING_MAX 25
#define SNAP_PRG 16 /* MIDI program changes 16..31 (counted from 0): snapshots 1..16 */
typedef struct {
  /* (bit 7 of part 1..3's ORDER: PTRN's cell, 1..6, 0 none: snap_cell(); of their DENSITY: VEL's, up to N 0.10) */
  uint8_t v[TRACKS][8]; /* ORDER DENSITY TRANS TIME, octave, the lengths of DUR ART ACC (and MKV: mk_pack) */
  uint8_t x, y;         /* x: bit 7 set in a snapshot that is there */
} snap_t;
static const uint8_t WHITE_KEY[SNAPS] = {0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26}; /* F3 .. G5 */

/* ---- the modulation matrix: 4 routes, each a source, a destination and an amount (64 = none) */
enum { S_OFF, S_LFO, S_SH, S_ENV, S_VELO, S_KEY, S_MODWH, S_AFTER, S_RAND, S_COUNT };
static const char *const SNAME[S_COUNT] = {"OFF", "LFO", "S&H", "ENV", "VELO", "KEY", "MODWH", "AFTER", "RAND"};
enum { D_TIMBRE, D_COLOR, D_CUTOFF, D_RESO, D_PITCH, D_AMP, D_WIDTH, D_LFORATE, D_COUNT };
static const char *const DNAME[D_COUNT] = {"", "", "CUTOFF", "RESO", "PITCH", "AMP", "WIDTH", "LFORATE"};
#define ROUTES 4
static const char *const PLABEL[PG_COUNT][4] = {{"", "", "CUTOFF", "RESO"},
                                                {"ATTACK", "DECAY", "SUSTAIN", "RELEASE"},
                                                {"RATE", "DEPTH", "TARGET", "ENV>F"},
                                                {"INVERT", "WIDTH", "GLIDE", "DRIVE"},
                                                {"SHAPE", "KEYSYNC", "PHASE", "FADE"}};
enum { T_TIMBRE, T_COLOR, T_CUTOFF, T_PITCH };
static const char *const TNAME[4] = {"TIMB", "COLR", "CUT", "PTCH"};

typedef struct {
  uint8_t engine, chord;
  uint8_t p[PG_COUNT][4];   /* 0..127 each (LFO2: SHAPE KEYSYNC PHASE FADE) */
  uint8_t mtx[ROUTES][3];   /* source, destination, amount (0..127, 64 = none) */
} patch_t;

/* the four 2-bit choices (LFO target, inversion) sit in the middle of their quarter: 16 48 80 112.
 * Matrix amounts: 64 + n, n -64..+63 */
#define R(s, d, n) {s, d, 64 + (n)}
#define NONE R(S_OFF, D_TIMBRE, 0)
static const patch_t FACTORY[8] = {
    /*  engine  chord   HOME{A,B,cut,res}   ENV{a,d,s,r}       LFO{rate,depth,tgt,env>f}  GLO{inv,width,glide,drive}
     *  LFO2{shape,keysync,phase,fade}: shapes SINE 9 TRI 27 SAW+ 45 SAW- 64 SQUARE 82 S&H 100 SMOOTH 118;
     *  keysync FREE 16, KEY 100 */
    /* 1 morphing minor 7th: the envelope sweeps the wavetable, the mod wheel adds more */
    {E_WAVE, 9, {{40, 0, 96, 30}, {20, 70, 90, 70}, {50, 30, 16, 20}, {16, 80, 0, 20}, {27, 16, 0, 0}},
     {R(S_ENV, D_TIMBRE, 40), R(S_MODWH, D_TIMBRE, 30), R(S_KEY, D_CUTOFF, 16), NONE}},
    /* 2 supersaw major: the mod wheel opens the detune, velocity the filter */
    {E_SUPER, 4, {{70, 90, 110, 10}, {10, 60, 110, 60}, {60, 10, 112, 0}, {16, 100, 10, 30}, {9, 100, 0, 70}},
     {R(S_MODWH, D_TIMBRE, 40), R(S_VELO, D_CUTOFF, 20), NONE, NONE}},
    /* 3 VA bass: velocity to the filter and the pulse width */
    {E_VA, 0, {{20, 30, 50, 70}, {0, 50, 40, 30}, {70, 0, 80, 90}, {16, 0, 20, 60}, {27, 16, 0, 0}},
     {R(S_VELO, D_CUTOFF, 30), R(S_ENV, D_TIMBRE, 24), NONE, NONE}},
    /* 4 FM bell: the index falls with the envelope, velocity makes it brighter, high notes are darker */
    {E_FM, 8, {{60, 70, 127, 0}, {0, 90, 30, 90}, {80, 20, 16, 0}, {48, 90, 0, 10}, {9, 16, 0, 0}},
     {R(S_ENV, D_TIMBRE, 48), R(S_VELO, D_TIMBRE, 20), R(S_KEY, D_TIMBRE, -16), NONE}},
    /* 5 additive organ: the mod wheel takes the even harmonics out, after-touch adds brightness */
    {E_ADD, 3, {{60, 0, 127, 0}, {5, 60, 120, 40}, {84, 15, 112, 0}, {16, 60, 0, 25}, {9, 16, 0, 50}},
     {R(S_MODWH, D_COLOR, 63), R(S_AFTER, D_TIMBRE, 30), NONE, NONE}},
    /* 6 warp lead: the envelope sweeps the warp, S&H steps the filter */
    {E_WAVE, 0, {{80, 60, 100, 50}, {0, 60, 100, 30}, {70, 60, 48, 30}, {16, 40, 40, 40}, {100, 100, 0, 0}},
     {R(S_ENV, D_COLOR, 40), R(S_SH, D_CUTOFF, 24), R(S_AFTER, D_PITCH, 5), NONE}},
    /* 7 chip arpeggio: a major chord played the old way, a note each 1/50 s; the LFO sweeps the pulse width,
     * the mod wheel narrows it further */
    {E_CHIPARP, 4, {{40, 30, 127, 0}, {0, 60, 90, 30}, {60, 40, 48, 0}, {16, 50, 0, 20}, {27, 16, 0, 0}},
     {R(S_MODWH, D_COLOR, 40), NONE, NONE, NONE}},
    /* 8 sus2 pad: the LFO moves the stereo width, S&H the detune */
    {E_VA, 6, {{90, 40, 70, 40}, {80, 90, 100, 100}, {30, 40, 16, 30}, {16, 110, 0, 20}, {118, 16, 0, 0}},
     {R(S_LFO, D_WIDTH, -40), R(S_SH, D_COLOR, 30), R(S_ENV, D_CUTOFF, 12), NONE}},
};
/* the factory memories' sounds: the leads, basses and chords of DEMOS */
enum { P_WAVE, P_SAWS, P_GLIDE, P_BELL, P_ORGAN, P_GLASS, P_PULSE, P_SOFT, /* leads */
       P_VABASS, P_SUB, P_FMBASS, P_CHIPB,                                 /* basses */
       P_EP, P_STAB, P_PAD, P_CHARP, P_COUNT, P_KIT };                       /* chords; the drums */
static const patch_t DEMO_P[P_COUNT] = {
    [P_WAVE] = {E_WAVE, 0, {{22, 0, 84, 30}, {0, 84, 24, 72}, {58, 6, 16, 36}, {16, 70, 0, 10}, {9, 16, 0, 0}},
                {R(S_ENV, D_TIMBRE, 30), R(S_MODWH, D_TIMBRE, 30), NONE, NONE}},
    [P_SAWS] = {E_SUPER, 0, {{52, 80, 84, 16}, {4, 86, 40, 70}, {60, 0, 80, 30}, {16, 100, 0, 6}, {9, 16, 0, 0}},
                {R(S_VELO, D_CUTOFF, 24), R(S_MODWH, D_TIMBRE, 30), NONE, NONE}},
    [P_GLIDE] = {E_VA, 0, {{30, 24, 70, 40}, {12, 88, 70, 76}, {76, 3, 112, 30}, {16, 60, 62, 6}, {9, 100, 0, 90}},
                 {R(S_MODWH, D_CUTOFF, 40), NONE, NONE, NONE}},
    [P_BELL] = {E_FM, 0, {{40, 75, 127, 0}, {0, 94, 0, 90}, {60, 0, 16, 0}, {16, 80, 0, 0}, {9, 16, 0, 0}},
                {R(S_ENV, D_TIMBRE, 20), R(S_VELO, D_TIMBRE, 16), NONE, NONE}},
    [P_ORGAN] = {E_ADD, 0, {{58, 40, 120, 0}, {0, 74, 80, 44}, {78, 3, 112, 0}, {16, 60, 0, 10}, {9, 100, 0, 80}},
                 {R(S_MODWH, D_COLOR, 60), NONE, NONE, NONE}},
    [P_GLASS] = {E_WAVE, 0, {{118, 0, 100, 0}, {0, 92, 0, 88}, {60, 0, 16, 20}, {16, 80, 0, 10}, {9, 16, 0, 0}},
                 {R(S_VELO, D_CUTOFF, 20), NONE, NONE, NONE}},
    [P_PULSE] = {E_CHIP, 0, {{40, 50, 110, 0}, {0, 78, 70, 44}, {78, 3, 112, 0}, {16, 0, 0, 0}, {27, 100, 0, 80}},
                 {R(S_ENV, D_COLOR, -20), R(S_MODWH, D_COLOR, 40), NONE, NONE}},
    [P_SOFT] = {E_VA, 0, {{60, 20, 60, 20}, {40, 96, 60, 96}, {40, 20, 16, 20}, {16, 90, 30, 10}, {118, 16, 0, 0}},
                {R(S_VELO, D_CUTOFF, 20), NONE, NONE, NONE}},
    [P_VABASS] = {E_VA, 0, {{20, 14, 44, 40}, {0, 78, 50, 40}, {60, 0, 16, 60}, {16, 0, 0, 24}, {9, 16, 0, 0}},
                  {R(S_VELO, D_CUTOFF, 20), NONE, NONE, NONE}},
    [P_SUB] = {E_WAVE, 0, {{18, 0, 70, 0}, {4, 90, 100, 60}, {60, 0, 16, 0}, {16, 0, 0, 30}, {9, 16, 0, 0}},
               {NONE, NONE, NONE, NONE}},
    [P_FMBASS] = {E_FM, 0, {{22, 16, 100, 0}, {0, 84, 50, 40}, {60, 0, 16, 0}, {16, 0, 0, 16}, {9, 16, 0, 0}},
                  {R(S_ENV, D_TIMBRE, 26), R(S_VELO, D_TIMBRE, 10), NONE, NONE}},
    [P_CHIPB] = {E_CHIP, 0, {{8, 0, 100, 0}, {0, 84, 90, 30}, {60, 0, 16, 0}, {16, 0, 0, 16}, {9, 16, 0, 0}},
                 {NONE, NONE, NONE, NONE}},
    [P_EP] = {E_FM, 0, {{20, 16, 110, 0}, {2, 104, 40, 84}, {62, 14, 16, 0}, {16, 80, 0, 6}, {9, 16, 0, 0}},
              {R(S_VELO, D_TIMBRE, 14), R(S_ENV, D_TIMBRE, 10), NONE, NONE}},
    [P_STAB] = {E_SUPER, 0, {{46, 70, 60, 24}, {0, 76, 10, 66}, {60, 0, 16, 50}, {16, 100, 0, 10}, {9, 16, 0, 0}},
                {R(S_VELO, D_CUTOFF, 20), NONE, NONE, NONE}},
    [P_PAD] = {E_SUPER, 0, {{44, 70, 58, 10}, {84, 90, 100, 92}, {30, 14, 80, 6}, {16, 110, 0, 0}, {118, 16, 0, 0}},
               {R(S_MODWH, D_CUTOFF, 40), NONE, NONE, NONE}},
    [P_CHARP] = {E_CHIPARP, 0, {{40, 20, 96, 0}, {0, 90, 60, 50}, {52, 24, 48, 0}, {16, 50, 0, 0}, {27, 16, 0, 0}},
                 {R(S_MODWH, D_COLOR, 40), NONE, NONE, NONE}},
};
/* DRUMS as SELECT finds it: TUNE and DECAY in the middle, the filter open */
static const patch_t DRUM_INIT = {E_DRUM, 0, {{64, 64, 127, 0}, {0, 60, 0, 40}, {50, 0, 16, 0}, {16, 90, 0, 16}, {9, 16, 0, 0}},
                                  {NONE, NONE, NONE, NONE}};
#undef R
#undef NONE

/* The factory memories: eight ways to have a rule compose. Four parts each, the last the drums */
typedef struct {
  uint8_t len, v[11];
} lv_t; /* a cycle: its length and levels, 0..4 */
typedef struct {
  uint8_t snd;               /* P_* */
  uint8_t order, dens, rate; /* as the knobs have them */
  uint8_t len, poly;         /* the pattern: its steps, and how many notes each has room for */
  const uint8_t *note;
  lv_t cyc[3]; /* DUR ART ACC */
} part_t;
static const uint8_t KIT_SET[9][2] = {{64, 58}, {64, 60}, {58, 88}, {70, 50}, {64, 60}, {66, 64}, {68, 48}, {60, 84}, {64, 56}}; /* TUNE DECAY */
static const uint8_t N01[] = {74, 77, 72, 79, 77, 74, 69, 81, 72, 79, 74, 77, 79, 72, 67, 84, 77, 74, 69, 81, 74, 77, 72, 79, 69, 81, 77, 74, 81, 69, 65, 86};
static const uint8_t N02[] = {38, 41, 36, 43, 41, 38, 33, 45};
static const uint8_t N03[] = {55, 60, 67, 57, 62, 69, 53, 57, 65, 60, 65, 72, 57, 62, 69};
static const uint8_t N04[] = {36, 42, 0, 0, 42, 0, 0, 0, 39, 0, 42, 0, 36, 0, 42, 37, 0, 0, 42, 0, 37, 0, 0, 0, 36, 42, 0, 0, 42, 0, 37, 0};
static const uint8_t N11[] = {60, 67, 65, 70, 63, 67, 72, 65, 70, 62, 67, 74};
static const uint8_t N12[] = {36, 43, 41, 46, 43};
static const uint8_t N13[] = {60, 67, 65, 70, 63, 67, 72, 65, 70, 62, 67};
static const uint8_t N14[] = {36, 0, 37, 0, 42, 0, 0, 0, 37, 42, 0, 0, 36, 42, 37, 0, 0, 0, 42, 0, 37, 0, 36, 42, 0, 0, 37, 42, 46, 0, 42, 0};
static const uint8_t N21[] = {69, 0, 0, 72, 0, 74, 0, 76, 0, 0, 79, 0, 74, 0, 72, 0};
static const uint8_t N22[] = {33, 0, 0, 45, 0, 40, 0, 0, 43, 0, 45, 0};
static const uint8_t N23[] = {57, 60, 64, 67, 57, 60, 64, 67, 57, 60, 64, 67, 57, 60, 64, 67, 57, 60, 64, 67, 57, 60, 64, 67, 57, 60, 64, 67, 57, 60, 64, 67, 55, 59, 62, 69, 0, 0, 0, 0, 0, 0, 0, 0, 55, 59, 62, 69, 0, 0, 0, 0, 0, 0, 0, 0, 55, 59, 62, 69, 0, 0, 0, 0};
static const uint8_t N24[] = {36, 42, 0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 36, 39, 42, 44, 0, 0, 0, 0, 42, 0, 0, 0, 36, 42, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 36, 42, 44, 0, 0, 0, 0, 0, 39, 42, 0, 0, 36, 42, 0, 0, 46, 0, 0, 0, 0, 0, 0, 0, 36, 42, 0, 0, 42, 44, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 36, 39, 42, 0, 0, 0, 0, 0, 42, 0, 0, 0, 36, 42, 44, 0, 0, 0, 0, 0, 42, 0, 0, 0, 36, 42, 0, 0, 0, 0, 0, 0, 39, 42, 0, 0, 36, 42, 44, 0, 46, 0, 0, 0, 0, 0, 0, 0};
static const uint8_t N31[] = {62, 69, 64, 71, 67, 74, 76, 66};
static const uint8_t N32[] = {38, 45, 40, 47, 43, 50, 52, 42};
static const uint8_t N33[] = {50, 57, 57, 64, 52, 59, 59, 66, 55, 62, 62, 69, 64, 71, 54, 61};
static const uint8_t N34[] = {36, 42, 0, 42, 0, 0, 42, 0, 0, 42, 0, 0, 38, 42, 37, 42, 0, 0, 42, 0, 0, 42, 0, 0, 36, 42, 0, 42, 37, 0, 42, 0, 0, 36, 42, 0, 38, 42, 0, 42, 0, 0, 42, 37, 0, 42, 0, 0};
static const uint8_t N41[] = {66, 70, 77, 71, 69, 74, 76, 75, 67, 73, 68, 72};
static const uint8_t N42[] = {47, 43, 36, 42, 44, 39, 37, 38, 46, 40, 45, 41};
static const uint8_t N43[] = {53, 58, 57, 62, 64, 69, 58, 63, 56, 61, 61, 66, 63, 68, 62, 67, 54, 59, 60, 65, 55, 60, 59, 64};
static const uint8_t N44[] = {36, 43, 38, 45, 40, 47, 42, 37, 44, 39, 46, 41};
static const uint8_t N51[] = {62, 64, 67, 69, 71, 74, 76, 79, 81, 83, 86};
static const uint8_t N52[] = {35, 38, 40, 43, 45, 47};
static const uint8_t N53[] = {55, 59, 62, 57, 62, 64, 59, 62, 67, 59, 64, 69, 62, 67, 69, 64, 67, 71};
static const uint8_t N54[] = {36, 42, 0, 0, 0, 0, 42, 41, 45, 0, 0, 0, 36, 42, 38, 0, 0, 0, 42, 0, 0, 36, 41, 45, 42, 0, 0, 42, 0, 0, 36, 0, 0, 42, 0, 0, 41, 38, 0, 36, 42, 45, 0, 0, 0, 42, 0, 0};
static const uint8_t N61[] = {60, 62, 66, 67, 69, 73, 74, 78, 79, 81, 85, 86, 90};
static const uint8_t N62[] = {38, 45, 43, 42, 50, 38, 38};
static const uint8_t N63[] = {54, 57, 62, 64, 55, 57, 61, 66, 57, 62, 64, 67, 52, 57, 59, 66};
static const uint8_t N64[] = {36, 42, 42, 40, 40, 36, 37, 44, 46, 38, 42, 39, 40};
static const uint8_t N71[] = {69, 69, 72, 69, 72, 76, 69, 72, 76, 79, 69, 72, 76, 79, 74, 69, 72, 76, 79, 74, 71};
static const uint8_t N72[] = {45, 45, 41, 43, 40};
static const uint8_t N73[] = {57, 60, 64, 57, 60, 65, 55, 59, 62, 55, 59, 64};
static const uint8_t N74[] = {36, 0, 36, 0, 42, 0, 36, 0, 42, 0, 42, 0, 36, 0, 42, 0, 42, 0, 42, 38, 36, 0, 42, 0, 42, 0, 42, 0, 42, 38, 36, 0, 42, 0, 42, 0, 42, 0, 42, 0, 42, 38};
static const uint8_t N81[] = {69, 71, 72, 74, 72, 71, 67, 69, 65, 67, 64};
static const uint8_t N82[] = {45, 40, 45, 33};
static const uint8_t N83[] = {64, 69, 69, 72, 69, 69, 64, 64, 64, 64, 60};
static const uint8_t N84[] = {36, 37, 47, 40, 0, 0, 0, 0, 0, 0, 0, 0, 37, 40, 0, 0, 0, 0, 40, 0, 0, 36, 0, 0, 37, 0, 0, 40, 0, 0, 0, 0, 0, 40, 0, 0, 0, 0, 0};
static const part_t DEMOS[9][TRACKS] = {
    /* 1 a series that holds itself: every note gives two more (one down as far as it was up, one a step on), so that each fourth
     * note of the lead is the bass, and the bass at a quarter of its speed the same again. Accents of 7 and rests by them, chords
     * of 5 on lengths of 3; and the rows of VAR move by themselves, each in its own time (demo_var()) */
    {{P_BELL, 10, 112, 76, 32, 1, N01, {{1, {0}}, {5, {2, 1, 3, 1, 2}}, {7, {4, 1, 2, 6, 3, 5, 1}}}},
     {P_FMBASS, 10, 127, 10, 8, 1, N02, {{1, {0}}, {3, {3, 2, 3}}, {3, {3, 2, 2}}}},
     {P_STAB, 10, 127, 32, 5, 3, N03, {{3, {2, 2, 1}}, {2, {3, 4}}, {5, {4, 2, 4, 2, 3}}}},
     {P_KIT, 10, 120, 76, 16, 2, N04, {{1, {0}}, {1, {2}}, {5, {4, 1, 2, 5, 1}}}}},
    /* 2 Euclid: 5 in 16, 7 in 16, 3 in 8, 5 in 12: hits spread as evenly as they go, on rings of different lengths */
    {{P_SAWS, 10, 127, 76, 16, 1, N21, {{1, {0}}, {2, {2, 3}}, {3, {2, 1, 3}}}},
     {P_VABASS, 10, 127, 76, 12, 1, N22, {{1, {0}}, {1, {3}}, {2, {3, 2}}}},
     {P_STAB, 10, 127, 32, 16, 4, N23, {{1, {0}}, {1, {1}}, {3, {3, 2, 2}}}},
     {P_KIT, 10, 127, 76, 32, 4, N24, {{1, {0}}, {1, {2}}, {5, {4, 1, 2, 3, 1}}}}},
    /* 3 canon by augmentation: eight notes at 1/8, two octaves down at half that speed, and in fifths at a quarter of it */
    {{P_GLIDE, 10, 127, 32, 8, 1, N31, {{1, {0}}, {1, {3}}, {3, {3, 1, 2}}}},
     {P_SUB, 10, 127, 10, 8, 1, N32, {{1, {0}}, {1, {3}}, {1, {1}}}},
     {P_PAD, 10, 127, 10, 8, 2, N33, {{1, {1}}, {1, {4}}, {1, {2}}}},
     {P_KIT, 10, 127, 32, 16, 3, N34, {{1, {0}}, {1, {2}}, {3, {3, 1, 2}}}}},
    /* 4 series: twelve tones, forward, backward in fourths, and upside down; DUR ART ACC in series of 5, 7 and 11; the kit one too */
    {{P_BELL, 10, 127, 76, 12, 1, N41, {{5, {1, 0, 3, 0, 2}}, {7, {3, 1, 4, 2, 0, 3, 2}}, {11, {3, 0, 2, 4, 1, 2, 0, 3, 1, 4, 2}}}},
     {P_FMBASS, 10, 127, 32, 12, 1, N42, {{7, {2, 0, 4, 1, 0, 3, 1}}, {5, {2, 1, 3, 1, 2}}, {5, {3, 2, 1, 3, 2}}}},
     {P_EP, 32, 127, 32, 12, 2, N43, {{5, {3, 1, 4, 0, 2}}, {1, {3}}, {7, {1, 2, 0, 1, 2, 1, 0}}}},
     {P_KIT, 98, 127, 76, 12, 1, N44, {{5, {0, 1, 0, 2, 0}}, {1, {2}}, {7, {3, 1, 2, 0, 4, 1, 2}}}}},
    /* 5 random walks: every part a step up, down or none from where it was, on its own ladder */
    {{P_ORGAN, 120, 115, 76, 11, 1, N51, {{3, {0, 0, 1}}, {4, {1, 2, 1, 3}}, {5, {3, 1, 2, 1, 2}}}},
     {P_VABASS, 120, 127, 32, 6, 1, N52, {{5, {0, 1, 0, 0, 2}}, {1, {2}}, {3, {3, 2, 2}}}},
     {P_EP, 120, 127, 10, 6, 3, N53, {{3, {1, 2, 1}}, {1, {3}}, {2, {1, 2}}}},
     {P_KIT, 120, 127, 76, 16, 3, N54, {{1, {0}}, {1, {2}}, {4, {3, 1, 2, 1}}}}},
    /* 6 chance: clouds of notes out of an urn (each once, then all again), chords by lot, their number by DENSITY: turn X */
    {{P_GLASS, 98, 58, 118, 13, 1, N61, {{5, {0, 0, 1, 0, 2}}, {1, {3}}, {7, {4, 1, 3, 2, 0, 2, 3}}}},
     {P_FMBASS, 76, 89, 32, 7, 1, N62, {{3, {1, 0, 2}}, {1, {3}}, {3, {3, 1, 2}}}},
     {P_PAD, 76, 127, 10, 4, 4, N63, {{1, {3}}, {1, {4}}, {1, {2}}}},
     {P_KIT, 76, 77, 76, 13, 1, N64, {{1, {0}}, {1, {2}}, {7, {3, 0, 2, 1, 0, 2, 1}}}}},
    /* 7 one more each time: 1, 2, 3 .. 6 notes, and back; the kick counts them; the chords' lengths grow as well */
    {{P_PULSE, 54, 127, 76, 21, 1, N71, {{1, {0}}, {1, {2}}, {1, {2}}}},
     {P_CHIPB, 10, 127, 32, 5, 1, N72, {{5, {0, 1, 2, 3, 4}}, {1, {2}}, {1, {3}}}},
     {P_CHARP, 10, 127, 32, 4, 3, N73, {{5, {0, 1, 2, 3, 4}}, {1, {3}}, {1, {1}}}},
     {P_KIT, 54, 127, 76, 21, 2, N74, {{1, {0}}, {1, {2}}, {1, {3}}}}},
    /* 8 bells: a scale's melody and the notes of one triad just under it, eleven notes in rhythms of five and seven */
    {{P_SOFT, 10, 127, 32, 11, 1, N81, {{5, {2, 0, 1, 0, 3}}, {1, {4}}, {3, {3, 2, 2}}}},
     {P_SUB, 10, 127, 10, 4, 1, N82, {{3, {3, 3, 1}}, {1, {4}}, {1, {1}}}},
     {P_BELL, 10, 127, 32, 11, 1, N83, {{7, {2, 0, 1, 0, 3, 1, 1}}, {1, {3}}, {2, {4, 3}}}},
     {P_KIT, 10, 127, 32, 13, 3, N84, {{1, {0}}, {1, {2}}, {5, {2, 1, 1, 2, 0}}}}},
    /* memory 1 up to N 0.11. Phase: one figure of twelve notes, and the same one a note short: they slide apart and meet again after 132 steps */
    {{P_WAVE, 10, 127, 76, 12, 1, N11, {{1, {0}}, {1, {1}}, {3, {3, 1, 2}}}},
     {P_VABASS, 10, 127, 32, 5, 1, N12, {{3, {1, 0, 0}}, {2, {2, 4}}, {3, {4, 2, 3}}}},
     {P_GLASS, 10, 127, 76, 11, 1, N13, {{1, {0}}, {1, {2}}, {4, {4, 2, 3, 2}}}},
     {P_KIT, 10, 127, 76, 16, 2, N14, {{1, {0}}, {1, {2}}, {4, {3, 1, 2, 1}}}}},
};
/* their pattern groups b..f: each from a, by up to two steps of a rule */
enum { X_NO, X_ROT, X_REV, X_CUT, X_SKIP, X_SVE, X_EUC, X_SCL, X_TRN, X_INV, X_CINV, X_ONLY, X_FIL };
/* round by a | backward | the first a steps | without the first a | a of its steps kept, evenly | its hits a in b, evenly |
 * up a places on its own scale | a semitones | upside down on its own notes | exactly, about the first note | drums: 1
 * without the hats, 2 without the drums | the last a steps a fill */
typedef struct {
  uint8_t op;
  int8_t a, b;
} xop_t;
#define X1(op, a) {{op, a, 0}, {X_NO, 0, 0}}
#define X2(op, a, op2, a2) {{op, a, 0}, {op2, a2, 0}}
#define XE(k, n) {{X_EUC, k, n}, {X_NO, 0, 0}}
#define XES(k, n, s) {{X_EUC, k, n}, {X_SCL, s, 0}}
#define X0 {{X_NO, 0, 0}, {X_NO, 0, 0}}
static const xop_t DEMO_X[9][VCELLS - 1][TRACKS][2] = {
    /* 1 the series: upside down; its first 13 against the bass's 5; backward over hats alone; from its middle, thinned; a fill */
    {{X1(X_INV, 0), X1(X_INV, 0), X1(X_INV, 0), X1(X_ROT, 4)},
     {X1(X_CUT, 13), X1(X_CUT, 5), X0, X1(X_SVE, 11)},
     {X2(X_REV, 0, X_CUT, 16), X1(X_REV, 0), X1(X_REV, 0), X1(X_ONLY, 2)},
     {X2(X_SKIP, 16, X_SVE, 11), X1(X_CUT, 7), X1(X_SCL, 1), X1(X_ROT, 6)},
     {X2(X_SCL, 1, X_CUT, 24), X0, X1(X_CUT, 3), X1(X_FIL, 4)}},
    /* 2 Euclid: other numbers of hits on other rings */
    {{XE(7, 16), XE(5, 12), XE(3, 8), X1(X_CUT, 16)},
     {XE(5, 13), XE(3, 8), XE(2, 5), X1(X_SKIP, 16)},
     {XES(9, 16, 1), XE(7, 12), XES(3, 7, 1), X2(X_CUT, 16, X_ONLY, 1)},
     {XE(4, 15), XE(2, 9), XE(5, 12), X2(X_CUT, 16, X_ROT, 4)},
     {XES(11, 16, 2), XES(5, 8, 1), XE(5, 8), X2(X_CUT, 16, X_FIL, 4)}},
    /* 3 canon: whatever is done to the tune is done in all three voices */
    {{X1(X_ROT, 3), X1(X_ROT, 3), X1(X_ROT, 3), X1(X_ROT, 4)},
     {X1(X_REV, 0), X1(X_REV, 0), X1(X_REV, 0), X1(X_REV, 0)},
     {X1(X_CUT, 5), X1(X_CUT, 5), X1(X_CUT, 5), X1(X_CUT, 10)},
     {X1(X_TRN, 5), X1(X_TRN, 5), X1(X_TRN, 5), X1(X_ONLY, 2)},
     {X2(X_REV, 0, X_ROT, 4), X2(X_REV, 0, X_ROT, 4), X2(X_REV, 0, X_ROT, 4), X1(X_FIL, 4)}},
    /* 4 series: upside down, backward, both, up a fourth, and from its middle */
    {{X1(X_CINV, 0), X1(X_REV, 0), X1(X_TRN, 5), X1(X_REV, 0)},
     {X1(X_REV, 0), X1(X_CINV, 0), X1(X_REV, 0), X1(X_ROT, 5)},
     {X2(X_REV, 0, X_CINV, 0), X1(X_ROT, 6), X1(X_ROT, 6), X1(X_SVE, 9)},
     {X1(X_TRN, 5), X1(X_TRN, 5), X1(X_TRN, -2), X1(X_SVE, 7)},
     {X2(X_ROT, 6, X_CINV, 0), X1(X_CUT, 6), X1(X_CUT, 6), X2(X_REV, 0, X_ROT, 3)}},
    /* 5 random walks: on higher and lower ladders, on a short one, with holes */
    {{X1(X_SCL, 2), X1(X_SCL, 1), X1(X_SCL, 2), X1(X_ROT, 8)},
     {X1(X_SCL, -2), X1(X_SCL, -1), X1(X_SCL, -1), X1(X_REV, 0)},
     {X1(X_CUT, 5), X1(X_CUT, 3), X1(X_CUT, 3), X1(X_SVE, 9)},
     {X1(X_SVE, 7), X0, X1(X_INV, 0), X1(X_ONLY, 2)},
     {X1(X_SCL, 4), X1(X_SCL, 2), X1(X_SCL, 3), X1(X_FIL, 4)}},
    /* 6 chance: other clouds: up its scale, few notes, a fourth up, thin, high */
    {{X1(X_SCL, 1), X1(X_SCL, 1), X1(X_SCL, 1), X1(X_ONLY, 1)},
     {X1(X_CUT, 6), X1(X_CUT, 3), X1(X_CUT, 2), X1(X_ONLY, 2)},
     {X1(X_TRN, 5), X1(X_TRN, 5), X1(X_TRN, 5), X1(X_SKIP, 5)},
     {X1(X_SVE, 5), X1(X_SVE, 3), X1(X_INV, 0), X1(X_SVE, 6)},
     {X1(X_SCL, 3), X1(X_SCL, 2), X1(X_SCL, 3), X1(X_CUT, 7)}},
    /* 7 one more each time: one fewer; higher; up to four; the last six; upside down */
    {{X1(X_REV, 0), X1(X_REV, 0), X1(X_REV, 0), X1(X_REV, 0)},
     {X1(X_SCL, 2), X1(X_SCL, 1), X1(X_SCL, 1), X1(X_ONLY, 1)},
     {X1(X_CUT, 10), X1(X_CUT, 3), X1(X_CUT, 2), X1(X_CUT, 10)},
     {X1(X_SKIP, 15), X1(X_INV, 0), X1(X_INV, 0), X1(X_SKIP, 15)},
     {X1(X_INV, 0), X1(X_ROT, 2), X1(X_ROT, 2), X1(X_FIL, 6)}},
    /* 8 bells: upside down, backward, seven against five, up the scale, with holes */
    {{X1(X_INV, 0), X1(X_INV, 0), X1(X_INV, 0), X1(X_ROT, 4)},
     {X1(X_REV, 0), X1(X_REV, 0), X1(X_REV, 0), X1(X_REV, 0)},
     {X1(X_CUT, 7), X0, X1(X_CUT, 5), X1(X_SVE, 7)},
     {X1(X_SCL, 2), X1(X_SCL, 1), X1(X_SCL, 1), X1(X_CUT, 9)},
     {X1(X_SVE, 6), X1(X_CUT, 2), X1(X_ROT, 5), X1(X_FIL, 3)}},
    /* memory 1 up to N 0.11: upside down; up, and two notes short; seven against six; thinned; backward */
    {{X1(X_INV, 0), X1(X_ROT, 1), X1(X_INV, 0), X1(X_ROT, 4)},
     {X1(X_SCL, 2), X1(X_SCL, 2), X2(X_SCL, 2, X_CUT, 9), X1(X_REV, 0)},
     {X1(X_CUT, 7), X1(X_CUT, 3), X1(X_CUT, 6), X1(X_ONLY, 2)},
     {X1(X_SVE, 7), X0, X1(X_SVE, 5), X1(X_SVE, 9)},
     {X1(X_REV, 0), X1(X_INV, 0), X1(X_REV, 0), X1(X_FIL, 4)}},
};
#undef X1
#undef X2
#undef XE
#undef XES
#undef X0
static int x_scale(int note, int a, unsigned pcs) { /* a places up on the notes of pcs (bit 0: C) */
  for (int d = a < 0 ? -1 : 1; a; a -= d) {
    do {
      note += d;
    } while (!(pcs >> (note % 12) & 1));
  }
  return note;
}
static void x_do(pat_t *P, const xop_t *X) {
  static pat_t O;
  O = *P;
  int n = O.len, a = X->a, len = n, hits = 0, first = 0, lo = 0;
  unsigned pcs = 0;
  uint32_t set[4] = {0, 0, 0, 0};
  uint8_t hit[PSTEPS];
  if (!n || X->op == X_NO) {
    return;
  }
  for (int s = 0; s < n; s++) {
    if (O.note[s][0]) {
      hit[hits++] = (uint8_t)s;
      first = first ? first : O.note[s][0];
    }
    for (int j = 0; j < 4; j++) {
      int v = O.note[s][j];
      if (v) {
        pcs |= 1u << (v % 12), set[v >> 5] |= 1u << (v & 31);
      }
    }
  }
  len = X->op == X_CUT ? (a < n ? a : n) : X->op == X_SKIP ? (a < n ? n - a : n) : X->op == X_EUC ? X->b : n;
  if (!hits) {
    return;
  }
  for (int s = 0, h = 0; s < PSTEPS; s++) {
    int from = X->op == X_ROT ? (s + a) % n : X->op == X_REV ? n - 1 - s : X->op == X_SKIP ? s + (a < n ? a : 0) : s, on = s < len;
    if (X->op == X_SVE) {
      on = on && s * a % n < a;
    } else if (X->op == X_EUC && on) {
      on = s * a % len < a;
      from = hit[h % hits], h += on;
    }
    int w = 0;
    for (int j = 0; j < 4; j++) {
      int v = on ? O.note[from][j] : 0;
      if (v && X->op == X_SCL) {
        v = x_scale(v, a, pcs);
      } else if (v && X->op == X_TRN) {
        v += a;
      } else if (v && X->op == X_CINV) {
        v = 2 * first - v;
      } else if (v && X->op == X_INV) { /* the i-th of its notes from below: the i-th from above */
        int i = 0;
        for (lo = 0; lo < v; lo++) {
          i += set[lo >> 5] >> (lo & 31) & 1;
        }
        for (lo = 127; i >= 0; lo--) {
          i -= set[lo >> 5] >> (lo & 31) & 1;
        }
        v = lo + 1;
      } else if (v && X->op == X_ONLY) {
        int hat = v % 12 == 6 || v % 12 == 8 || v % 12 == 10;
        v = hat == (a == 2) ? v : 0;
      } else if (X->op == X_FIL && on && s >= n - a) {
        static const uint8_t F[4] = {38, 45, 43, 41};
        v = j ? 0 : F[(s - n + a) & 3];
      }
      if (v) {
        P->note[s][w++] = (uint8_t)v;
      }
    }
    while (w < 4) {
      P->note[s][w++] = 0;
    }
  }
  P->len = (uint8_t)len;
}
static uint8_t demo_old; /* the factory memories 0: this N's, SONGS; 1: DEMOS, N 0.12's and 0.13's; 2: with memory 1 as N 0.9 .. 0.11 had it; 3: SONGS as N 0.14 had them; 4: as 0.15 */
static int demo_at(int i) { return i || demo_old != 2 ? i : 8; }
static int demo_was(void) { return demo_old == 1 || demo_old == 2; } /* DEMOS */
#define SONG(i) SONGS[demo_old == 3 && !(i) ? 8 : (i)] /* (the ninth: 0.14's memory 1) */
/* the factory memories from N 0.14 on, each written out whole. tools/demos.py writes this table: change them there */
typedef struct {
  uint8_t note[516]; /* the 24 patterns, a1 .. a4, b1 .. f4, as pats_pack() has them */
  uint8_t len[VCELLS][TRACKS], cyc[TRACKS][3][CYCN], clen[TRACKS][3];
  uint8_t snd[TRACKS], order[TRACKS], dens[TRACKS], rate[TRACKS], level[TRACKS], kit[2]; /* snd: P_*, or P_MORE + one of SONG_P */
  mk_t mk[TRACKS];
  uint8_t cell[4][VCELLS][TRACKS], cond[TRACKS][V_COUNT][2], yt[TRACKS]; /* VAR's DENS ORDER TRANS TUPL; X and Y; and Y on TUPL */
  uint8_t snap[6][5], move[4][10], moves; /* snapshots: PTRN DENS TRANS TUPL no rests; rows that move: ROW EVERY WAY n route */
  uint8_t x2; /* 1: at twice the TEMPO */
  uint8_t au[4]; /* COND's AUTO: RANGE X, Y, which of AEVERY, on; */
  int8_t ctr[2]; /* the middle of its box, from X-Y's; */
  uint8_t rng[4]; /* TEMPO RANGE: LOW, HIGH from TEMPO, BY, which of AEVERY */
} song_t;
#define P_MORE 100
static const patch_t SONG_P[] = {
    {E_FM, 0, {{2, 75, 118, 0}, {0, 72, 0, 62}, {60, 0, 16, 0}, {16, 70, 0, 6}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 9}, {S_VELO, D_TIMBRE, 64 + 5}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* MARIMBA */
    {E_FM, 0, {{2, 98, 112, 0}, {0, 98, 0, 94}, {60, 0, 16, 0}, {16, 110, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 8}, {S_VELO, D_TIMBRE, 64 + 4}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* RING */
    {E_FM, 0, {{2, 98, 118, 0}, {0, 80, 0, 72}, {60, 0, 16, 0}, {16, 100, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 7}, {S_VELO, D_TIMBRE, 64 + 4}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* VIBES */
    {E_FM, 0, {{3, 90, 118, 0}, {0, 62, 0, 54}, {60, 0, 16, 0}, {16, 70, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 12}, {S_VELO, D_TIMBRE, 64 + 6}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* WOOD */
    {E_FM, 0, {{4, 70, 118, 0}, {0, 104, 0, 104}, {60, 0, 16, 0}, {16, 110, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 8}, {S_VELO, D_TIMBRE, 64 + 6}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* METAL */
    {E_FM, 0, {{2, 60, 118, 0}, {0, 90, 0, 88}, {60, 0, 16, 0}, {16, 90, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 10}, {S_VELO, D_TIMBRE, 64 + 6}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* GLOCK */
    {E_WAVE, 0, {{26, 10, 64, 34}, {0, 70, 0, 64}, {60, 0, 16, 44}, {16, 80, 0, 6}, {9, 16, 0, 0}}, {{S_VELO, D_CUTOFF, 64 + 22}, {S_ENV, D_TIMBRE, 64 + 24}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* PLUCK */
    {E_CHIP, 0, {{40, 26, 104, 0}, {0, 62, 0, 48}, {60, 0, 16, 20}, {16, 40, 0, 0}, {9, 16, 0, 0}}, {{S_VELO, D_CUTOFF, 64 + 20}, {S_ENV, D_COLOR, 64 + 20}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* CLAV */
    {E_ADD, 0, {{44, 24, 116, 0}, {0, 92, 0, 90}, {60, 0, 16, 0}, {16, 100, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 22}, {S_VELO, D_TIMBRE, 64 + 14}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* HARP */
    {E_SUPER, 0, {{26, 60, 60, 16}, {6, 72, 30, 52}, {60, 0, 16, 46}, {16, 90, 0, 14}, {9, 16, 0, 0}}, {{S_VELO, D_CUTOFF, 64 + 26}, {S_OFF, 0, 64}, {S_OFF, 0, 64}, {S_OFF, 0, 64}}}, /* BRASS */
};
static const song_t SONGS[9] = {
    /* 1 HELL 6 */
    {{76, 0, 81, 0, 83, 0, 0, 78, 0, 0, 0, 0, 76, 0, 81, 0, 78, 0, 0, 74, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 180, 185, 190, 67, 0, 0, 0, 0, 0, 36, 0, 0, 0, 42, 0, 0, 0, 38, 0, 0, 0, 42, 0, 0, 0, 76, 0, 81, 0, 83, 0, 0, 78, 0, 0, 0, 0, 0, 0, 0, 0, 76, 0, 81, 0, 78, 0, 0, 74, 0, 0, 71, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 180, 185, 190, 67, 0, 0, 0, 0, 0, 0, 0, 0, 164, 46, 0, 0, 0, 42, 0, 0, 36, 0, 0, 0, 0, 38, 0, 0, 0, 71, 0, 76, 0, 78, 0, 0, 76, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 187, 192, 197, 74, 0, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 36, 0, 0, 0, 42, 0, 0, 0, 38, 0, 0, 0, 42, 0, 0, 0, 83, 0, 0, 78, 0, 76, 0, 0, 74, 0, 78, 83, 0, 81, 76, 0, 71, 76, 76, 0, 81, 78, 78, 83, 90, 90, 83, 0, 86, 78, 81, 74, 36, 0, 0, 0, 43, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 164, 46, 0, 0, 41, 0, 43, 0, 0, 43, 0, 41, 38, 0, 45, 43, 0, 41, 43, 43, 0, 45, 41, 41, 38, 38, 38, 38, 0, 43, 41, 45, 43, 76, 0, 81, 0, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 83, 0, 88, 0, 90, 0, 0, 86, 0, 0, 83, 0, 81, 0, 78, 0, 83, 0, 0, 88, 0, 86, 86, 0, 90, 0, 0, 81, 0, 0, 78, 0, 36, 0, 0, 0, 0, 0, 43, 0, 0, 0, 38, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 187, 192, 197, 74, 0, 0, 0, 0, 0, 36, 0, 0, 43, 42, 0, 0, 0, 38, 0, 36, 0, 45, 0, 41, 0},
     {{24, 32, 20, 16}, {32, 16, 32, 16}, {12, 16, 16, 16}, {32, 8, 16, 32}, {24, 16, 16, 16}, {32, 16, 12, 16}},
     {{{0}, {4}, {4, 3, 4, 3}}, {{0}, {4}, {4, 3}}, {{0}, {4}, {3, 2}}, {{0}, {2}, {4, 2, 3, 2}}},
     {{1, 1, 4}, {1, 1, 2}, {1, 1, 2}, {1, 1, 4}},
     {P_MORE + 0, P_FMBASS, P_MORE + 1, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {32, 32, 32, 32},
     {114, 84, 80, 74},
     {74, 48},
     {{0, 0, 31}, {0, 0, 31}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {127, 127, 0, 127}, {90, 90, 127, 90}, {127, 127, 90, 0}, {127, 0, 127, 0}, {64, 80, 90, 80}}, {{0, 0, 0, 0}, {1, 0, 1, 0}, {2, 0, 0, 0}, {6, 0, 0, 0}, {5, 0, 5, 0}, {3, 0, 3, 0}}, {{64, 64, 64, 64}, {66, 66, 66, 64}, {69, 69, 69, 64}, {62, 62, 62, 64}, {67, 67, 67, 64}, {71, 64, 71, 64}}, {{0, 0, 0, 0}, {95, 0, 0, 95}, {191, 0, 0, 191}, {223, 0, 0, 223}, {223, 223, 0, 223}, {0, 0, 0, 0}}},
     {{{64, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {64, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {5, 0, 0, 0, 0}, {2, 0, 1, 0, 0}, {4, 0, 0, 3, 0}, {3, 0, 2, 0, 0}, {6, 0, 0, 3, 0}},
     {{R_PTRN, 3, W_ROUTE, 6, 0, 1, 3, 5, 2, 4}, {R_TRANS, 4, W_ROUTE, 3, 0, 2, 3, 0, 0, 0}, {R_TUPL, 1, W_ROUTE, 6, 0, 2, 3, 5, 1, 4}},
     3,
     1,
     {48, 48, 1, 0},
     {0, 0},
     {10, 10, 3, 2}},
    /* 2 TILES */
    {{73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 0, 0, 76, 0, 73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 0, 0, 76, 0, 33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 37, 0, 0, 0, 73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 0, 0, 76, 0, 73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 0, 0, 76, 33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 0, 0, 0, 36, 0, 0, 0, 37, 0, 0, 0, 36, 0, 0, 0, 37, 0, 0, 0, 73, 0, 0, 78, 0, 0, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 81, 0, 0, 78, 0, 0, 76, 0, 35, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 37, 0, 0, 0, 73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 0, 0, 76, 0, 73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 35, 0, 0, 0, 0, 0, 42, 0, 0, 0, 0, 35, 0, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 85, 0, 0, 0, 0, 0, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 81, 0, 0, 78, 0, 0, 76, 0, 73, 0, 0, 78, 0, 0, 83, 0, 39, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 73, 0, 0, 78, 0, 0, 83, 0, 81, 0, 0, 78, 0, 0, 76, 0, 61, 0, 0, 66, 0, 0, 71, 0, 69, 0, 0, 66, 0, 0, 64, 0, 33, 0, 0, 0, 45, 0, 0, 0, 40, 0, 0, 0, 42, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 41, 0, 164, 42, 0, 0, 0, 166, 42, 0, 45, 0},
     {{16, 16, 16, 16}, {16, 15, 16, 16}, {16, 16, 16, 16}, {16, 12, 16, 16}, {16, 16, 16, 16}, {16, 16, 16, 16}},
     {{{0}, {4, 1, 2, 1}, {4, 1, 2}}, {{0, 0, 0, 0, 1}, {4, 0, 1}, {3}}, {{0}, {4}, {4}}, {{0}, {2}, {4, 1, 2, 1}}},
     {{1, 4, 3}, {5, 3, 1}, {1, 1, 1}, {1, 1, 4}},
     {P_MORE + 6, P_MORE + 3, P_FMBASS, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {76, 76, 76, 76},
     {118, 127, 98, 74},
     {70, 44},
     {{0, 0, 31}, {0, 0, 8}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {127, 0, 127, 127}, {70, 70, 127, 90}, {0, 127, 127, 127}, {127, 127, 0, 0}, {40, 40, 80, 60}}, {{0, 0, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}, {2, 2, 0, 0}, {0, 6, 0, 0}, {4, 4, 0, 0}}, {{64, 64, 64, 64}, {64, 76, 64, 64}, {66, 66, 66, 64}, {61, 61, 61, 64}, {69, 69, 69, 64}, {76, 64, 64, 64}}, {{0, 0, 0, 0}, {8, 0, 0, 0}, {0, 8, 0, 0}, {14, 0, 0, 0}, {0, 14, 0, 0}, {31, 0, 0, 31}}},
     {{{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{104, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{114, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {3, 0, 2, 0, 0}, {5, 0, 0, 0, 0}, {4, 0, 3, 3, 0}, {6, 0, 0, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TUPL, 2, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 2, 3, 0, 0, 0}},
     3,
     0,
     {32, 32, 2, 0},
     {0, 0},
     {10, 10, 0, 2}},
    /* 3 LONG LIGHT */
    {{82, 0, 0, 87, 0, 0, 89, 0, 0, 0, 0, 0, 86, 0, 0, 0, 0, 0, 81, 0, 0, 0, 0, 0, 39, 46, 181, 186, 63, 185, 190, 195, 72, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 82, 0, 0, 87, 0, 0, 89, 0, 0, 0, 0, 0, 86, 0, 0, 0, 0, 0, 81, 0, 0, 0, 0, 0, 39, 41, 48, 46, 181, 186, 63, 183, 188, 193, 70, 185, 190, 195, 72, 188, 193, 198, 75, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 82, 0, 0, 87, 0, 0, 89, 0, 0, 0, 0, 0, 93, 0, 0, 91, 0, 0, 87, 0, 0, 0, 0, 0, 41, 48, 183, 188, 193, 70, 185, 190, 195, 72, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 37, 0, 0, 41, 0, 0, 82, 0, 0, 87, 0, 0, 89, 0, 0, 0, 0, 0, 86, 0, 0, 0, 0, 0, 81, 0, 0, 39, 46, 183, 188, 193, 70, 185, 190, 195, 72, 164, 47, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 0, 190, 195, 72, 181, 186, 63, 47, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 0, 0, 87, 0, 0, 89, 0, 0, 0, 0, 0, 94, 0, 93, 0, 89, 0, 87, 0, 0, 0, 0, 0, 39, 41, 48, 46, 181, 186, 63, 183, 188, 193, 70, 185, 190, 195, 72, 188, 193, 198, 75, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 164, 47, 0, 43, 0, 41, 0, 37, 0, 0, 0, 0, 0},
     {{24, 2, 2, 24}, {24, 4, 4, 24}, {24, 2, 2, 24}, {21, 2, 2, 24}, {24, 2, 2, 24}, {24, 4, 4, 24}},
     {{{0}, {4}, {4, 2, 2, 3, 2, 2}}, {{3}, {4}, {3}}, {{3}, {4}, {2}}, {{0}, {2}, {3, 1, 2, 1}}},
     {{1, 1, 6}, {1, 1, 1}, {1, 1, 1}, {1, 1, 4}},
     {P_MORE + 4, P_SUB, P_PAD, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {53, 10, 10, 53},
     {100, 74, 84, 66},
     {48, 96},
     {{0, 0, 31}, {0, 0, 8}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {127, 127, 0, 0}, {60, 127, 127, 0}, {0, 127, 127, 127}, {127, 0, 127, 0}, {50, 127, 100, 70}}, {{0, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}, {1, 1, 1, 0}, {6, 0, 0, 0}, {4, 0, 0, 0}}, {{64, 64, 64, 64}, {61, 61, 61, 64}, {66, 66, 66, 64}, {69, 69, 69, 64}, {59, 59, 59, 64}, {76, 64, 64, 64}}, {{0, 0, 0, 0}, {95, 0, 0, 0}, {14, 0, 0, 0}, {31, 0, 0, 0}, {191, 0, 0, 0}, {31, 0, 0, 31}}},
     {{{127, 64}, {64, 64}, {64, 84}, {64, 64}, {84, 64}}, {{64, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{64, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}},
     {127, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {3, 0, 0, 0, 0}, {5, 0, 1, 0, 0}, {4, 0, 2, 3, 0}, {6, 0, 0, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 1, 2, 0, 0, 0}},
     2,
     0,
     {32, 32, 2, 0},
     {0, 0},
     {24, 10, 5, 3}},
    /* 4 FOUR CLOCKS */
    {{80, 85, 87, 84, 82, 79, 37, 0, 0, 0, 0, 44, 0, 0, 0, 0, 191, 196, 73, 0, 0, 0, 193, 198, 75, 0, 36, 0, 0, 0, 37, 0, 0, 0, 36, 0, 0, 0, 37, 0, 0, 0, 80, 85, 87, 84, 82, 79, 39, 0, 0, 0, 0, 46, 0, 0, 0, 0, 193, 198, 75, 0, 0, 0, 195, 200, 77, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 80, 85, 87, 84, 82, 37, 0, 0, 0, 0, 44, 0, 0, 0, 0, 191, 196, 73, 0, 0, 0, 193, 198, 75, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 80, 85, 87, 92, 91, 87, 43, 0, 0, 0, 37, 0, 0, 0, 198, 203, 80, 0, 0, 0, 200, 205, 82, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 80, 85, 87, 37, 0, 0, 0, 0, 0, 0, 0, 191, 196, 73, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 80, 85, 87, 92, 91, 85, 37, 0, 49, 0, 44, 0, 39, 0, 191, 196, 73, 0, 0, 193, 198, 75, 0, 0, 195, 200, 77, 0, 164, 42, 0, 0, 0, 166, 42, 0, 41, 0, 164, 42, 0, 0, 0, 166, 42, 0, 45, 0},
     {{6, 8, 8, 16}, {6, 8, 8, 16}, {5, 8, 8, 16}, {6, 8, 8, 16}, {3, 8, 8, 16}, {6, 8, 8, 16}},
     {{{0}, {4}, {4, 1, 2}}, {{0}, {4, 0, 3, 1, 2}, {4, 1, 3, 2, 3}}, {{0}, {4}, {4, 0, 3, 1, 4, 2, 0}}, {{0}, {2}, {4, 1, 2, 1}}},
     {{1, 1, 3}, {1, 5, 5}, {1, 1, 7}, {1, 1, 4}},
     {P_MORE + 5, P_VABASS, P_MORE + 6, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {10, 32, 32, 76},
     {104, 90, 127, 74},
     {76, 42},
     {{0, 31, 31}, {0, 0, 0}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {127, 0, 0, 127}, {127, 127, 0, 0}, {0, 127, 127, 127}, {70, 127, 70, 90}, {40, 80, 40, 60}}, {{0, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}, {6, 0, 0, 0}, {5, 0, 6, 0}, {4, 0, 4, 0}}, {{64, 64, 64, 64}, {62, 62, 62, 64}, {67, 67, 67, 64}, {69, 69, 69, 64}, {76, 64, 64, 64}, {52, 64, 64, 64}}, {{31, 0, 0, 0}, {31, 0, 8, 0}, {95, 0, 0, 0}, {31, 0, 95, 0}, {191, 0, 0, 0}, {31, 0, 0, 31}}},
     {{{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{104, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{114, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {5, 0, 0, 1, 0}, {3, 0, 1, 0, 0}, {4, 0, 0, 3, 0}, {6, 0, 3, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TUPL, 2, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 1, 2, 0, 0, 0}},
     3,
     0,
     {32, 32, 2, 0},
     {0, 0},
     {10, 10, 0, 2}},
    /* 5 SPARKS */
    {{73, 75, 78, 80, 84, 80, 78, 75, 73, 73, 73, 73, 42, 0, 0, 42, 0, 0, 37, 0, 73, 73, 73, 73, 80, 78, 75, 73, 72, 73, 73, 73, 36, 0, 0, 0, 37, 0, 36, 0, 0, 0, 0, 0, 37, 0, 0, 0, 73, 75, 78, 80, 84, 80, 78, 75, 73, 73, 73, 42, 0, 0, 42, 0, 0, 37, 0, 73, 73, 73, 73, 80, 78, 75, 73, 72, 73, 73, 73, 164, 42, 0, 0, 0, 166, 42, 0, 36, 0, 42, 0, 0, 0, 166, 42, 0, 0, 0, 85, 87, 90, 92, 87, 84, 80, 78, 73, 73, 73, 73, 39, 0, 0, 39, 0, 0, 44, 0, 73, 73, 73, 73, 80, 78, 75, 73, 72, 73, 73, 164, 42, 0, 0, 0, 166, 42, 0, 36, 0, 42, 0, 0, 0, 166, 42, 0, 0, 0, 73, 75, 78, 80, 84, 80, 78, 75, 44, 0, 0, 44, 0, 0, 39, 0, 80, 78, 75, 73, 72, 164, 42, 0, 0, 0, 166, 42, 0, 36, 0, 42, 0, 36, 0, 166, 42, 0, 0, 0, 85, 0, 0, 0, 80, 0, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 73, 73, 73, 73, 80, 78, 75, 73, 72, 73, 73, 73, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 73, 75, 78, 80, 84, 80, 78, 75, 73, 73, 73, 73, 42, 0, 37, 0, 42, 0, 44, 0, 73, 75, 78, 80, 84, 80, 78, 75, 73, 73, 73, 73, 164, 42, 0, 0, 0, 166, 42, 0, 36, 0, 42, 0, 41, 0, 166, 42, 0, 45, 0},
     {{12, 8, 12, 16}, {11, 8, 12, 16}, {12, 8, 11, 16}, {8, 8, 5, 16}, {12, 8, 12, 16}, {12, 8, 12, 16}},
     {{{0, 0, 0, 0, 4, 0, 0, 4, 4, 4, 4, 0}, {0, 4, 1, 4, 0}, {3, 3, 3, 3, 4, 3, 3, 4, 6, 6, 6, 6}}, {{0}, {2}, {4}}, {{4, 4, 4, 0, 0, 0, 0, 0, 0, 4, 4, 0}, {4}, {6, 6, 6, 6, 4, 3, 3, 3, 4, 6, 6, 6}}, {{0}, {2}, {4, 1, 2, 1}}},
     {{12, 5, 12}, {1, 1, 1}, {12, 1, 12}, {1, 1, 4}},
     {P_MORE + 7, P_CHIPB, P_MORE + 3, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {118, 32, 118, 76},
     {127, 90, 127, 80},
     {86, 36},
     {{0, 0, 31}, {0, 0, 8}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {127, 127, 0, 127}, {0, 127, 127, 127}, {127, 0, 127, 0}, {80, 127, 80, 90}, {40, 90, 40, 60}}, {{0, 0, 0, 0}, {1, 0, 1, 0}, {2, 0, 2, 0}, {6, 0, 6, 0}, {0, 0, 5, 0}, {4, 0, 4, 0}}, {{64, 64, 64, 64}, {64, 64, 76, 64}, {66, 66, 66, 64}, {61, 61, 61, 64}, {69, 69, 69, 64}, {76, 64, 64, 64}}, {{0, 0, 0, 0}, {8, 0, 0, 0}, {0, 0, 95, 0}, {14, 0, 0, 0}, {0, 0, 12, 0}, {31, 0, 0, 31}}},
     {{{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{94, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 64, 127, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {5, 1, 0, 0, 0}, {3, 0, 2, 0, 0}, {4, 0, 3, 3, 0}, {6, 0, 0, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TUPL, 2, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 2, 3, 0, 0, 0}},
     3,
     0,
     {32, 32, 2, 0},
     {0, 0},
     {10, 10, 0, 2}},
    /* 6 TWELVE EIGHT */
    {{74, 0, 79, 81, 0, 0, 0, 0, 78, 0, 0, 0, 76, 0, 0, 69, 0, 0, 0, 0, 0, 0, 0, 0, 43, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 185, 190, 67, 0, 0, 0, 0, 0, 0, 164, 47, 0, 0, 47, 0, 47, 47, 0, 0, 47, 0, 47, 74, 0, 79, 81, 0, 0, 0, 0, 78, 0, 0, 0, 76, 0, 0, 69, 0, 0, 0, 0, 0, 0, 0, 0, 43, 0, 0, 45, 0, 0, 47, 0, 0, 50, 0, 0, 0, 0, 0, 0, 0, 185, 190, 67, 0, 0, 0, 0, 0, 187, 192, 197, 74, 164, 47, 0, 0, 47, 0, 47, 47, 0, 37, 47, 0, 47, 74, 0, 79, 81, 0, 0, 0, 0, 78, 0, 0, 0, 76, 0, 0, 69, 0, 0, 0, 0, 0, 0, 0, 0, 43, 0, 0, 45, 0, 0, 47, 0, 0, 50, 0, 0, 185, 190, 67, 0, 0, 0, 187, 192, 69, 0, 0, 0, 164, 47, 0, 0, 166, 47, 0, 47, 47, 0, 0, 166, 47, 0, 47, 74, 0, 79, 81, 0, 0, 0, 0, 78, 0, 0, 0, 76, 0, 0, 69, 0, 0, 0, 0, 0, 0, 45, 0, 0, 47, 0, 0, 50, 0, 0, 40, 0, 0, 0, 0, 0, 0, 0, 187, 192, 197, 74, 0, 0, 0, 0, 0, 189, 194, 199, 76, 164, 47, 0, 0, 47, 0, 47, 47, 0, 41, 166, 47, 0, 47, 81, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 76, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 189, 194, 199, 76, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 0, 0, 0, 0, 0, 42, 0, 0, 74, 0, 79, 81, 0, 0, 0, 0, 78, 0, 0, 0, 86, 0, 85, 0, 81, 0, 79, 0, 0, 0, 0, 0, 43, 0, 0, 45, 0, 0, 47, 0, 0, 50, 0, 0, 185, 190, 67, 0, 0, 0, 0, 0, 187, 192, 69, 0, 0, 0, 0, 0, 164, 47, 0, 0, 47, 0, 47, 47, 0, 0, 166, 47, 0, 47, 164, 47, 0, 45, 0, 43, 0, 166, 47, 0, 0, 47, 0, 47},
     {{24, 12, 12, 12}, {24, 12, 12, 12}, {24, 12, 8, 12}, {22, 12, 12, 12}, {24, 12, 24, 12}, {24, 12, 12, 24}},
     {{{0}, {4}, {4, 2, 3}}, {{0}, {4}, {4, 2, 2}}, {{0}, {3}, {2, 2, 3}}, {{0}, {2}, {3, 1, 1, 4, 1, 2}}},
     {{1, 1, 3}, {1, 1, 3}, {1, 1, 3}, {1, 1, 6}},
     {P_MORE + 2, P_VABASS, P_EP, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {53, 53, 53, 53},
     {122, 94, 94, 72},
     {66, 52},
     {{0, 0, 31}, {0, 0, 8}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {0, 127, 127, 127}, {127, 127, 0, 0}, {127, 127, 0, 127}, {127, 0, 127, 0}, {50, 127, 50, 110}}, {{0, 0, 0, 0}, {1, 0, 0, 0}, {2, 0, 0, 0}, {6, 0, 6, 0}, {0, 5, 0, 0}, {4, 2, 4, 0}}, {{64, 64, 64, 64}, {67, 67, 67, 64}, {62, 62, 62, 64}, {69, 69, 69, 64}, {59, 59, 59, 64}, {76, 64, 64, 64}}, {{0, 0, 0, 0}, {127, 0, 0, 0}, {0, 0, 95, 0}, {31, 0, 0, 0}, {191, 0, 0, 0}, {31, 0, 0, 31}}},
     {{{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{104, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{114, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {5, 0, 0, 0, 0}, {3, 0, 1, 0, 0}, {4, 0, 2, 3, 0}, {6, 0, 1, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 1, 2, 0, 0, 0}},
     2,
     0,
     {36, 40, 2, 1},
     {-20, 14},
     {10, 10, 0, 2}},
    /* 7 OPEN DOORS */
    {{84, 0, 0, 74, 0, 0, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 43, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 185, 190, 195, 72, 0, 0, 187, 192, 197, 74, 0, 0, 190, 195, 200, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 36, 0, 0, 166, 46, 0, 0, 0, 0, 0, 37, 0, 0, 0, 84, 0, 0, 74, 0, 0, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 43, 0, 0, 36, 0, 0, 0, 36, 0, 38, 0, 40, 0, 185, 190, 195, 72, 0, 0, 187, 192, 197, 74, 0, 0, 190, 195, 200, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 36, 0, 0, 166, 46, 0, 0, 0, 36, 0, 38, 0, 0, 0, 84, 0, 0, 74, 0, 0, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 84, 0, 0, 74, 0, 0, 79, 0, 77, 0, 0, 0, 0, 0, 0, 0, 43, 0, 0, 45, 0, 0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 185, 190, 67, 0, 0, 187, 192, 69, 0, 0, 190, 195, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 164, 42, 0, 42, 0, 166, 42, 0, 164, 42, 0, 42, 0, 42, 0, 166, 42, 0, 42, 0, 84, 0, 0, 74, 0, 0, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 43, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 185, 190, 67, 0, 0, 187, 192, 69, 0, 0, 190, 195, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 36, 0, 0, 166, 46, 0, 0, 0, 0, 0, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 185, 190, 195, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 84, 0, 0, 74, 0, 0, 77, 0, 79, 0, 0, 77, 0, 0, 74, 0, 41, 0, 0, 43, 0, 0, 36, 0, 38, 0, 0, 36, 0, 0, 40, 0, 185, 190, 67, 0, 0, 187, 192, 69, 0, 0, 190, 195, 72, 0, 192, 197, 74, 0, 0, 190, 195, 72, 0, 0, 187, 192, 69, 0, 164, 42, 0, 42, 0, 166, 42, 0, 42, 0, 164, 42, 0, 42, 41, 166, 42, 0, 173, 42, 0},
     {{16, 16, 16, 16}, {16, 16, 16, 16}, {32, 16, 16, 16}, {16, 16, 16, 16}, {16, 16, 16, 16}, {16, 16, 16, 16}},
     {{{0}, {2}, {4}}, {{0}, {3}, {4}}, {{0}, {2}, {4}}, {{0}, {2}, {4, 2, 3, 2}}},
     {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}, {1, 1, 4}},
     {P_MORE + 9, P_FMBASS, P_EP, P_KIT},
     {10, 10, 10, 10},
     {127, 127, 127, 127},
     {76, 76, 76, 76},
     {122, 88, 88, 78},
     {60, 56},
     {{0, 0, 31}, {0, 0, 8}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {0, 127, 0, 127}, {127, 0, 127, 0}, {0, 127, 127, 127}, {127, 127, 0, 127}, {70, 90, 70, 100}}, {{0, 0, 0, 0}, {1, 1, 1, 0}, {1, 0, 0, 0}, {0, 0, 1, 0}, {2, 0, 2, 0}, {6, 0, 6, 0}}, {{64, 64, 64, 64}, {66, 66, 66, 64}, {61, 61, 61, 64}, {68, 68, 68, 64}, {69, 69, 69, 64}, {76, 64, 64, 64}}, {{0, 0, 0, 0}, {8, 0, 0, 0}, {0, 0, 95, 0}, {14, 0, 0, 0}, {0, 0, 12, 0}, {31, 0, 31, 31}}},
     {{{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{104, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{114, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {5, 0, 0, 0, 0}, {3, 0, 1, 0, 0}, {4, 0, 2, 3, 0}, {6, 0, 3, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TUPL, 2, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 1, 3, 0, 0, 0}},
     3,
     0,
     {44, 24, 2, 1},
     {-12, 0},
     {20, 20, 1, 2}},
    /* 8 WALKER */
    {{70, 72, 74, 77, 79, 82, 84, 46, 0, 0, 0, 0, 41, 0, 0, 188, 193, 70, 190, 195, 72, 36, 0, 0, 0, 37, 0, 0, 0, 36, 0, 0, 0, 37, 0, 0, 0, 70, 72, 74, 77, 79, 82, 84, 86, 89, 46, 0, 0, 46, 0, 41, 0, 0, 188, 193, 70, 190, 195, 72, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 70, 72, 74, 77, 79, 43, 0, 0, 0, 0, 48, 0, 0, 192, 197, 74, 190, 195, 72, 164, 42, 0, 0, 0, 166, 42, 0, 0, 36, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 74, 77, 79, 82, 84, 86, 89, 48, 0, 0, 0, 43, 0, 0, 0, 190, 195, 72, 192, 197, 74, 195, 200, 77, 192, 197, 74, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 42, 0, 36, 0, 166, 42, 0, 0, 41, 84, 89, 82, 46, 0, 0, 0, 0, 0, 0, 0, 188, 193, 70, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 70, 72, 74, 77, 79, 82, 84, 86, 89, 91, 46, 0, 48, 0, 53, 0, 41, 0, 188, 193, 70, 190, 195, 72, 192, 197, 74, 195, 200, 77, 164, 42, 0, 0, 0, 166, 42, 0, 0, 0, 164, 42, 0, 41, 0, 166, 42, 0, 45, 0},
     {{7, 8, 2, 16}, {9, 8, 2, 16}, {5, 8, 2, 16}, {7, 8, 4, 16}, {3, 8, 1, 16}, {10, 8, 4, 16}},
     {{{0, 0, 1, 0, 0, 2}, {4}, {4, 2, 3, 3, 5}}, {{0}, {3}, {4, 3}}, {{3}, {4}, {2}}, {{0}, {2}, {4, 1, 2, 1}}},
     {{6, 1, 5}, {1, 1, 2}, {1, 1, 1}, {1, 1, 4}},
     {P_MORE + 8, P_SUB, P_ORGAN, P_KIT},
     {120, 10, 10, 10},
     {127, 127, 127, 127},
     {32, 32, 10, 76},
     {114, 84, 88, 70},
     {72, 58},
     {{0, 0, 31}, {0, 0, 8}, {0, 0, 31}, {0, 0, 31}},
     {{{127, 127, 127, 127}, {127, 127, 0, 0}, {60, 127, 127, 90}, {127, 0, 127, 0}, {0, 127, 127, 127}, {127, 127, 60, 127}}, {{5, 0, 0, 0}, {0, 0, 0, 0}, {2, 0, 0, 0}, {4, 0, 0, 0}, {3, 0, 0, 0}, {6, 0, 6, 0}}, {{64, 64, 64, 64}, {62, 62, 62, 64}, {67, 67, 67, 64}, {69, 69, 69, 64}, {59, 59, 59, 64}, {76, 64, 64, 64}}, {{0, 0, 0, 0}, {8, 0, 0, 0}, {0, 0, 95, 0}, {14, 0, 0, 0}, {0, 0, 12, 0}, {31, 0, 0, 31}}},
     {{{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}, {{94, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{64, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 64, 64, 64},
     {{1, 0, 0, 0, 0}, {2, 0, 0, 0, 0}, {5, 1, 0, 0, 0}, {3, 0, 1, 0, 0}, {4, 0, 2, 3, 0}, {6, 0, 2, 5, 0}},
     {{R_PTRN, 3, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TUPL, 2, W_SEQ, 0, 0, 0, 0, 0, 0, 0}, {R_TRANS, 4, W_ROUTE, 3, 0, 1, 2, 0, 0, 0}},
     3,
     0,
     {36, 28, 1, 1},
     {-16, 0},
     {14, 14, 5, 2}},
    /* 9 HELL 2 */
    {{78, 83, 88, 0, 0, 0, 74, 81, 0, 0, 0, 0, 0, 76, 71, 66, 0, 0, 0, 0, 83, 0, 0, 36, 0, 0, 0, 0, 0, 0, 43, 0, 0, 0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 185, 190, 195, 72, 0, 0, 0, 36, 0, 0, 0, 0, 37, 0, 0, 38, 0, 0, 0, 0, 45, 41, 0, 0, 78, 0, 0, 83, 0, 0, 0, 76, 81, 0, 0, 0, 0, 90, 0, 0, 0, 0, 0, 36, 0, 0, 42, 0, 0, 0, 38, 43, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 190, 195, 200, 78, 0, 0, 0, 0, 0, 0, 0, 164, 46, 0, 0, 38, 0, 0, 0, 45, 43, 0, 0, 0, 0, 164, 38, 0, 0, 0, 0, 0, 71, 0, 78, 0, 76, 0, 0, 0, 0, 0, 0, 83, 0, 0, 36, 0, 0, 0, 43, 0, 0, 36, 0, 0, 0, 0, 0, 0, 187, 192, 197, 74, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 42, 0, 38, 0, 0, 36, 0, 0, 0, 37, 0, 0, 66, 71, 76, 81, 86, 90, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 88, 83, 78, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 42, 43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 190, 195, 200, 78, 0, 0, 0, 0, 0, 0, 0, 0, 180, 185, 190, 67, 0, 0, 0, 0, 0, 0, 0, 0, 0, 164, 46, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 45, 43, 41, 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 90, 0, 0, 0, 0, 0, 0, 78, 0, 0, 0, 0, 0, 0, 83, 0, 0, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 182, 187, 192, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 185, 190, 195, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 81, 0, 0, 76, 0, 0, 83, 78, 0, 0, 0, 0, 88, 0, 0, 36, 0, 0, 0, 0, 43, 0, 0, 0, 0, 42, 0, 0, 0, 0, 0, 0, 0, 38, 0, 187, 192, 197, 74, 0, 0, 0, 0, 190, 195, 200, 78, 0, 0, 0, 0, 0, 36, 0, 0, 45, 0, 38, 0, 0, 0, 41, 38, 0, 44, 0, 0},
     {{23, 19, 13, 17}, {19, 19, 19, 19}, {14, 14, 21, 14}, {31, 29, 17, 31}, {23, 17, 23, 21}, {15, 20, 11, 15}},
     {{{0}, {4}, {4, 2, 3, 2, 6, 6, 4, 3, 6, 6, 6, 2, 4}}, {{0}, {4}, {4, 3, 3}}, {{0}, {4}, {4, 2, 3}}, {{0}, {2}, {4, 2, 3, 2, 4}}},
     {{1, 1, 13}, {1, 1, 3}, {1, 1, 3}, {1, 1, 5}},
     {P_MORE + 0, P_FMBASS, P_MORE + 1, P_KIT},
     {10, 10, 10, 10},
     {112, 127, 127, 118},
     {76, 76, 53, 76},
     {114, 84, 88, 78},
     {74, 48},
     {{7, 12, 8}, {0, 0, 12}, {5, 0, 12}, {6, 0, 10}},
     {{{112, 127, 127, 118}, {127, 127, 127, 127}, {76, 76, 127, 64}, {127, 0, 90, 0}, {0, 127, 0, 90}, {44, 64, 64, 40}}, {{0, 0, 0, 0}, {1, 0, 1, 0}, {2, 1, 0, 0}, {6, 0, 6, 6}, {5, 5, 0, 0}, {3, 0, 3, 3}}, {{64, 64, 64, 64}, {66, 66, 66, 64}, {67, 67, 67, 64}, {60, 60, 60, 64}, {70, 70, 70, 64}, {71, 64, 71, 64}}, {{236, 0, 160, 192}, {0, 0, 0, 0}, {191, 31, 0, 0}, {223, 0, 191, 0}, {127, 159, 0, 12}, {255, 240, 0, 174}}},
     {{{127, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{104, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{64, 64}, {64, 64}, {64, 64}, {64, 64}, {64, 64}}, {{127, 64}, {64, 64}, {64, 84}, {64, 64}, {64, 64}}},
     {127, 104, 64, 94},
     {{1, 0, 0, 0, 0}, {5, 0, 0, 1, 0}, {2, 1, 1, 1, 1}, {4, 0, 3, 2, 0}, {3, 0, 2, 0, 0}, {6, 0, 4, 5, 0}},
     {{R_PTRN, 2, W_ROUTE, 6, 0, 1, 3, 2, 4, 5}, {R_TRANS, 2, W_ROUTE, 5, 0, 2, 0, 3, 1, 0}, {R_TUPL, 2, W_ROUTE, 5, 0, 1, 2, 0, 5, 0}},
     3,
     0,
     {32, 32, 2, 0},
     {0, 0},
     {10, 10, 0, 2}}};
/* the cycles that were others up to N 0.15 */
static const struct {
  uint8_t mem, part, cyc[3][CYCN], clen[3];
} SONG_WAS[] = {
    {1, 0, {{0}, {4}, {4, 2, 2, 3, 2, 2, 3, 2, 4, 2, 2, 3, 2, 2, 3, 2}}, {1, 1, 16}},
    {1, 1, {{0}, {4}, {4, 2, 2, 3, 2, 2, 3, 2, 4, 2, 2, 3, 2, 2, 3, 2}}, {1, 1, 16}},
    {3, 0, {{0}, {4}, {4, 3, 3}}, {1, 1, 3}},
    {3, 1, {{0}, {2}, {4, 3}}, {1, 1, 2}},
    {3, 2, {{0}, {4}, {3, 2}}, {1, 1, 2}},
    {4, 0, {{0, 0, 0, 0, 4, 0, 0, 4, 4, 4, 4, 0}, {3}, {3, 3, 3, 3, 4, 3, 3, 4, 6, 6, 6, 6}}, {12, 1, 12}}};
static void song_pat(int i, int at, pat_t *P) { /* memory i's pattern at, 0..23 */
  const uint8_t *b = SONG(i).note;
  for (int c = 0; c <= at; c++) {
    int n = SONG(i).len[c / TRACKS][c % TRACKS];
    P->len = (uint8_t)n;
    for (int s = 0; s < PSTEPS; s++) {
      int more = s < n;
      for (int j = 0; j < 4; j++) {
        int v = more ? *b++ : 0;
        P->note[s][j] = (uint8_t)(v & 127);
        more = v >> 7;
      }
    }
  }
}
static void demo_groups_in(int i, pat_t (*G)[TRACKS]) { /* memory i's groups b..f, from a */
  for (int c = TRACKS; c < VCELLS * TRACKS && !demo_was(); c++) {
    song_pat(i, c, &G[c / TRACKS][c % TRACKS]);
  }
  if (!demo_was()) {
    return;
  }
  for (int c = 1; c < VCELLS; c++) {
    for (int t = 0; t < TRACKS; t++) {
      G[c][t] = G[0][t];
      x_do(&G[c][t], &DEMO_X[demo_at(i)][c - 1][t][0]);
      x_do(&G[c][t], &DEMO_X[demo_at(i)][c - 1][t][1]);
    }
  }
}
static void cyc_set(pas_t *S, int c, int n, const uint8_t *v);
static void demo_part(int i, int t, patch_t *pp, pas_t *ps, pat_t *pt) {
  if (!demo_was()) {
    const song_t *W = &SONG(i);
    *pp = W->snd[t] == P_KIT ? DRUM_INIT : W->snd[t] >= P_MORE ? SONG_P[W->snd[t] - P_MORE] : DEMO_P[W->snd[t]];
    if (W->snd[t] == P_KIT) {
      pp->p[PG_MAIN][0] = W->kit[0], pp->p[PG_MAIN][1] = W->kit[1];
    }
    song_pat(i, t, pt);
    ps->k[0] = W->order[t], ps->k[1] = W->dens[t], ps->k[3] = (uint8_t)(W->level[t] ^ 100), ps->rate = W->rate[t]; /* (LEVEL0) */
    for (int c = 0; c < 3; c++) {
      cyc_set(ps, c, W->clen[t][c], W->cyc[t][c]);
    }
    for (int w = 0; w < (int)(sizeof SONG_WAS / sizeof SONG_WAS[0]) && demo_old; w++) {
      for (int c = 0; c < 3 && SONG_WAS[w].mem == i && SONG_WAS[w].part == t; c++) {
        cyc_set(ps, c, SONG_WAS[w].clen[c], SONG_WAS[w].cyc[c]);
      }
    }
    return;
  }
  i = demo_at(i);
  const part_t *D = &DEMOS[i][t];
  if (D->snd == P_KIT) {
    *pp = DRUM_INIT;
    pp->p[PG_MAIN][0] = KIT_SET[i][0], pp->p[PG_MAIN][1] = KIT_SET[i][1];
  } else {
    *pp = DEMO_P[D->snd];
  }
  for (int s = 0; s < D->len; s++) {
    for (int j = 0; j < D->poly; j++) {
      pt->note[s][j] = D->note[s * D->poly + j];
    }
  }
  pt->len = D->len, ps->k[0] = D->order, ps->k[1] = D->dens, ps->rate = D->rate;
  for (int c = 0; c < 3; c++) {
    cyc_set(ps, c, D->cyc[c].len, D->cyc[c].v);
  }
}


#define STORE_MAGIC 0x43594336u /* "CYC6" */
#define STORE_CYC5 0x43594335u  /* N 0.8: up to mem_auto */
#define STORE_CYC4 0x43594334u  /* N 0.4 .. 0.7: one pattern a part, 4 bytes a step (pas4_t) */
#define STORE_CYC3 0x43594333u  /* N 0.3: a level a byte (store3_t) */
#define STORE_CYC2 0x43594332u  /* N 0.1 and 0.2: the same as that up to mem_condm */
#define CYC_BYTES ((3 * CYCN * 3 + 7) / 8)
typedef struct { /* a part's numbers in a memory: pas_t, the levels 3 bits each */
  uint8_t k[4], cyc[CYC_BYTES], clen[3], oct, rate;
} pasm_t;
typedef struct { /* the same in CYC4 */
  uint8_t note[PSTEPS][4], len;
  pasm_t m;
} pas4_t;
typedef struct { /* and in CYC3 */
  uint8_t note[PSTEPS][4], len, k[4], cyc[3][CYCN], clen[3], oct, rate;
} pas3_t;
/* a memory's patterns, all six groups, one after another, each only as long as it is: a byte a note, bit 7: another of
 * the same step follows; a rest one byte, 0 */
#define NOTES_MAX 516
struct store_s {
  uint32_t magic;
  uint8_t slot;
  uint8_t outmode; /* 0 LINE (normal audio), 1 MOD (+12 dB, limited, full scale): for a modular rig */
  uint8_t snap_bar; /* SNAP: a snapshot comes in 0 at once, 1 at the next bar */
  uint8_t wheel;    /* up to N 0.26, 1: the mod wheel and after-touch were X and Y. Now 0 */
  patch_t mem_patch[8][TRACKS]; /* a memory: three tracks, each its sound */
  pasm_t mem_pas[8][TRACKS];    /* and its numbers */
  uint8_t mem_note[8][NOTES_MAX]; /* (these two take the place of CYC4's pas4_t) */
  uint8_t clk[4]; /* TEMPO (seq_bpm()) (RATE: each track's) SYNC, 0..127; 0 (AUTORST up to N 0.10) */
  uint8_t range[4]; /* N 0.10 .. 0.15's TEMPO RANGE, one for all (now mem_rng, and 0 here); and whose factory memories are in: 1 N 0.14's, 2 N 0.15's, 3 N 0.16's. All 0 before N 0.10 (0.2 had Markov's tempos) */
  cond_t mem_cond[8];
  uint8_t mem_xy[8][2];
  snap_t mem_snap[8][SNAPS];
  uint8_t mem_condm[8][TRACKS][2]; /* how far X and Y move MKV's CHANCE */
  uint8_t mem_var[8][VAR_BYTES];   /* var_bits() */
  uint8_t mem_len[8][VCELLS][TRACKS]; /* the patterns' lengths; from here on new in CYC5 */
  uint8_t mem_var2[8][VAR2_BYTES];
  uint8_t mem_auto[8][2]; /* COND's AUTO: RANGE X, Y 6 bits each, EVERY 3, on 1. From here on new in CYC6 */
  uint8_t mem_show[8][SHOWS + 1]; /* N 0.9 .. 0.26's SHOW: left as it is */
  uint8_t mem_shuf[8][2];         /* SHUF's draw */
  uint8_t mem_swph[8][TRACKS][2]; /* SWING, the same four times, and 0 (up to N 0.10 each part's, and its PHASE); the first 0: X2_ON at twice the TEMPO; the next two, with bit 7 (PHASE had none): SNAP by itself, WAY | EVERY << 2, and LAST - 1; 0: SEQ OFF 6 */
  uint8_t mem_rng[8][3]; /* TEMPO RANGE: LOW, HIGH (BPM from TEMPO, ^ 10), BY and EVERY (^ 2) << 4. From here on new in N 0.16 (the same CYC6, longer) */
  uint8_t mem_ctr[8][2]; /* the middle of AUTO's box, ^ 64 */
};
typedef struct { /* the store of N 0.3: read once, then it is the new one */
  uint32_t magic;
  uint8_t head[4];
  patch_t mem_patch[8][TRACKS];
  pas3_t mem_pas[8][TRACKS];
  uint8_t rest[4 + 4 + 8 * sizeof(cond_t) + 16 + 8 * SNAPS * sizeof(snap_t)]; /* clk .. mem_snap, the same in both */
  uint8_t mem_condm[8][TRACKS][2];
} store3_t;
static union {
  struct store_s s;
  store3_t s3;
} store_u;
#define store (store_u.s)
#define OFF(type, field) __builtin_offsetof(type, field)
_Static_assert(OFF(struct store_s, mem_condm) - OFF(struct store_s, clk) == sizeof store_u.s3.rest && sizeof(store3_t) == 11808, "the store of N 0.3");
_Static_assert(OFF(struct store_s, clk) - OFF(struct store_s, mem_pas) == 8 * TRACKS * sizeof(pas4_t) && OFF(struct store_s, mem_len) == 11584, "the store of N 0.4 .. 0.7");
_Static_assert(OFF(struct store_s, mem_auto) == 12040, "the store of N 0.8");
_Static_assert(OFF(struct store_s, mem_rng) == 12208, "the store of N 0.9 .. 0.15");
_Static_assert(sizeof store <= SETTINGS_MAX, "the store does not fit the FM-1's settings");
static const uint8_t CLK_INIT[4] = {51, 32, 0, 0}; /* 120 BPM, 1/8, INT */
/* the factory memories' MKV: the melodies go, the drums never do. RATIO CHANCE STAY */
static const mk_t DEMO_MK[9][TRACKS] = {
    {{0, 7, 10}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}},  {{0, 10, 10}, {0, 0, 0}, {3, 8, 6}, {0, 0, 0}},
    {{0, 12, 14}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {{5, 12, 8}, {0, 0, 0}, {0, 8, 8}, {0, 0, 0}},
    {{7, 14, 12}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {{7, 16, 14}, {0, 8, 6}, {0, 0, 0}, {0, 0, 0}},
    {{0, 12, 8}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}},  {{0, 10, 10}, {0, 0, 0}, {2, 6, 0}, {0, 0, 0}},
    {{0, 9, 12}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}},
};
/* the factory memories (DEMOS): four parts, the last the drums. With factory_old 1: N 0.1's, all with one
 * phrase and a chip figure on part 4 */
static const uint8_t FLAT[3] = {0, 2, 2};
static void cyc_set(pas_t *S, int c, int n, const uint8_t *v) {
  S->clen[c] = (uint8_t)n, S->to[c] = (uint8_t)c, S->flat[c] = FLAT[c];
  for (int i = 0; i < CYCN; i++) {
    S->cyc[c][i] = i < n ? v[i] : 2;
  }
}

static void bits_put(uint8_t *b, int *at, int n, int v) { /* n bits at bit *at, the low one first */
  for (int i = 0; i < n; i++, ++*at) {
    b[*at >> 3] = (uint8_t)((b[*at >> 3] & ~(1u << (*at & 7))) | (unsigned)(v >> i & 1) << (*at & 7));
  }
}
static int bits_get(const uint8_t *b, int *at, int n) {
  int v = 0;
  for (int i = 0; i < n; i++, ++*at) {
    v |= (b[*at >> 3] >> (*at & 7) & 1) << i;
  }
  return v;
}
static void pas_pack(pasm_t *D, const pas_t *P) {
  int at = 0;
  D->oct = P->oct, D->rate = P->rate;
  for (int k = 0; k < 4; k++) {
    D->k[k] = P->k[k];
  }
  D->cyc[CYC_BYTES - 1] = 0;
  for (int c = 0; c < 3; c++) {
    D->clen[c] = P->clen[c];
    for (int i = 0; i < CYCN; i++) {
      bits_put(D->cyc, &at, 3, lv_ok(P->to[c], P->cyc[c][i]));
    }
  }
}
static void pas_unpack(pas_t *P, const pasm_t *D) {
  int at = 0;
  P->oct = D->oct, P->rate = D->rate;
  for (int k = 0; k < 4; k++) {
    P->k[k] = D->k[k];
  }
  for (int c = 0; c < 3; c++) {
    P->clen[c] = D->clen[c], P->to[c] = (uint8_t)c, P->flat[c] = FLAT[c]; /* (and then tone_bits()) */
    for (int i = 0; i < CYCN; i++) {
      P->cyc[c][i] = (uint8_t)bits_get(D->cyc, &at, 3);
    }
  }
}

static int step_notes(const uint8_t *N) { /* the notes a step takes of the memory's: a rest 1 */
  return 1 + (N[0] && N[1]) + (N[0] && N[2]) + (N[0] && N[3]);
}
static int pat_notes(const pat_t *P) {
  int n = 0;
  for (int s = 0; s < P->len && s < PSTEPS; s++) {
    n += step_notes(P->note[s]);
  }
  return n;
}
static void pats_pack(int i, pat_t (*G)[TRACKS]) { /* memory i's (they fit: notes_full()) */
  int at = 0;
  uint8_t *b = store.mem_note[i];
  for (int c = 0; c < VCELLS * TRACKS; c++) {
    const pat_t *P = &G[c / TRACKS][c % TRACKS];
    int s = 0;
    for (; s < P->len && s < PSTEPS && at + step_notes(P->note[s]) <= NOTES_MAX; s++) {
      const uint8_t *N = P->note[s];
      b[at] = N[0];
      for (int j = 1; j < 4 && N[0]; j++) {
        if (N[j]) {
          b[at++] |= 128;
          b[at] = N[j];
        }
      }
      at++;
    }
    store.mem_len[i][c / TRACKS][c % TRACKS] = (uint8_t)s;
  }
  while (at < NOTES_MAX) {
    b[at++] = 0;
  }
}
static void pats_unpack(int i, pat_t (*G)[TRACKS]) {
  int at = 0;
  const uint8_t *b = store.mem_note[i];
  for (int c = 0; c < VCELLS * TRACKS; c++) {
    pat_t *P = &G[c / TRACKS][c % TRACKS];
    int n = store.mem_len[i][c / TRACKS][c % TRACKS];
    n = n > PSTEPS ? 0 : n;
    P->len = 0;
    for (int s = 0; s < PSTEPS; s++) {
      int more = s < n;
      for (int j = 0; j < 4; j++) {
        int v = more && at < NOTES_MAX ? b[at++] : 0;
        P->note[s][j] = (uint8_t)(v & 127);
        more = v >> 7;
      }
    }
    P->len = (uint8_t)n;
  }
}

static inline int32_t clamp(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

static uint8_t factory_old; /* the factory as an earlier N had it, for migrate(): 1 N 0.1 (a chip figure on part 4), 2 N 0.2
                             * (no MKV); 0 this one */
static mk_t factory_mk(int i, int t) {
  static const mk_t NO = {0, 0, 0};
  return factory_old ? NO : demo_was() ? DEMO_MK[demo_at(i & 7)][t] : SONG(i & 7).mk[t];
}
static void factory_track(int i, int t, patch_t *pp, pas_t *ps, pat_t *pt) {
  static const uint8_t LEAD[8] = {60, 63, 65, 67, 70, 72, 70, 67}, BASS[4] = {36, 36, 43, 41};
  static const uint8_t CH[4][3] = {{60, 63, 67}, {58, 62, 65}, {56, 60, 63}, {55, 58, 62}};
  static const uint8_t CHIP[6] = {72, 75, 79, 84, 82, 79};
  static const uint8_t D0[5] = {0, 0, 1, 0, 2}, A0[3] = {3, 1, 2}, X0[4] = {4, 1, 2, 1};
  static const uint8_t D1[3] = {1, 0, 0}, A1[2] = {2, 4}, X1[3] = {4, 2, 3};
  static const uint8_t D2[1] = {3}, A2[1] = {4}, X2[2] = {2, 1};
  static const uint8_t D3[1] = {0}, A3[2] = {0, 1}, X3[5] = {4, 0, 1, 2, 0};
  i &= 7;
  for (int s = 0; s < PSTEPS; s++) {
    for (int j = 0; j < 4; j++) {
      pt->note[s][j] = 0;
    }
  }
  ps->k[0] = 0, ps->k[1] = 127, ps->k[2] = 64, ps->k[3] = 0, ps->oct = 4;
  if (factory_old != 1) {
    demo_part(i, t, pp, ps, pt);
  } else if (t == 0) { /* N 0.1 */
    *pp = FACTORY[i];
    for (int s = 0; s < 8; s++) {
      pt->note[s][0] = LEAD[s];
    }
    pt->len = 8, ps->k[0] = (uint8_t)(i % O_SHUF * 22 + 10), ps->k[1] = 114, ps->rate = 32; /* 1/8 */
    cyc_set(ps, C_DUR, 5, D0), cyc_set(ps, C_ART, 3, A0), cyc_set(ps, C_ACC, 4, X0);
  } else if (t == 1) {
    *pp = FACTORY[2]; /* VA bass */
    for (int s = 0; s < 4; s++) {
      pt->note[s][0] = BASS[s];
    }
    pt->len = 4, ps->rate = 32;
    cyc_set(ps, C_DUR, 3, D1), cyc_set(ps, C_ART, 2, A1), cyc_set(ps, C_ACC, 3, X1);
  } else if (t == 2) {
    *pp = FACTORY[4]; /* additive organ: chords */
    for (int s = 0; s < 4; s++) {
      for (int j = 0; j < 3; j++) {
        pt->note[s][j] = CH[s][j];
      }
    }
    pt->len = 4, ps->rate = 10; /* 1/4 */
    cyc_set(ps, C_DUR, 1, D2), cyc_set(ps, C_ART, 1, A2), cyc_set(ps, C_ACC, 2, X2);
  } else {
    *pp = FACTORY[6]; /* chip */
    for (int s = 0; s < 6; s++) {
      pt->note[s][0] = CHIP[s];
    }
    pt->len = 6, ps->k[0] = 70, ps->k[1] = (uint8_t)(50 + i * 8), ps->rate = 70; /* RAND, 1/16 */
    cyc_set(ps, C_DUR, 1, D3), cyc_set(ps, C_ART, 2, A3), cyc_set(ps, C_ACC, 5, X3);
  }
  pp->chord = 0; /* each step its own notes */
}

static void snap_take(snap_t *N, const pas_t *S, const mk_t *K, int x, int y) { /* the four parts S as they are */
  for (int t = 0; t < TRACKS; t++) {
    uint8_t *v = N->v[t];
    v[0] = S[t].k[0], v[1] = S[t].k[1], v[2] = S[t].k[2], v[3] = S[t].rate, v[4] = S[t].oct;
    for (int c = 0; c < 3; c++) {
      v[5 + c] = S[t].clen[c];
    }
    mk_pack(v + 4, v + 5, &K[t]);
  }
  N->x = (uint8_t)(x | 128), N->y = (uint8_t)y;
}

/* a factory memory's conducting and its first four snapshots, from its parts S: 1 as it is, 2 sparse, 3 turned
 * round (REV, PEND), 4 busy */
static void factory_play(const pas_t *S, const mk_t *K, cond_t *C, uint8_t (*CM)[2], snap_t *N) {
  for (int t = 0; t < TRACKS; t++) {
    for (int v = 0; v < V_COUNT; v++) {
      C->a[t][v][0] = C->a[t][v][1] = 64;
    }
    CM[t][0] = 64, CM[t][1] = K[t].chance ? 127 : 64; /* Y: the figures, from none to all the time */
  }
  C->a[0][V_DENS][0] = 127, C->a[0][V_ACC][1] = 100; /* X: the lead and the chip fuller, the chords thinner */
  C->a[1][V_ART][1] = 110;                          /* Y: louder, longer, the chip faster */
  C->a[2][V_DENS][0] = 24, C->a[2][V_ACC][1] = 40;
  C->a[3][V_DENS][0] = 127, C->a[3][V_TIME][1] = 90;
  if (factory_old != 1) { /* the drums stay in time: Y tunes them, up to 6 semitones */
    C->a[3][V_TIME][1] = 64, C->a[3][V_TRANS][1] = 80;
  }
  for (int i = 0; i < SNAPS; i++) {
    snap_take(&N[i], S, K, 64, 64);
    N[i].x = i < 4 ? N[i].x : 64; /* (5..16: empty) */
  }
  N[1].v[0][1] = 64, N[1].v[2][1] = 50, N[1].v[3][1] = 26;
  N[2].v[0][0] = 32, N[2].v[1][0] = 53, N[2].v[3][2] = 52; /* the lead REV, the bass PEND, the chip an octave down */
  N[3].v[0][1] = 127, N[3].v[0][3] = 70, N[3].v[3][1] = 120, N[3].v[3][3] = 120; /* 1/16 and 1/32 */
  if (factory_old != 1) { /* drums: half the steps; tuned down; all of them at 1/32 */
    N[1].v[3][1] = 64, N[1].v[2][1] = S[2].k[1];
    N[3].v[3][1] = 127, N[3].v[3][3] = N[3].v[0][3] = 120;
    for (int t = 0; t < TRACKS; t++) { /* 3: every pattern backward (from an urn, by lot, walking: as it is) */
      N[2].v[t][0] = m_order(S[t].k[0]) == O_SEQ ? 32 : m_order(S[t].k[0]) == O_REV ? 10 : S[t].k[0];
      N[2].v[t][2] = S[t].k[2];
    }
  }
  for (int t = 0; t < TRACKS; t++) { /* 2: no figures; 4: many */
    mk_t none = K[t], many = K[t];
    none.chance = 0;
    if (many.chance) {
      many.chance = 25, many.stay = 19;
    }
    mk_pack(N[1].v[t] + 4, N[1].v[t] + 5, &none);
    mk_pack(N[3].v[t] + 4, N[3].v[t] + 5, &many);
  }
}

static void song_play(int i, const pas_t *S, const mk_t *K, cond_t *C, uint8_t (*CM)[2], snap_t *N) { /* after factory_play() */
  const song_t *W = &SONG(i);
  if (demo_was()) {
    return;
  }
  for (int t = 0; t < TRACKS; t++) {
    for (int v = 0; v < V_COUNT; v++) {
      C->a[t][v][0] = W->cond[t][v][0], C->a[t][v][1] = W->cond[t][v][1];
    }
    CM[t][0] = 64, CM[t][1] = W->yt[t];
  }
  for (int n = 0; n < 6; n++) {
    const uint8_t *P = W->snap[n];
    snap_take(&N[n], S, K, 64, 64);
    for (int t = 0; t < TRACKS; t++) {
      uint8_t *v = N[n].v[t];
      int u = W->cell[R_TUPL][P[3]][t];
      mk_t k = {(uint8_t)(u >> 5), (uint8_t)(u & 31), K[t].stay};
      v[1] = W->cell[R_DENS][P[1]][t], v[2] = W->cell[R_TRANS][P[2]][t];
      v[7] = P[4] ? 1 : v[7]; /* (ACC at its first level: no rests) */
      mk_pack(v + 4, v + 5, &k);
      if (t < 3) {
        v[0] = (uint8_t)((v[0] & 127) | (P[0] >> t & 1) << 7);
      }
    }
  }
}

/* the three tracks playing: loop() writes them, audio() reads them. The panel edits one, cur_trk: "patch" and
 * "pas" are that one's */
static patch_t tp[TRACKS];
static pas_t tps[TRACKS];
static pat_t grp[VCELLS][TRACKS]; /* PTRN: the parts' patterns, six groups; loop() writes them. One not kept is empty */
static volatile uint8_t pt_on;    /* the group playing, 0..5: audio() (and loop() where nothing changes by it) */
#define PT(t) (&grp[pt_on][t])
static uint8_t cur_trk;
#define patch (tp[cur_trk])
#define pas (tps[cur_trk])
static mk_t mkp[TRACKS];                     /* each part's MKV */
static cond_t cond;                          /* the memory's conducting, */
static uint8_t condm[TRACKS][2];             /* of MKV's CHANCE too, */
#define TROWS 2
static const uint8_t TONE_AT[TROWS] = {2, 0}; /* at first CUTOFF and OSC's KNOB1 */
static uint8_t tone_to[TRACKS][TROWS]; /* and of two of OSC's knobs: which, 0..3, never the same two */
static uint8_t tone_m[TRACKS][TROWS][2];
#define V_ROWS (V_ALL + TROWS)
static uint8_t *cond_p(int t, int v, int a) { return v >= V_ALL ? &tone_m[t][v - V_ALL][a] : v == V_MKV ? &condm[t][a] : &cond.a[t][v][a]; }
static void tone_none(void) {
  for (int i = 0; i < TRACKS * TROWS; i++) {
    tone_to[i / TROWS][i % TROWS] = TONE_AT[i % TROWS];
    tone_m[i / TROWS][i % TROWS][0] = tone_m[i / TROWS][i % TROWS][1] = 64;
  }
}
static snap_t snaps[SNAPS];                  /* and its snapshots */
static volatile uint8_t cond_x = 64, cond_y = 64; /* loop() (a knob, a CC), or audio() when a snapshot comes in */
static volatile uint8_t snap_req;  /* loop(): the snapshot asked for, 1..16; audio(): 0 when it is in */
static volatile uint8_t snap_cur;  /* audio(): the one that came in last, 1..16; 0 none */
static volatile uint32_t snap_done; /* audio(): +1 each time one comes in */
static var_t var;                         /* the memory's VAR: loop()'s; audio() reads it */
static volatile uint32_t var_ask;         /* loop(): 3 bits a row: 1..6 the cell asked for, 7 not any more, 0 as it is; */
static volatile uint32_t var_ask_n, var_ask_done; /* +1 each time; audio(): the last one taken */
static volatile uint8_t var_pend[VROWS];  /* audio(): the cell waiting to come in, 1..6 */
static volatile uint8_t var_cur[VROWS];   /* audio(): the cell on, 1..6; 0 none */
static volatile uint8_t var_bars[VROWS];  /* audio(): the bars since the row moved */
static volatile uint8_t var_pause;        /* bit r: row r does not move by itself: loop() (a key), audio() (a snapshot) */
static volatile uint32_t var_done;        /* audio(): +1 each time a cell comes in */
static int8_t var_dir[VROWS] = {1, 1, 1, 1, 1}; /* PEND: which way */
static uint8_t auto_r[2], auto_every;     /* loop(): RANGE X Y, which of AEVERY */
static volatile uint8_t auto_on;          /* loop(): AUTO goes */
static uint8_t auto_c[2] = {64, 64};      /* loop(): the middle of its box */
static uint8_t rng[3];                    /* loop(): TEMPO RANGE, as in the store */
static volatile uint8_t tp_new;           /* loop(): another memory: the tempo is at its place at once */
static volatile uint8_t cyc_off;          /* loop(): bit t: part t plays without its cycles (CYC, a key held) */
static uint32_t auto_prng = 1, tp_prng = 1;
#define TRAIL 8
static volatile uint8_t auto_tr[TRAIL][2]; /* audio(): where X-Y was before, */
static volatile uint32_t auto_w;           /* and how often it has moved */
static uint8_t sa_way, sa_every, sa_last = SA_LAST; /* loop(): SNAP by itself: WAY, which of EVERY, LAST */
static volatile uint8_t sa_pause, sa_first; /* loop(): it rests; none is in yet: the first at the next bar (audio(): 0, one came in) */
static volatile uint8_t sa_bars, sa_part;   /* the bars since one came in; that was inside a bar, which does not count */
static int8_t sa_dir = 1;                   /* PEND: which way */
static uint32_t sa_prng = 0x9E3779B9u;      /* audio()'s draws */
static uint16_t shuf_seed;                /* loop(): SHUF's draw */
static uint8_t swing;                     /* loop(): SWING, 0..SWING_MAX */
static volatile uint8_t tempo_x = 1;      /* loop(): 2: the memory goes at twice the TEMPO (MIDI's clock out stays TEMPO's) */
static uint32_t var_cprng[VROWS] = {1, 1, 1, 1, 1}; /* and each row's own, for CHANCE */
static uint32_t var_prng = 1;             /* audio()'s draws, from the seed at RST */

static int var_get(const pas_t *P, const mk_t *K, int r) { /* a part's number, as a cell has it */
  return r == R_DENS ? P->k[1] : r == R_ORDER ? m_order(P->k[0]) : r == R_TRANS ? P->k[2] : r == R_TUPL ? K->ratio << 5 | K->chance : 0;
}
static int var_same(int r, int c) { /* cell c is what the parts have now */
  if (r == R_PTRN) { /* (the group itself, not a copy) */
    return pt_on == c && (var.there[r] >> c & 1);
  }
  for (int t = 0; t < TRACKS; t++) {
    if (var.cell[r][c][t] != var_get(&tps[t], &mkp[t], r)) {
      return 0;
    }
  }
  return var.there[r] >> c & 1;
}
static void var_find(int keep) { /* the cells the parts' numbers are in; keep: where in none, the one before */
  for (int r = 0; r < VROWS; r++) {
    int c = 0;
    while (c < VCELLS && !var_same(r, c)) {
      c++;
    }
    if (c < VCELLS && keep && var_cur[r] && var_same(r, var_cur[r] - 1)) {
      continue; /* (two alike: still the same one) */
    }
    if (c < VCELLS || !keep) {
      var_cur[r] = (uint8_t)(c < VCELLS ? c + 1 : 0);
    }
  }
}
static void var_set(int r, int t, int v) { /* a cell's number into part t */
  if (r == R_DENS) {
    tps[t].k[1] = (uint8_t)v;
  } else if (r == R_ORDER) {
    if (m_order(tps[t].k[0]) != v) {
      tps[t].k[0] = (uint8_t)(v == O_SHUF ? 127 : v * 22 + 10);
    }
  } else if (r == R_TRANS) {
    tps[t].k[2] = (uint8_t)v;
  } else if (r == R_TUPL) {
    mkp[t].ratio = (uint8_t)(v >> 5), mkp[t].chance = (uint8_t)(v & 31); /* (a figure on goes on to its end) */
  }
}
static void ptrn_in(int c);
static void var_apply(int r, int c) { /* audio(): cell c of row r, into the parts */
  for (int t = 0; t < TRACKS; t++) {
    var_set(r, t, var.cell[r][c][t]);
  }
  if (r == R_PTRN) {
    ptrn_in(c);
  }
  var_cur[r] = (uint8_t)(c + 1);
  var_bars[r] = 0;
}
static void var_none(void) { /* loop(): another memory: nothing asked for, waiting or held */
  var_ask = 0;
  for (int r = 0; r < VROWS; r++) {
    var_pend[r] = var_bars[r] = 0, var_dir[r] = 1;
  }
  var_pause = 0;
  var_find(0);
}

/* the six cells a memory begins with, from its own numbers: a as it is; the others off it by rule */
static void var_make(var_t *V, const patch_t *T, const pas_t *P, const mk_t *K) {
  static const uint8_t DEN[VCELLS][TRACKS] = {{8, 8, 8, 8}, {4, 6, 4, 6}, {2, 8, 8, 4}, {8, 3, 2, 8}, {1, 4, 1, 8}, {16, 16, 16, 16}}; /* eighths */
  static const uint8_t ORD[VCELLS][TRACKS] = {{0, 0, 0, 0}, {O_SEQ, O_SEQ, O_SEQ, O_SEQ}, {O_REV, O_REV, O_REV, O_SEQ},
                                              {O_PEND, O_SEQ, O_PEND, O_SEQ}, {O_RAND, O_SEQ, O_URN, O_SEQ}, {O_DRNK, O_PEND, O_REV, O_URN}};
  static const int8_t TRN[VCELLS][TRACKS] = {{0, 0, 0, 0}, {12, 0, 0, 0}, {5, 5, 5, 0}, {7, 7, 7, 0}, {-5, -5, -5, 0}, {12, 0, -12, 0}};
  static const uint8_t TUP[VCELLS][TRACKS] = {{0}, {0, 0, 0, 0}, {0 << 5 | 16, 0, 0, 0}, {3 << 5 | 18, 0, 0 << 5 | 12, 0},
                                              {0 << 5 | 24, 0 << 5 | 12, 5 << 5 | 14, 0}, {7 << 5 | 28, 0 << 5 | 16, 7 << 5 | 22, 0}};
  for (int r = 0; r < VROWS; r++) {
    for (int c = 0; c < VCELLS; c++) {
      for (int t = 0; t < TRACKS; t++) {
        int v = var_get(&P[t], &K[t], r), kit = T[t].engine == E_DRUM;
        if (c && r == R_DENS) {
          v = clamp(v * DEN[c][t] / 8, 0, 127);
        } else if (c && r == R_ORDER) {
          v = ORD[c][t];
        } else if (c && r == R_TRANS) {
          v = kit ? v : clamp(m_trans(v) + TRN[c][t], -24, 24) + 64;
        } else if (c && r == R_TUPL) {
          v = kit ? 0 : TUP[c][t];
        }
        V->cell[r][c][t] = (uint8_t)v;
      }
      V->route[r][c] = 0;
    }
    V->there[r] = (1 << VCELLS) - 1, V->rlen[r] = 0, V->way[r] = W_SEQ, V->every[r] = 0, V->chance[r] = MK_LV; /* (nothing by itself) */
  }
  V->take = TK_BAR;
  V->there[R_PTRN] = 1, V->ptrn = 1; /* one group, a: the others are the player's */
}
/* as bits, into a memory (put) or out of it, and in range again */
static void var_bit(uint8_t *b, int *at, int n, uint8_t *v, int put) {
  if (put) {
    bits_put(b, at, n, *v);
  } else {
    *v = (uint8_t)bits_get(b, at, n);
  }
}
static void row_bits(uint8_t *b, int *at, var_t *V, int r, int put) {
  static const uint8_t N[VROWS] = {7, 3, 7, 8, 0}; /* a number's bits */
  for (int c = 0; c < VCELLS; c++) {
    for (int t = 0; t < TRACKS; t++) {
      var_bit(b, at, N[r], &V->cell[r][c][t], put);
      if (r == R_ORDER) {
        V->cell[r][c][t] %= O_COUNT;
      }
    }
    var_bit(b, at, 3, &V->route[r][c], put);
    V->route[r][c] %= VCELLS;
  }
  var_bit(b, at, VCELLS, &V->there[r], put);
  var_bit(b, at, 3, &V->rlen[r], put);
  var_bit(b, at, 2, &V->way[r], put);
  var_bit(b, at, 3, &V->every[r], put);
  V->rlen[r] = V->rlen[r] > VCELLS ? 0 : V->rlen[r], V->every[r] %= EVERYS;
}
static void var_bits4(int i, var_t *V, int put) { /* the rows of CYC4 */
  uint8_t *b = store.mem_var[i];
  int at = 0;
  b[VAR_BYTES - 1] = put ? 0 : b[VAR_BYTES - 1];
  for (int r = R_DENS; r <= R_TUPL; r++) {
    row_bits(b, &at, V, r, put);
  }
  var_bit(b, &at, 2, &V->take, put);
  V->take %= TK_COUNT;
}
static void var_bits(int i, var_t *V, int put) { /* memory i's */
  uint8_t *b = store.mem_var2[i];
  int at = 0;
  var_bits4(i, V, put);
  b[VAR2_BYTES - 1] = put ? 0 : b[VAR2_BYTES - 1];
  row_bits(b, &at, V, R_PTRN, put);
  for (int i = 0; i < ROW_BITS + VCELLS * TRACKS * 7; i++) { /* (VEL's row: no cells. From 0.18 tone_bits()) */
    uint8_t no = 0;
    var_bit(b, &at, 1, &no, put);
  }
  var_bit(b, &at, 3, &V->ptrn, put);
  for (int t = 0; t < TRACKS; t++) {
    uint8_t as = VEL_WAS;
    var_bit(b, &at, 7, &as, put);
  }
  if (!V->ptrn || !(V->there[R_PTRN] >> (V->ptrn - 1) & 1)) { /* (never: the group on is always kept) */
    V->ptrn = 1, V->there[R_PTRN] |= 1;
  }
}
#define TONE_SIG 0x5A3C71 /* behind the four parts': they are 0.18's, not what VEL left there */
static void tone_bits(int i, int t, pas_t *P, int put) { /* what part t's cycles move, in memory i (after var_bits(): it clears them) */
  int at = ROW_BITS + TRACKS * 18, seen = 0;
  uint8_t *b = store.mem_var2[i];
  if (!put && bits_get(b, &at, 24) != TONE_SIG) {
    return;
  }
  at = ROW_BITS + t * 18;
  for (int c = 0; c < 3; c++) {
    uint8_t v = (uint8_t)((P->to[c] + C_TO - c) % C_TO), f = P->flat[c] ^ FLAT[c];
    var_bit(b, &at, 3, &v, put);
    var_bit(b, &at, 3, &f, put);
    if (put && (v | f)) { /* (all as ever: nothing) */
      int as = ROW_BITS + TRACKS * 18;
      bits_put(b, &as, 24, TONE_SIG);
    }
    P->to[c] = (uint8_t)((v + c) % C_TO), f ^= FLAT[c], P->flat[c] = f > 4 ? FLAT[c] : f;
  }
  for (int c = 0; c < 3; c++) {
    int bit = P->to[c] < C_TONE ? 1 << P->to[c] : 0;
    if (seen & bit) { /* (never: one alone moves DUR, ART or ACC) */
      P->to[0] = 0, P->to[1] = 1, P->to[2] = 2;
      break;
    }
    seen |= bit;
  }
}
static void tone_map(int i, int put) { /* MAP's rows of OSC's knobs in memory i (after its snapshots). A row 16 bits: X, Y (from none), which (from TONE_AT). 0: as at first */
  for (int r = 0; r < TRACKS * TROWS; r++) {
    int t = r / TROWS, q = r % TROWS;
    int v = ((tone_m[t][q][0] - 64) & 127) | ((tone_m[t][q][1] - 64) & 127) << 7 | (tone_to[t][q] ^ TONE_AT[q]) << 14, got = 0;
    for (int b = 0; b < 16; b++) {
      uint8_t *p = &store.mem_snap[i][b].v[r / 2][2 + (r & 1)];
      if (put) {
        *p = (uint8_t)((*p & 127) | (v >> b & 1) << 7);
      }
      got |= (*p >> 7) << b;
    }
    tone_m[t][q][0] = (uint8_t)clamp(((got & 127) + 64) & 127, 1, 127), tone_m[t][q][1] = (uint8_t)clamp(((got >> 7 & 127) + 64) & 127, 1, 127);
    tone_to[t][q] = (uint8_t)(got >> 14 ^ TONE_AT[q]);
    if (q && tone_to[t][q] == tone_to[t][0]) { /* (never) */
      tone_to[t][0] = TONE_AT[0], tone_to[t][1] = TONE_AT[1];
    }
  }
}
#define CHANCE_SIG 0x6D35A9 /* behind the rows' CHANCE, after tone_bits()'s: they are 0.21's */
static void chance_bits(int i, var_t *V, int put) { /* the rows' CHANCE in memory i (after var_bits(), as tone_bits()); all 100 %: nothing there */
  int at = ROW_BITS + TRACKS * 18 + 24, as = at + VROWS * 5, any = 0, ok = put || bits_get(store.mem_var2[i], &as, 24) == CHANCE_SIG;
  for (int r = 0; r < VROWS; r++) {
    uint8_t v = (uint8_t)(MK_LV - V->chance[r]);
    var_bit(store.mem_var2[i], &at, 5, &v, put);
    V->chance[r] = ok ? (uint8_t)(MK_LV - v) : MK_LV;
    any |= v;
  }
  if (put && any) {
    bits_put(store.mem_var2[i], &at, 24, CHANCE_SIG);
  }
}
static uint8_t page, modified;  /* UI */

/* shared between loop() (writer) and audio() (reader), or the other way round: one writer each */
static volatile uint8_t root = 60, vel = 100, gate;
static volatile uint32_t trig;    /* loop(): +1 on every new note */
static volatile int32_t bend;     /* loop(): -8192..8191 */
static volatile int32_t lfo_now;  /* audio(): the LFO, -32767..32767 */
static volatile uint32_t lfo_phase_now; /* audio(): its phase */
/* audio(): the LFO's last 2 s, as the LFO pages draw it: the lowest and highest value in each ~9 ms (a pixel),
 * so a fast LFO shows as a band, not as a slow wave that isn't there */
#define LFO_HIST 220
#define LFO_HIST_FRAMES 401 /* 2 s / 220 px */
static volatile int16_t lfo_hist_lo[LFO_HIST], lfo_hist_hi[LFO_HIST];
static volatile uint32_t lfo_hist_w; /* the next one to write: the oldest */
static volatile int32_t env_now;        /* audio(): the lead voice's envelope, 0..32768 (the ENV page shows it) */
static volatile uint8_t env_idle = 1; /* audio(): the envelope is at rest */
static volatile uint8_t modwh, after;  /* loop(): MIDI CC 1 and channel pressure, 0..127 */
/* audio() plays the notes: the keys straight, or through the arpeggiator or the sequencer. What sounds: */
static volatile uint8_t snd_note[4], snd_on[4]; /* audio(): each voice's note and gate */
static volatile uint8_t seq_play;      /* audio(): the clock runs (INT, EXT) */
/* audio(): what the last steps drew, as HOME shows them */
#define PHIST 24
static volatile uint8_t hr[TRACKS][PHIST], hn[TRACKS][PHIST];
static volatile uint16_t hh[TRACKS][PHIST]; /* the notes that sounded, bit 0 C */
static volatile uint32_t hw[TRACKS];        /* the steps so far: the next one to write */
#define ph_r hr[cur_trk]
#define ph_n hn[cur_trk]
#define ph_hit hh[cur_trk]
#define ph_w hw[cur_trk]
static volatile uint32_t rst_req, note_clk; /* loop(): +1 a reset; +1 a step (SYNC NOTE) */
static volatile uint32_t pas_seed = 0x9E3779B9u; /* loop(): the draws start from here (RST) */
static volatile uint8_t step_mask;      /* audio(): the tracks whose step sounds (bit t: voice t) */
static volatile uint8_t mk_hold;        /* loop(): bit t: a figure in part t as long as it is set */
static volatile uint8_t mk_shot[TRACKS]; /* loop(): +1 a figure asked for in that part */
static volatile uint8_t mk_shot_done[TRACKS]; /* audio(): the same when it has begun */
static volatile uint8_t mk_beat;        /* audio(): the beat of the bar, 0..3 */
static volatile uint8_t eff_ta[TRACKS], eff_tb[TRACKS]; /* audio(): each track's TIMBRE and COLOR, modulated */
static volatile uint8_t beat_led;      /* audio(): the first 6 ticks of each beat */
static volatile uint8_t eff_a, eff_b;  /* audio(): TIMBRE and COLOR with every modulation (the ADD engine follows them) */

/* ================================================================ tables */

#define WT_N 8
static int16_t WT[WT_N][257];     /* single cycles, 256 + 1 guard sample */
static int16_t ADDT[TRACKS][2][257]; /* the additive engine's cycle, a track each, double buffered */
static volatile uint8_t add_front[TRACKS];
static int add_trk; /* the track make_coef works for */
static int32_t FTAB[129];         /* filter coefficient per cutoff step, Q15 (2x oversampled) */

/* 16 harmonic amplitudes per table, Q15 */
static const int16_t HARM[WT_N][16] = {
    {32767},                                                                                    /* sine */
    {32767, 0, -3641, 0, 1311, 0, -669, 0, 405, 0, -271, 0, 194, 0, -146, 0},                    /* triangle */
    {32767, 16384, 10922, 8192, 6553, 5461, 4681, 4096, 3641, 3277, 2979, 2731, 2521, 2341, 2185, 2048}, /* saw */
    {32767, 0, 10922, 0, 6553, 0, 4681, 0, 3641, 0, 2979, 0, 2521, 0, 2185, 0},                  /* square */
    {23170, 16384, 7723, 0, -4634, -5461, -3310, 0, 2574, 3277, 2106, 0, -1782, -2341, -1544, 0}, /* pulse 25 % */
    {32767, 26000, 20000, 16000, 0, 12000, 0, 10000},                                           /* organ */
    {16000, 12000, 22000, 30000, 24000, 12000, 6000, 4000, 0, 3000, 2500},                       /* vowel */
    {20000, 6000, 0, 0, 26000, 0, 0, 0, 20000, 0, 0, 0, 16000, 0, 0, 12000},                     /* glass */
};

static int32_t gen_acc[256];
static void gen_table(int16_t *t, const int16_t *amp) {
  int32_t peak = 1;
  for (uint32_t i = 0; i < 256; i++) {
    int32_t s = 0;
    for (uint32_t h = 1; h <= 16; h++) {
      if (amp[h - 1]) {
        s += (sine((uint32_t)(i * h) << 24) * amp[h - 1]) >> 15;
      }
    }
    gen_acc[i] = s;
    int32_t a = s < 0 ? -s : s;
    if (a > peak) {
      peak = a;
    }
  }
  int32_t g = (int32_t)((30000u << 15) / (uint32_t)peak); /* Q15 gain to bring the peak to 30000 */
  for (int i = 0; i < 256; i++) {
    t[i] = (int16_t)(((int64_t)gen_acc[i] * g) >> 15);
  }
  t[256] = t[0];
}

/* the additive cycle from BRIGHT (geometric roll-off of 16 harmonics) and ODD (even harmonics down) */
static void gen_add(int16_t *t, int bright, int odd) {
  int16_t amp[16];
  int32_t a = 32767, r = bright * 250; /* 0 .. 0.97 */
  for (int h = 1; h <= 16; h++) {
    int32_t v = a;
    if (!(h & 1)) {
      v = (v * (127 - odd)) >> 7;
    }
    amp[h - 1] = (int16_t)v;
    a = (a * r) >> 15;
  }
  gen_table(t, amp);
}

/* envelope and glide times: 1 ms * 2^(p/10), p 0..127 -> 1 ms .. ~6.6 s, in samples */
static const uint16_t POW10[10] = {1024, 1097, 1176, 1261, 1351, 1448, 1552, 1663, 1783, 1911};
static uint32_t time_samples(int p) {
  uint32_t ms_q10 = (uint32_t)POW10[p % 10] << (p / 10);
  return ms_q10 * 441u / 10240u + 1u;
}

/* FM ratios, Q8 */
#define RATIO_N 12
static const uint16_t RATIO[RATIO_N] = {128, 256, 384, 512, 640, 768, 896, 1024, 1280, 1536, 1792, 2048};
static const char *const RATIO_S[RATIO_N] = {"0.5", "1", "1.5", "2", "2.5", "3", "3.5", "4", "5", "6", "7", "8"};

/* supersaw detune shape, Q16 (seven saws, the middle one in tune) */
static const int32_t SOFF[7] = {-7210, -4121, -1279, 0, 1305, 4074, 7042};

/* ================================================================ oscillators */

typedef struct {
  uint32_t ph[7];
  uint32_t inc, inc2;
  uint32_t sinc[7];
  int32_t fb;
} osc_t;

typedef struct { /* what the engines need, worked out once a block from the knobs */
  uint8_t eng;
  uint8_t wt, wm;  /* WAVE: table, morph to the next (Q8) */
  uint32_t warp;   /* WAVE: phase multiplier, Q8 */
  int32_t cg, sg;  /* SUPER: centre and side gains, Q15 */
  int32_t det;     /* SUPER: detune depth, Q15 */
  uint32_t pw;     /* VA: pulse width as a phase */
  int32_t vadet;   /* VA: osc 2 detune, Q20 */
  uint16_t ratio;  /* FM: Q8 */
  int32_t idx;     /* FM: modulation index (phase per Q15 unit) */
  int32_t fbk;     /* FM: modulator feedback */
  int32_t width;   /* 0..127 */
  const int16_t *addt;
  uint8_t cmode;   /* CHIP: the waveform */
  uint8_t cshift;  /* CHIP: bits dropped from 12 (the crush) */
  uint8_t chold;   /* CHIP: each value held this many samples (the crush's lower rate) */
  uint16_t cpw;    /* CHIP: the pulse width, 0..4095 */
} coef_t;

static void make_coef(coef_t *k, int eng, int a, int b, int width) {
  k->eng = (uint8_t)eng;
  k->width = width;
  switch (eng) {
    case E_WAVE: {
      int pos = a * 7 * 256 / 127; /* Q8 over the 8 tables */
      k->wt = (uint8_t)(pos >> 8 > 6 ? 6 : pos >> 8);
      k->wm = (uint8_t)(pos >> 8 > 6 ? 255 : pos & 255);
      k->warp = 256u + (uint32_t)b * 6u; /* 1x .. ~4x */
      break;
    }
    case E_SUPER:
      k->det = a * a * 2; /* 0 .. ~1.0 */
      k->cg = 32767 - b * 150;
      k->sg = b * 40;
      break;
    case E_VA:
      k->pw = 0x80000000u - (uint32_t)a * 15222000u; /* 50 % .. 5 % */
      k->vadet = b * 189;                            /* 0 .. ~+40 cents */
      break;
    case E_FM:
      k->idx = a * a * 24;
      k->fbk = a * 256;
      k->ratio = RATIO[b * RATIO_N >> 7];
      break;
    case E_CHIP:
    case E_CHIPARP: {
      int m = chip_mode(a), crush = m == C_TRI || m == C_SAW || m == C_NOISE || m == C_TRISAW;
      k->cmode = (uint8_t)m;
      k->cshift = (uint8_t)(crush ? b * 8 / 127 : 0);        /* 12 bits .. 4 */
      k->chold = (uint8_t)(crush ? 1 + (b >> 4) : 1);         /* every sample .. every 8th */
      k->cpw = (uint16_t)(2048 - b * 15);                    /* 50 % .. ~3 % */
      k->ratio = (uint16_t)(256 + ((m == C_RING || m == C_SYNC) ? b * 6 : 0)); /* the partner: 1x .. ~4x, Q8 */
      break;
    }
    default:
      k->addt = ADDT[add_trk][add_front[add_trk]];
      break;
  }
}

static void prep_osc(osc_t *o, const coef_t *k, uint32_t inc) {
  o->inc = inc;
  if (k->eng == E_SUPER) {
    for (int i = 0; i < 7; i++) {
      o->sinc[i] = inc + (uint32_t)(((int64_t)inc * SOFF[i] * k->det) >> 31);
    }
  } else if (k->eng == E_VA) {
    o->inc2 = inc + (uint32_t)(((uint64_t)inc * (uint32_t)k->vadet) >> 20);
  } else if (k->eng == E_FM || is_chip(k->eng)) {
    o->inc2 = (uint32_t)(((uint64_t)inc * k->ratio) >> 8);
  }
}

/* CHIP: one sample. 12-bit waveforms from the phase's top bits, as the chip makes them; noise from a 23-bit
 * shift register clocked by the phase (its taps and output bits the chip's own). Kept in the oscillator:
 * ph[0] the phase, ph[1] the noise register, ph[3] the partner (RING, SYNC), sinc[0..1] the crush's hold */
static inline int32_t chip(osc_t *o, const coef_t *k) {
  uint32_t v, ph, was;
  switch (k->cmode) {
    case C_SYNC: { /* the partner at the note's pitch restarts the wave, which runs at RATIO times it */
      uint32_t m = o->ph[3];
      o->ph[3] += o->inc;
      o->ph[0] += o->inc2;
      if (o->ph[3] < m) {
        o->ph[0] = 0;
      }
      v = o->ph[0] >> 20;
      break;
    }
    case C_RING: /* the triangle folded by the partner's top bit: bell-like, metallic */
      o->ph[3] += o->inc2;
      ph = (o->ph[0] += o->inc);
      v = (((ph ^ o->ph[3]) & 0x80000000u) ? ~ph : ph) >> 19 & 0xFFFu;
      break;
    case C_NOISE:
      was = o->ph[0];
      ph = (o->ph[0] += o->inc);
      if (!o->ph[1]) {
        o->ph[1] = 0x7FFFF8u;
      }
      if ((ph ^ was) & ph & (1u << 27)) { /* a clock: bit 22 xor bit 17 in */
        uint32_t r = o->ph[1];
        o->ph[1] = ((r << 1) | (((r >> 22) ^ (r >> 17)) & 1u)) & 0x7FFFFFu;
      }
      {
        uint32_t r = o->ph[1];
        v = ((r >> 22 & 1u) << 11) | ((r >> 20 & 1u) << 10) | ((r >> 16 & 1u) << 9) | ((r >> 13 & 1u) << 8) |
            ((r >> 11 & 1u) << 7) | ((r >> 7 & 1u) << 6) | ((r >> 4 & 1u) << 5) | ((r >> 2 & 1u) << 4);
      }
      break;
    default: {
      ph = (o->ph[0] += o->inc);
      uint32_t saw = ph >> 20, tri = ((ph & 0x80000000u) ? ~ph : ph) >> 19 & 0xFFFu;
      uint32_t pul = saw >= k->cpw ? 0xFFFu : 0u;
      v = k->cmode == C_TRI      ? tri
          : k->cmode == C_SAW    ? saw
          : k->cmode == C_PULSE  ? pul
          : k->cmode == C_TRISAW ? tri & saw /* the waveforms ANDed, as the chip mixes them: thin and quieter */
                                 : saw & pul;
      break;
    }
  }
  if (k->chold > 1) { /* the crush: a lower rate */
    if (++o->sinc[0] >= k->chold) {
      o->sinc[0] = 0, o->sinc[1] = v;
    }
    v = o->sinc[1];
  }
  v = v >> k->cshift << k->cshift; /* and fewer bits */
  return (((int32_t)v - 2048) * 16 * 22937) >> 15; /* 12-bit unsigned -> +-~23000 */
}

static inline int32_t wt_read(const int16_t *t, uint32_t ph) {
  uint32_t i = ph >> 24;
  int32_t f = (int32_t)((ph >> 16) & 255), a = t[i];
  return a + (((t[i + 1] - a) * f) >> 8);
}

/* polyBLEP: the correction near a saw's wrap, Q15 */
static inline int32_t blep(uint32_t t, uint32_t dt) {
  uint32_t d = dt >> 17;
  if (!d) {
    return 0;
  }
  if (t < dt) {
    int32_t x = (int32_t)((t >> 2) / d);
    x = x > 32767 ? 32767 : x;
    return 2 * x - ((x * x) >> 15) - 32768;
  }
  if (t > ~dt) {
    int32_t x = (int32_t)((~t >> 2) / d);
    x = x > 32767 ? 32767 : x;
    return ((x * x) >> 15) - 2 * x + 32768;
  }
  return 0;
}
static inline int32_t saw(uint32_t ph, uint32_t inc) { return ((int32_t)(ph >> 16) - 32768) - blep(ph, inc); }

/* one sample of one note: mono part returned, stereo difference in *d */
static inline int32_t render(osc_t *o, const coef_t *k, int32_t *d) {
  *d = 0;
  switch (k->eng) {
    case E_WAVE: {
      uint32_t ph = (o->ph[0] += o->inc);
      ph = (uint32_t)(((uint64_t)ph * k->warp) >> 8);
      int32_t s0 = wt_read(WT[k->wt], ph), s1 = wt_read(WT[k->wt + 1], ph);
      return s0 + (((s1 - s0) * k->wm) >> 8);
    }
    case E_SUPER: {
      int32_t s[7];
      for (int i = 0; i < 7; i++) {
        s[i] = saw(o->ph[i] += o->sinc[i], o->sinc[i]);
      }
      int32_t sa = s[0] + s[2] + s[5], sb = s[1] + s[4] + s[6];
      *d = ((((sa - sb) * k->sg) >> 15) * k->width) >> 7;
      return ((s[3] * k->cg) >> 15) + (((sa + sb) * k->sg) >> 15);
    }
    case E_VA: {
      int32_t s1 = saw(o->ph[0] += o->inc, o->inc);
      uint32_t p2 = (o->ph[1] += o->inc2);
      int32_t pulse = saw(p2, o->inc2) - saw(p2 + k->pw, o->inc2);
      return ((s1 + (pulse >> 1)) * 22937) >> 15;
    }
    case E_FM: {
      o->ph[1] += o->inc2;
      int32_t m = sine(o->ph[1] + (uint32_t)(((int64_t)o->fb * k->fbk) >> 2));
      o->fb = (o->fb + m) >> 1;
      o->ph[0] += o->inc;
      return sine(o->ph[0] + (uint32_t)((int64_t)m * k->idx));
    }
    case E_CHIP:
    case E_CHIPARP:
      return chip(o, k);
    default:
      return wt_read(k->addt, o->ph[0] += o->inc);
  }
}

/* ================================================================ the voice */

typedef struct {
  int32_t low, band;
} svf_t;


/* Chamberlin state-variable low-pass, run twice a sample */
static inline int32_t svf(svf_t *s, int32_t in, int32_t f, int32_t q) {
  for (int k = 0; k < 2; k++) {
    s->low += (int32_t)(((int64_t)f * s->band) >> 15);
    int32_t high = in - s->low - (int32_t)(((int64_t)q * s->band) >> 15);
    s->band += (int32_t)(((int64_t)f * high) >> 15);
    s->band = clamp(s->band, -(1 << 19), 1 << 19);
    s->low = clamp(s->low, -(1 << 19), 1 << 19);
  }
  return s->low;
}

/* Four voices, each with its oscillators (four: a chord's notes in MONO), its envelope, its filter and its
 * modulation. MONO: voice 0 plays the chord. POLY (the chord "POLY"): a voice a note. */
#define VOICES 4
#define ENV_ONE (1 << 24)
typedef struct {
  osc_t osc[4];
  int32_t cur_inc[4]; /* the glided pitch of each of its notes */
  svf_t filt[2];
  int32_t env;
  uint8_t stage; /* 0 rest, 1 attack, 2 decay, 3 sustain, 4 release */
  uint8_t root, gate, vel, fresh;
  int32_t rand;  /* the matrix's RAND, one value a note */
  int32_t fade;  /* the LFO's fade-in, Q15: 0 at the note's start, 32768 once faded in */
  uint32_t carp; /* CHIPARP: frames since the note's start (which chord note sounds) */
  uint32_t age;  /* when it started: the oldest is taken first */
  uint8_t trk;   /* the track whose sound it plays */
  uint8_t pnn, pn[4]; /* POLY: its notes (one: a key's; up to four: the notes a step drew) */
  int16_t tn[4];      /* CYC: how far the note is from OSC's four knobs */
} voice_t;
static voice_t vo[VOICES];
static uint32_t lfo_ph[TRACKS], age_now; /* an LFO a track */
static uint8_t lfo_sync[TRACKS]; /* KEYSYNC: a note asked the LFO to start again */
static int32_t lfo_rnd_prev[TRACKS], lfo_rnd_next[TRACKS]; /* S&H and SMOOTH: the random values it steps or glides between */

/* the LFO's value at a phase, -32767..32767 */
static int32_t lfo_value(int shape, uint32_t ph, int t) {
  switch (shape) {
    case L_SINE:
      return sine(ph);
    case L_SAWUP:
      return (int32_t)(ph >> 16) - 32768;
    case L_SAWDN:
      return 32767 - (int32_t)(ph >> 16);
    case L_SQUARE:
      return ph < 0x80000000u ? 32767 : -32767;
    case L_SH:
      return lfo_rnd_next[t];
    case L_SMOOTH: /* from one random value to the next over a cycle, eased (a cosine's shape) */
    {
      int32_t e = (32768 - sine((ph >> 1) + 0x40000000u)) >> 1; /* 0 .. 32767 */
      return lfo_rnd_prev[t] + (int32_t)(((int64_t)(lfo_rnd_next[t] - lfo_rnd_prev[t]) * e) >> 15);
    }
    default: { /* TRI */
      int32_t v = (int32_t)(ph >> 15);
      return v < 65536 ? v - 32768 : 98303 - v;
    }
  }
}
static int lead; /* the voice started last: the scope, the ADD engine and the LFO's rate follow it */

static const int32_t NORM[5] = {0, 16000, 11500, 9500, 8000};
#define NORM_POLY 11500 /* a POLY voice: four of them sum louder than a chord, the soft clip takes the rest */
static const int32_t PAN[4] = {-32767, 32767, -16384, 16384};

/* the chord's notes for a root, with the inversion: the lowest notes go up an octave */
static int chord_notes(int r, int ch, int inv, int *out) {
  const chord_t *c = &CHORDS[ch];
  for (int i = 0; i < c->n; i++) {
    int n = r + c->iv[i] + (i < inv ? 12 : 0);
    out[i] = n < 0 ? 0 : n > 127 ? 127 : n;
  }
  return c->n;
}

/* the phase step of a note in 1/256 semitones (bend and pitch modulation already in it), Q16 factor on top */
static uint32_t pitch_inc(int32_t note_q8, int32_t factor) {
  note_q8 = clamp(note_q8, 0, 127 << 8);
  int n = note_q8 >> 8;
  uint32_t a = note_inc(n);
  if (n < 127) {
    uint32_t b = note_inc(n + 1);
    a += (uint32_t)(((uint64_t)(b - a) * (uint32_t)(note_q8 & 255)) >> 8);
  }
  return (uint32_t)(((uint64_t)a * (uint32_t)factor) >> 16);
}

static int eff_param(int base, int target, int want, int32_t lfo, int depth) {
  return target == want ? clamp(base + ((lfo * depth) >> 15), 0, 127) : base;
}

/* ================================================================ DRUMS
 * In the manner of the TR-808: no samples. The kick and the toms a sine that falls in pitch, the snare two of them
 * and noise, the hats, the cymbal and the cowbell square waves out of tune with each other, the clap and the maracas
 * noise. A hit rings by itself, whatever the gate does, from a pool all parts share; its part's voice (part t: voice
 * t) mixes the part's drums and puts them through the part's filter, drive and matrix. The voice's envelope does not
 * touch them: it is only a source for the matrix and ENV>F. */
#define DRUMS 8
typedef struct {
  uint16_t ms1, ms2; /* the two envelopes' time constants */
  uint8_t both;      /* DECAY moves the second one too */
  uint16_t sweep;    /* how far above its pitch it starts, Q8 */
  uint8_t sms;       /* and how fast it falls */
  uint16_t level;    /* Q8 */
  int16_t pan;
  uint8_t nosc;
  int16_t note[6]; /* the oscillators' pitches, 1/256 semitones */
} kit_t;
static const kit_t KITS[KIT] = {
    {210, 1, 0, 420, 9, 370, 0, 1, {7936, 0, 0, 0, 0, 0}}, /* BD */
    {7, 7, 0, 0, 1, 350, -14000, 2, {17813, 23567, 0, 0, 0, 0}}, /* RS */
    {45, 62, 1, 60, 12, 410, 0, 2, {13942, 16775, 0, 0, 0, 0}}, /* SD */
    {55, 4, 0, 0, 1, 400, 9000, 0, {0, 0, 0, 0, 0, 0}}, /* CP */
    {11, 1, 0, 0, 1, 270, 20000, 0, {0, 0, 0, 0, 0, 0}}, /* MA */
    {130, 20, 0, 90, 25, 310, -20000, 1, {10531, 0, 0, 0, 0, 0}}, /* LT */
    {22, 1, 0, 0, 1, 390, 13000, 6, {14286, 16031, 16891, 18427, 18572, 20314}}, /* CH */
    {110, 20, 0, 90, 22, 300, 2000, 1, {12328, 0, 0, 0, 0, 0}}, /* MT */
    {95, 9, 0, 0, 1, 310, -13000, 2, {18572, 20314, 0, 0, 0, 0}}, /* CB */
    {90, 20, 0, 90, 18, 300, 20000, 1, {13895, 0, 0, 0, 0, 0}}, /* HT */
    {150, 1, 0, 0, 1, 370, 13000, 6, {14286, 16031, 16891, 18427, 18572, 20314}}, /* OH */
    {420, 130, 1, 0, 1, 330, -16000, 6, {14286, 16031, 16891, 18427, 18572, 20314}}, /* CY */
};
typedef struct {
  uint8_t kind, trk, on, vel, fresh;
  uint32_t ph[6], inc[6], t, rng;
  int32_t e1, e2, pe, c1, c2, pc; /* envelopes Q24, what is left of each a sample Q30 */
  int32_t h1, h2;                 /* one-pole filters */
  svf_t bp;
  int32_t tune; /* TRANS, and CYC's TUNE, at the hit */
  int16_t dec;  /* CYC's DECAY */
  int32_t gl, gr;
} drum_t;
static drum_t dr[DRUMS];
static uint8_t dr_on[TRACKS];              /* audio(): how many of a part's drums ring */
static volatile uint16_t dr_lit[TRACKS]; /* audio(): which of them are loud, bit 0 BD: the SND page */

static int32_t dr_coef(uint32_t frames) { return (1 << 30) - (int32_t)((1u << 30) / (frames < 2 ? 2 : frames)); }
static int32_t dr_loud(const drum_t *d) { return d->t < 1400 ? ENV_ONE : d->e1; } /* (the clap's tail comes late) */

static int tone_add(int t, int k);
static void drum_hit(int trk, int note, int velocity, int tune, const int16_t *tn) { /* tn: CYC's TUNE and DECAY; X's and Y's come to them here, a hit at a time */
  int kind = note % 12, hat = kind == K_CH || kind == K_OH;
  drum_t *d = 0;
  for (int i = 0; i < DRUMS && !d; i++) { /* the same drum again; the two hats are one: closed stops open */
    if (dr[i].on && dr[i].trk == trk && (dr[i].kind == kind || (hat && (dr[i].kind == K_CH || dr[i].kind == K_OH)))) {
      d = &dr[i];
    }
  }
  int again = d != 0;
  for (int i = 0; i < DRUMS && !d; i++) {
    if (!dr[i].on) {
      d = &dr[i];
    }
  }
  if (!d) { /* all taken: the quietest */
    d = &dr[0];
    for (int i = 1; i < DRUMS; i++) {
      if (dr_loud(&dr[i]) < dr_loud(d)) {
        d = &dr[i];
      }
    }
  }
  if (!again) { /* (ringing: its oscillators run on, no click). The squares never start together */
    for (int i = 0; i < 6; i++) {
      d->ph[i] = KITS[kind].nosc == 6 ? random32() : 0;
    }
    d->h1 = d->h2 = d->bp.low = d->bp.band = 0;
  }
  d->kind = (uint8_t)kind, d->trk = (uint8_t)trk, d->vel = (uint8_t)clamp(velocity, 1, 127);
  d->on = d->fresh = 1;
  d->t = 0, d->rng = random32() | 1u;
  d->e1 = kind == K_CP ? 0 : ENV_ONE, d->e2 = d->pe = ENV_ONE;
  int a = tp[trk].p[PG_MAIN][0];
  d->tune = tune * 256 + (clamp(a + tn[0] + tone_add(trk, 0), 0, 127) - a) * 48, d->dec = clamp(tn[1] + tone_add(trk, 1), -127, 127);
}

/* the part's drums for this block: TUNE a (+-12 semitones), DECAY b (1/4 .. 3 times), the bend and the vibrato */
static void drum_block(int t, int a, int b, int width, int32_t shift, int32_t factor) {
  int32_t tune = (a - 64) * 48 + shift;
  int n = 0;
  uint16_t lit = 0;
  for (int i = 0; i < DRUMS; i++) {
    drum_t *d = &dr[i];
    if (!d->on || d->trk != t) {
      continue;
    }
    const kit_t *K = &KITS[d->kind];
    if (d->fresh) {
      int bb = clamp(b + d->dec, 0, 127);
      uint32_t dec = bb < 64 ? 64u + (uint32_t)bb * 3u : 256u + (uint32_t)(bb - 64) * 8u; /* Q8 */
      d->fresh = 0;
      d->c1 = dr_coef(K->ms1 * dec * 441u / 2560u);
      d->c2 = dr_coef(K->ms2 * (K->both ? dec : 256u) * 441u / 2560u);
      d->pc = dr_coef(K->sms * 441u / 10u);
    }
    for (int j = 0; j < K->nosc; j++) {
      d->inc[j] = pitch_inc(K->note[j] + tune + d->tune, factor);
    }
    int32_t pp = (K->pan * width) >> 7, g = NORM[1] * K->level >> 8;
    g = (g * (d->vel * 258)) >> 15;
    d->gl = ((32768 - (pp >> 1)) * g) >> 15;
    d->gr = ((32768 + (pp >> 1)) * g) >> 15;
    lit |= (uint16_t)((dr_loud(d) > ENV_ONE / 4) << d->kind);
    n++;
  }
  dr_on[t] = (uint8_t)n, dr_lit[t] = lit;
}

static inline int32_t band(svf_t *f, int32_t in, int32_t c, int32_t q) { /* a band-pass */
  f->low += (int32_t)(((int64_t)c * f->band) >> 15);
  int32_t high = in - f->low - (int32_t)(((int64_t)q * f->band) >> 15);
  f->band += (int32_t)(((int64_t)c * high) >> 15);
  return f->band;
}
static inline int32_t hipass(int32_t *z, int32_t in, int32_t c) {
  *z += ((in - *z) * c) >> 15;
  return in - *z;
}

/* one sample of one drum, about +-32767 at its loudest */
static inline int32_t drum(drum_t *d) {
  int32_t e1 = d->e1 >> 9, e2 = d->e2 >> 9, y = 0;
  d->rng = d->rng * 1664525u + 1013904223u;
  int32_t noise = (int32_t)d->rng >> 17; /* +-16383 */
  switch (d->kind) {
    case K_BD:
    case K_LT:
    case K_MT:
    case K_HT: {
      uint32_t up = ((uint32_t)(d->pe >> 9) * KITS[d->kind].sweep) >> 8;
      d->ph[0] += d->inc[0] + (uint32_t)(((uint64_t)d->inc[0] * up) >> 15);
      d->pe = (int32_t)(((int64_t)d->pe * d->pc) >> 30);
      y = (sine(d->ph[0]) * e1) >> 15;
      d->h1 += ((noise - d->h1) * 4000) >> 15; /* the beater: a click, or the skin's noise */
      y += d->kind == K_BD ? e2 >> 3 : (d->h1 * e2) >> 16;
      break;
    }
    case K_SD: {
      uint32_t up = ((uint32_t)(d->pe >> 9) * KITS[K_SD].sweep) >> 8;
      d->pe = (int32_t)(((int64_t)d->pe * d->pc) >> 30);
      d->ph[0] += d->inc[0] + (uint32_t)(((uint64_t)d->inc[0] * up) >> 15);
      d->ph[1] += d->inc[1];
      y = ((sine(d->ph[0]) * 5 + sine(d->ph[1]) * 3) >> 3) * e1 >> 15;
      y = (y * 3 >> 2) + ((hipass(&d->h1, noise, 7000) * e2) >> 15);
      break;
    }
    case K_RS:
      d->ph[0] += d->inc[0], d->ph[1] += d->inc[1];
      y = clamp((sine(d->ph[0]) + sine(d->ph[1])) * 2, -32767, 32767) * e1 >> 15;
      break;
    case K_CP: /* three hands 10 ms apart, then the room */
      if (d->t == 441 || d->t == 882) {
        d->e2 = ENV_ONE;
      } else if (d->t == 1323) {
        d->e1 = ENV_ONE;
      }
      y = clamp(band(&d->bp, noise, 5200, 16000) * 2, -32767, 32767);
      y = (y * clamp(e2 + (e1 * 3 >> 2), 0, 32767)) >> 15;
      break;
    case K_MA:
      y = clamp(hipass(&d->h2, hipass(&d->h1, noise, 16000), 16000) * 6, -32767, 32767);
      y = (y * e1) >> 15;
      if (d->t < 256) { /* it swells */
        y = y * (int32_t)d->t >> 8;
      }
      break;
    case K_CB:
      d->ph[0] += d->inc[0], d->ph[1] += d->inc[1];
      y = ((d->ph[0] >> 31) ? 8000 : -8000) + ((d->ph[1] >> 31) ? 8000 : -8000);
      y = clamp(band(&d->bp, y, 8000, 26000) * 2, -32767, 32767);
      y = (y * ((e1 >> 1) + (e2 >> 1))) >> 15;
      break;
    default: { /* the hats and the cymbal: six squares, only their top */
      int32_t m = 0;
      for (int j = 0; j < 6; j++) {
        m += ((d->ph[j] += d->inc[j]) >> 31) ? 5000 : -5000;
      }
      int32_t h = hipass(&d->h1, m, 18000), hh = clamp(hipass(&d->h2, h, 18000), -40000, 40000);
      hh = clamp(hh * 5, -32767, 32767);
      y = d->kind == K_CY ? ((h * e2 >> 15) + (hh * e1 >> 15)) >> 1 : (hh * e1) >> 15;
      break;
    }
  }
  d->e1 = (int32_t)(((int64_t)d->e1 * d->c1) >> 30);
  d->e2 = (int32_t)(((int64_t)d->e2 * d->c2) >> 30);
  if (++d->t > 1400 && d->e1 < 8192) { /* -66 dB */
    d->on = 0;
  }
  return y;
}

/* ================================================================ the player: keys, arpeggiator, sequencer
 * It runs in audio(), at the start of each 16-frame block: the clock's ticks fall on the block they belong to.
 * From loop(): the stack of held notes (stack, nstack), root / gate / trig (MONO) and a queue of note events
 * (POLY). */

static volatile uint8_t stack[16]; /* loop(): the notes held, in the order they were pressed */
static volatile int nstack;
/* loop(): what the arpeggiator plays: the notes held, or with LATCH the notes latched (they play on after the
 * keys are let go; a new chord after letting go of all replaces them, a key added while others are held joins) */
static volatile uint8_t arp_set[16];
static volatile int arp_n_set;
#define ARP_ON 1    /* store.arp_on: bit 0 the arpeggiator, */
#define ARP_LATCH 2 /*               bit 1 its LATCH */
#define EVQ 32
static volatile uint32_t evq[EVQ]; /* loop() -> audio(): note | velocity << 8 | on << 16 */
static volatile uint32_t evq_w, evq_r;
static int32_t sh_val[TRACKS], sh_cur; /* the matrix's S&H, a track each (sh_cur: the voice's, for matrix()) */
static int beat_cnt;

static int is_poly(void) { return patch.chord == CH_POLY; }

static void start_voice(int v, int note, int velocity, int trk) { /* attack from where its level is (no click) */
  voice_t *x = &vo[v];
  const patch_t *P = &tp[trk];
  x->fresh = x->stage == 0 || x->trk != trk; /* (from rest, or another track's: no glide from what it played) */
  x->trk = (uint8_t)trk;
  x->root = (uint8_t)clamp(note, 0, 127);
  x->pnn = 1, x->pn[0] = x->root;
  x->vel = (uint8_t)clamp(velocity, 1, 127);
  x->gate = 1;
  x->stage = 1;
  x->rand = (int32_t)(random32() >> 16) - 32768;
  x->age = ++age_now;
  x->carp = 0;
  x->tn[0] = x->tn[1] = x->tn[2] = x->tn[3] = 0; /* (part_play() has them) */
  x->fade = P->p[PG_LFO2][3] ? 0 : 32768; /* FADE: the LFO comes in from nothing */
  if (P->p[PG_LFO2][1] >= 64) {          /* KEYSYNC: the LFO starts again with the note */
    lfo_sync[trk] = 1;
  }
  lead = v;
}

/* POLY: the voice for a new note: the one with this note, else one at rest, else the oldest released, else the
 * oldest */
static int alloc_voice(int note) {
  int best = -1;
  for (int v = 0; v < VOICES; v++) {
    if (vo[v].stage && vo[v].root == note) {
      return v;
    }
  }
  for (int v = 0; v < VOICES; v++) {
    if (!vo[v].stage) {
      return v;
    }
  }
  for (int v = 0; v < VOICES; v++) {
    if (!vo[v].gate && (best < 0 || vo[v].age < vo[best].age)) {
      best = v;
    }
  }
  if (best >= 0) {
    return best;
  }
  best = 0;
  for (int v = 1; v < VOICES; v++) {
    if (vo[v].age < vo[best].age) {
      best = v;
    }
  }
  return best;
}

static void release_note(int note) {
  for (int v = 0; v < VOICES; v++) {
    if (vo[v].gate && vo[v].root == note) {
      vo[v].gate = 0;
    }
  }
}

static void all_off(void) {
  for (int v = 0; v < VOICES; v++) {
    vo[v].gate = 0;
  }
}

/* ---- the tracks: each draws on its own (xorshift32 as the module's, from its own seed), at its own RATE, on its
 * own voice (track t: voice t) */
typedef struct {
  uint32_t prng, step_frames, gate_frames, last_len;
  uint64_t next_at, last_at; /* its next and last step, in T1's clock ticks, Q16 */
  int drunk_r, mid_n, pos, ci[3];
  uint8_t rate_was; /* its TIME at its last step */
  uint8_t dmul; /* the step's DUR: its length is the time base times this */
  uint8_t urn[16], mid[4];
  uint32_t mprng;           /* MKV draws on its own: the part's own steps are the same with it or without */
  uint64_t fig_at, fig_end; /* the figure, on the time line */
  int fig_pos, own_idx, own_velo, own_art; /* the figure's place in the pattern; the part's own step now */
  uint8_t fig, fig_m, fig_i, fig_b;        /* its hits (0: none now), its beats, the hits so far, the beat it began on */
  uint64_t due;                            /* when its next step sounds: next_at, and SWING */
  uint64_t bt_at;                          /* its next beat (a figure's place), */
  uint8_t bt_in;                           /* which of the bar's */
  uint32_t cprng;                          /* the cycles' levels by lot */
  uint8_t lot[3], own_rest;                /* the levels it is on; ACC says rest */
  int16_t own_tn[4];                       /* and what the step has of OSC's knobs */
  int turn;                                /* the steps since the pattern's start */
  uint8_t own_on, was_fig;                 /* its own step sounds; the chain's state at the last place for a figure */
  uint32_t sn;                             /* its steps since the top */
} trk_t;
static trk_t tr[TRACKS];
static uint32_t rst_done, clk_done;
static volatile int8_t key_tr[TRACKS];         /* loop(): the keys on HOME move a part, in semitones, while it plays */
static volatile uint8_t lap[TRACKS];           /* audio(): +1 as a part's pattern begins again */
static volatile uint8_t top_req, top_done;     /* loop(): +1 TOP: everything from its first step at the next bar; audio() */
static uint8_t ptrn_new;                       /* a pattern group has just come in */
static volatile uint8_t undo_req;              /* loop(): UNDO; audio(): 0 when it is done */
static struct { /* audio(): how all was before the last snapshot (or UNDO) */
  snap_t s;
  uint8_t cur, pause, ok;
} undo;

/* the time line is the clock's ticks (24 a beat, Q16 with the frames since the last), so the steps follow an outside
 * clock too */
static uint64_t mk_now;    /* the time line now */
static uint32_t mk_ticks, mk_since; /* ticks since the start; frames since the last */
static uint8_t mk_first;            /* a start, its first tick still to come */

/* what X and Y add to a part's variable: full at an amount of 63 with X (or Y) at its end, 0 in the middle */
static int cond_add(int t, int v, int full) {
  int x = clamp((int)cond_x - 64, -63, 63), y = clamp((int)cond_y - 64, -63, 63);
  return (x * ((int)*cond_p(t, v, 0) - 64) + y * ((int)*cond_p(t, v, 1) - 64)) * full / (63 * 63);
}

static int tone_add(int t, int k) { /* and to OSC's KNOB k + 1, of its 0..127 */
  int n = 0;
  for (int r = 0; r < TROWS; r++) {
    n += tone_to[t][r] == k ? cond_add(t, V_ALL + r, 127) : 0;
  }
  return n;
}
static int32_t tone_q[TRACKS][4]; /* the same Q8, gliding there in some 20 ms: what sounds follows X and Y without steps */
static void tone_glide(void) { /* every 16 frames */
  for (int i = 0; i < TRACKS * 4; i++) {
    int32_t *q = &tone_q[i / 4][i % 4], d = tone_add(i / 4, i % 4) * 256 - *q;
    *q += d > -64 && d < 64 ? d : d / 64;
  }
}

static int part_rate(int t) { return clamp(arp_rate(tps[t].rate) + cond_add(t, V_TIME, RATES - 1), 0, RATES - 1); }

/* (the FM-1 has no 64-bit division: 32-bit ones, or by hand) */
static uint32_t step_ticks(int t) { return (uint32_t)RATE_TICKS[part_rate(t)] << 16; } /* the time base, in ticks Q16 */

static uint32_t mk_mod(uint64_t at, uint32_t len) { /* at % len (len < 2^31) */
  uint32_t rem = 0;
  for (int i = 63; i >= 0; i--) {
    rem = rem << 1 | (uint32_t)(at >> i & 1);
    if (rem >= len) {
      rem -= len;
    }
  }
  return rem;
}
static uint64_t mk_grid(uint64_t at, uint32_t len) { /* the next on a grid */
  uint32_t rem = mk_mod(at, len);
  return rem ? at + (len - rem) : at;
}
/* when the part's next step sounds. SWING is for the even rates (the triplets have theirs) */
static void step_due(int t) {
  trk_t *k = &tr[t];
  uint32_t base = step_ticks(t), late = 0;
  int r = part_rate(t);
  if (swing && r != 2 && r != 4 && mk_mod(k->next_at, base * 2) >= base) {
    late = base / 50 * swing;
  }
  k->due = k->next_at + late;
}

static int snap_cell(const snap_t *N) { /* PTRN's cell in a snapshot, 1..6; 0 none, as in one from before 0.8 */
  return N->v[0][0] >> 7 | (N->v[1][0] >> 7) << 1 | (N->v[2][0] >> 7) << 2;
}
static void snap_cells(snap_t *N, int ptrn) {
  for (int t = 0; t < 3; t++) {
    N->v[t][0] = (uint8_t)((N->v[t][0] & 127) | (ptrn >> t & 1) << 7);
  }
}
static void undo_take(void) {
  snap_take(&undo.s, tps, mkp, cond_x, cond_y);
  snap_cells(&undo.s, pt_on + 1);
  undo.cur = snap_cur, undo.pause = var_pause, undo.ok = 1;
}
static void snap_in(const snap_t *N) { /* its numbers, into the parts */
  for (int t = 0; t < TRACKS; t++) {
    pas_t *S = &tps[t];
    const uint8_t *v = N->v[t];
    S->k[0] = v[0] & 127, S->k[1] = v[1] & 127, S->k[2] = v[2], S->rate = v[3], S->oct = v[4] & 7;
    mkp[t] = mk_unpack(v + 4, v + 5);
    for (int c = 0; c < 3; c++) {
      S->clen[c] = v[5 + c] & 31;
    }
  }
  cond_x = N->x & 127, cond_y = N->y;
  for (int r = 0; r < VROWS; r++) { /* VAR: what waits is off */
    var_pend[r] = 0;
  }
}
static void snap_apply(int i) { /* snapshot i: all four parts at once */
  const snap_t *N = &snaps[i & 15];
  undo_take();
  snap_in(N);
  for (int r = 0; r < VROWS; r++) { /* and nothing of VAR moves by itself until it is told to */
    if (var.every[r]) {
      var_pause = (uint8_t)(var_pause | 1u << r);
    }
  }
  int p = SNAP_PTRN ? snap_cell(N) : 0;
  if (p && p - 1 != pt_on && (var.there[R_PTRN] >> (p - 1) & 1)) {
    var_apply(R_PTRN, p - 1);
  }
  var_find(1);
  snap_cur = (uint8_t)(i + 1);
  snap_done = snap_done + 1;
}
static void undo_apply(void) { /* back to before the last snapshot; once more: to the snapshot */
  snap_t N = undo.s;
  uint8_t cur = undo.cur, pause = undo.pause;
  int p = snap_cell(&N);
  if (!undo.ok) {
    return;
  }
  undo_take();
  snap_in(&N);
  if (p && p - 1 != pt_on && (var.there[R_PTRN] >> (p - 1) & 1)) {
    var_apply(R_PTRN, p - 1);
  }
  var_pause = pause;
  var_find(1);
  snap_cur = cur;
  snap_done = snap_done + 1;
}
static uint32_t xorshift(uint32_t *r);
static int snap_next(int from, int way, uint32_t *rnd) { /* the snapshot after from (1..16; 0 none), of those there up to LAST: 1..16; 0: no other */
  int n = 0, last = sa_last;
  for (int i = 1; i <= last; i++) {
    n += i != from && snaps[i - 1].x >> 7;
  }
  if (!n) {
    return 0;
  }
  if (way == SA_RAND) {
    int k = (int)((xorshift(rnd) >> 7) % (uint32_t)n);
    for (int i = 1; i <= last; i++) {
      if (i != from && snaps[i - 1].x >> 7 && k-- == 0) {
        return i;
      }
    }
  }
  int d = way == SA_REV ? -1 : way == SA_PEND ? sa_dir : 1, i = from;
  if (from > last) { /* one called by hand, beyond: in again at the end it goes to */
    i = way == SA_SEQ ? 0 : last + 1, d = way == SA_SEQ ? 1 : -1;
  } else if (!from) {
    i = way == SA_REV ? last + 1 : 0, d = way == SA_REV ? -1 : 1;
  }
  for (int k = 0; k < 3 * SNAPS; k++) {
    i += d;
    if (i < 1 || i > last) {
      if (way == SA_PEND) { /* (back from the end, not twice) */
        d = -d, i = i < 1 ? 0 : last + 1;
      } else {
        i = i < 1 ? last + 1 : 0;
      }
      continue;
    }
    if (i != from && snaps[i - 1].x >> 7) {
      if (way == SA_PEND) {
        sa_dir = (int8_t)d;
      }
      return i;
    }
  }
  return 0;
}
static void snap_bar(int over) { /* a bar (over: one is over): the next snapshot, if its time has come */
  int e = EVERY[sa_every];
  if (!e || sa_pause) {
    return;
  }
  if (!(sa_first && !snap_cur)) {
    if (!over || sa_part) {
      sa_part = 0;
      return;
    }
    sa_bars = (uint8_t)(sa_bars + 1);
    if (sa_bars < e) {
      return;
    }
  }
  int i = snap_next(snap_cur, sa_way, &sa_prng);
  sa_bars = sa_part = sa_first = 0;
  if (i) {
    snap_apply(i - 1);
  }
}
static int auto_step(int v, int r, int m, uint32_t *prng) { /* a little way from v, inside m -+ r; from outside, back towards it */
  int s = r / 2 + 1, lo = m - r, hi = m + r, d;
  if (!r) {
    return v;
  }
  d = (int)((xorshift(prng) >> 7) % (uint32_t)(2 * s + 1)) - s;
  if (v < lo || v > hi) {
    d = v < lo ? (d < 0 ? -d : d) + 1 : -(d < 0 ? -d : d) - 1;
    return clamp(v + d, 1, 127);
  }
  v += d;
  return v < lo ? 2 * lo - v : v > hi ? 2 * hi - v : v;
}
static void auto_beat(uint32_t n) { /* beat n since the start */
  if (!auto_on || !n || n % AEVERY[auto_every]) {
    return;
  }
  int x = auto_step(cond_x, auto_r[0], auto_c[0], &auto_prng), y = auto_step(cond_y, auto_r[1], auto_c[1], &auto_prng);
  auto_tr[auto_w % TRAIL][0] = cond_x, auto_tr[auto_w % TRAIL][1] = cond_y;
  cond_x = (uint8_t)x, cond_y = (uint8_t)y;
  auto_w = auto_w + 1;
}

/* ---- TEMPO RANGE. A place in it is as X's: 1 LOW .. 64 TEMPO .. 127 HIGH. The place glides to where BY wants it: X, Y in
 * a beat; WALK's next one in the whole of EVERY. The parts' steps are counted in the clock's ticks, so they stay together */
#define TB_BEAT 1033593 /* a beat, in frames * BPM * 100 >> 8 */
#define THIST 32
static int32_t tp_pos = 64 << 8, tp_from, tp_done; /* audio(): the place now, Q8; where it set out, how far it is */
static int tp_to = 64, tp_walk = 64;
static volatile uint32_t tempo_now; /* BPM * 100; 0: the clock's own */
static volatile uint16_t tp_hist[THIST];
static volatile uint32_t tp_w; /* the tempo at the last beats */
static int range_by(void) { return rng[2] & 15; }
static int range_every(void) { return rng[2] >> 4 ^ 2; }
static int range_lo(void) { return clamp(seq_bpm(store.clk[0]) - (rng[0] ^ 10), 40, 240); }
static int range_hi(void) { return clamp(seq_bpm(store.clk[0]) + (rng[1] ^ 10), 40, 240); }
static int range_goes(void) { return range_by() && clk_sync(store.clk[2]) == SY_INT; }
static uint32_t range_bpm(int32_t pos) { /* BPM * 100 */
  int t = seq_bpm(store.clk[0]), d = pos - (64 << 8);
  return (uint32_t)(t * 100 + d * ((d < 0 ? t - range_lo() : range_hi() - t) * 100) / (63 << 8));
}
static void tempo_run(uint32_t n) { /* audio(): n frames on; the clock has it from the next block */
  int by = range_by(), to, x = clamp(cond_x, 1, 127), y = clamp(cond_y, 1, 127);
  if (!range_goes() || (by == TB_WALK && !seq_play)) { /* (WALK sets out from TEMPO) */
    tp_pos = 64 << 8, tp_to = tp_walk = 64;
    if (range_goes()) {
      clock_tempo(tempo_now = range_bpm(tp_pos));
    } else {
      tempo_now = 0;
    }
    return;
  }
  if (tp_new) { /* (nothing of the memory before stays) */
    tp_walk = 64;
  }
  to = by == TB_X ? x : by == TB_NX ? 128 - x : by == TB_Y ? y : by == TB_NY ? 128 - y : tp_walk;
  if (tp_new) {
    tp_new = 0, tp_to = to, tp_pos = to << 8;
  }
  if (to != tp_to) {
    tp_to = to, tp_from = tp_pos, tp_done = 0;
  }
  if (tp_pos != to << 8) {
    int32_t len = TB_BEAT * (by == TB_WALK ? AEVERY[range_every()] : 1);
    tp_done += (int32_t)(n * tempo_now * tempo_x >> 8);
    tp_pos = tp_done >= len ? to << 8 : tp_from + ((to << 8) - tp_from) * (tp_done / (len >> 10)) / 1024;
  }
  clock_tempo(tempo_now = range_bpm(tp_pos));
}
static void tempo_beat(uint32_t n) { /* beat n since the start */
  if (range_by() == TB_WALK && !(n % AEVERY[range_every()])) {
    tp_walk = auto_step(tp_walk, 63, 64, &tp_prng);
  }
  if (!n) {
    tp_w = 0;
  }
  tp_hist[tp_w % THIST] = (uint16_t)(tempo_now ? tempo_now : clock_bpm());
  tp_w = tp_w + 1;
}
static int snaps_due(int bar) { /* what is asked for, now (bar: at one, or stopped): 1 something came in */
  if (!snap_req && !undo_req) {
    return 0;
  }
  sa_bars = 0, sa_part = !bar, sa_first = 0; /* SNAP by itself: on from there, the bars from here */
  if (snap_req) {
    int i = snap_req - 1;
    snap_apply(i);
    snap_req = 0;
  }
  if (undo_req) {
    undo_apply();
    undo_req = 0;
  }
  return 1;
}

static uint32_t xorshift(uint32_t *r) {
  *r ^= *r << 13;
  *r ^= *r >> 17;
  *r ^= *r << 5;
  return *r;
}
static uint32_t prand(trk_t *k) { return xorshift(&k->prng); }

/* the cell after from (1..6, 0 none) in row r, its WAY way: 1..6; from itself where there is nowhere to go */
static int var_next(int r, int from, int way, uint32_t *rnd) {
  int m = var.there[r], n = 0;
  for (int c = 0; c < VCELLS; c++) {
    n += m >> c & 1;
  }
  if (n < 2) {
    return from;
  }
  if (way == W_RAND) {
    int others = n - (from && (m >> (from - 1) & 1)), i = (int)((xorshift(rnd) >> 7) % (uint32_t)others);
    for (int c = 0; c < VCELLS; c++) {
      if ((m >> c & 1) && c != from - 1 && i-- == 0) {
        return c + 1;
      }
    }
  }
  if (way == W_ROUTE && var.rlen[r]) {
    for (int i = 0; i < var.rlen[r]; i++) {
      if (var.route[r][i] == from - 1) {
        return var.route[r][(i + 1) % var.rlen[r]] + 1;
      }
    }
    return var.route[r][0] + 1;
  }
  int d = way == W_PEND ? var_dir[r] : 1, c = from - 1;
  for (int i = 0; i < 4 * VCELLS; i++) {
    c += d;
    if (c < 0 || c >= VCELLS) {
      if (way == W_PEND) {
        c = c < 0 ? -1 : VCELLS;
        d = -d, var_dir[r] = (int8_t)d; /* (round at the end) */
      } else {
        c = -1;
      }
      continue;
    }
    if ((m >> c & 1) && c != from - 1) {
      return c + 1;
    }
  }
  return from;
}

static void var_in(int bar, int count) { /* the cells waiting, or at a bar those whose time has come (count: a bar is over) */
  for (int r = 0; r < VROWS; r++) {
    if (var_pend[r]) {
      var_apply(r, var_pend[r] - 1);
      var_pend[r] = 0;
      var_done = var_done + 1;
    } else if (bar && count && !(var_pause >> r & 1) && EVERY[var.every[r]]) {
      var_bars[r] = (uint8_t)(var_bars[r] + 1);
      if (var_bars[r] >= EVERY[var.every[r]]) {
        var_bars[r] = 0;
        if (var.chance[r] < MK_LV && (int)((xorshift(&var_cprng[r]) >> 7) % 100u) >= mk_pct(var.chance[r])) {
          continue; /* it stays, until its time has come again; its way and its place in the route as they are */
        }
        int c = var_next(r, var_cur[r], var.way[r], &var_prng);
        if (c && c != var_cur[r]) {
          var_apply(r, c - 1);
          var_done = var_done + 1;
        }
      }
    }
  }
}

static void part_top(trk_t *k) { /* the pattern and the cycles (DUR ART ACC) from their first steps */
  k->pos = 0, k->drunk_r = 0, k->turn = 0, k->sn = 0;
  k->ci[0] = k->ci[1] = k->ci[2] = 0;
  for (int i = 0; i < 16; i++) {
    k->urn[i] = 0;
  }
}
static void ptrn_in(int c) { /* PTRN: group c plays from now on. The figures go on as they are */
  if (c == pt_on) {
    return;
  }
  pt_on = (uint8_t)c;
  for (int t = 0; t < TRACKS; t++) {
    trk_t *k = &tr[t];
    k->own_on = 0; /* (its last step was the other group's) */
    for (int i = 0; i < 16; i++) {
      k->urn[i] = 0;
    }
    if (PTRN_START) {
      part_top(k);
      ptrn_new = 1;
    }
  }
}

static void pas_reset(void) { /* RST: every track from its seed again */
  var_prng = (pas_seed ^ 0x5bd1e995u) | 1u;
  for (int r = 0; r < VROWS; r++) {
    uint32_t x = (pas_seed + (uint32_t)(r + 1) * 0x9E3779B9u) * 0x85EBCA6Bu;
    x = (x ^ x >> 15) * 0xC2B2AE35u;
    var_cprng[r] = (x ^ x >> 13) | 1u;
  }
  auto_prng = (pas_seed ^ 0x2545F491u) | 1u;
  tp_prng = (pas_seed ^ 0x9E3779B9u) | 1u;
  for (int t = 0; t < TRACKS; t++) {
    trk_t *k = &tr[t];
    k->prng = pas_seed ^ ((uint32_t)t * 0x85EBCA6Bu);
    if (!k->prng) {
      k->prng = 1;
    }
    k->cprng = (pas_seed ^ ((uint32_t)(t + 11) * 0xC2B2AE35u)) | 1u;
    k->mprng = (pas_seed ^ ((uint32_t)(t + 5) * 0x9E3779B1u)) | 1u;
    part_top(k);
    k->dmul = 1;
  }
}

static int draw_urn(trk_t *k, int n) { /* 1..n each once; when all have come, again */
  int left = 0;
  for (int v = 1; v <= n; v++) {
    left += !(k->urn[v >> 3] >> (v & 7) & 1);
  }
  if (!left) {
    for (int i = 0; i < 16; i++) {
      k->urn[i] = 0;
    }
    left = n;
  }
  int i = (int)(prand(k) % (uint32_t)left);
  for (int v = 1; v <= n; v++) {
    if (k->urn[v >> 3] >> (v & 7) & 1) {
      continue;
    }
    if (i-- == 0) {
      k->urn[v >> 3] |= (uint8_t)(1 << (v & 7));
      return v;
    }
  }
  return 1;
}

static void lap_step(int t, int n) { /* a step more: is the pattern (n steps a round) at its start? */
  trk_t *k = &tr[t];
  if (k->turn % n == 0) {
    lap[t] = (uint8_t)(lap[t] + 1);
  }
  k->turn = (k->turn + 1) % n;
}
/* the step of the pattern to play next, in the part's ORDER; -1 none (empty) */
static int shuf_map(int t, int place) { /* SHUF: the step at that place: its notes in one other order, its rests where they are */
  const pat_t *P = PT(t);
  uint8_t at[PSTEPS];
  int n = 0;
  uint32_t r = ((uint32_t)shuf_seed + 1u) * 0x9E3779B1u ^ (uint32_t)(t + 1) * 0x85EBCA6Bu;
  r = r ? r : 1;
  if (!P->note[place][0]) {
    return place;
  }
  for (int s = 0; s < P->len; s++) {
    if (P->note[s][0]) {
      at[n++] = (uint8_t)s;
    }
  }
  for (int i = 0; i < 4; i++) {
    xorshift(&r);
  }
  int want = 0;
  while (at[want] != place) {
    want++;
  }
  for (int i = n - 1; i > 0; i--) {
    int j = (int)((xorshift(&r) >> 7) % (uint32_t)(i + 1));
    uint8_t v = at[i];
    at[i] = at[j], at[j] = v;
  }
  return at[want];
}
static int m_pick(int t) {
  trk_t *k = &tr[t];
  int n = PT(t)->len;
  if (!n) {
    return -1;
  }
  lap_step(t, m_order(tps[t].k[0]) == O_PEND && n > 1 ? 2 * n - 2 : n);
  switch (m_order(tps[t].k[0])) {
    case O_SEQ:
      return k->pos++ % n;
    case O_REV:
      return n - 1 - k->pos++ % n;
    case O_PEND: { /* there and back, the ends once */
      if (n == 1) {
        return 0;
      }
      int per = 2 * n - 2, q = k->pos++ % per;
      return q < n ? q : per - q;
    }
    case O_SHUF:
      return shuf_map(t, k->pos++ % n);
    case O_RAND:
      return (int)(prand(k) % (uint32_t)n);
    case O_URN:
      return draw_urn(k, n) - 1;
    default: { /* DRNK: a step up or down, or the same, back from the ends */
      int r = (k->drunk_r < 1 || k->drunk_r > n) ? 1 : k->drunk_r;
      r += (int)(prand(k) % 3u) - 1;
      if (r < 1) {
        r = 2 - r;
      }
      if (r > n) {
        r = 2 * n - r;
      }
      k->drunk_r = clamp(r, 1, n);
      return k->drunk_r - 1;
    }
  }
}

/* a track's step: its gate length from the frames since its last step, or from the tempo */
static void step_start(int t, uint32_t ticks16, int g) { /* its length in ticks Q16; g: ART, the gate in 1/256 of it */
  trk_t *k = &tr[t];
  uint32_t len = k->step_frames;
  {
    uint32_t bpm = clock_bpm() * tempo_x; /* from the tempo in force */
    len = bpm ? (uint32_t)(((uint64_t)ticks16 * ((11025000u << 8) / bpm)) >> 24) : 5512u; /* 44100 * 60 * 100 / 24 */
  }
  k->last_len = len;
  k->step_frames = 0;
  k->gate_frames = g >= 256 ? 0xFFFFFFFFu : (len * (uint32_t)g) >> 8;
}

static void step_let_go(int t) { /* the track's last note, and its MIDI notes (channel t + 1) */
  trk_t *k = &tr[t];
  if (step_mask >> t & 1) {
    vo[t].gate = 0;
  }
  step_mask = (uint8_t)(step_mask & ~(1u << t));
  for (int i = 0; i < k->mid_n; i++) {
    midi_send((uint8_t)(0x80 | t), k->mid[i], 0);
  }
  k->mid_n = 0;
}

static int part_dens(int t) { return m_dens(clamp(tps[t].k[1] + cond_add(t, V_DENS, 127), 0, 127)); }

/* step idx of the pattern sounds now (on) or is only shown */
static volatile uint8_t mutes; /* bit t: part t is muted (loop() writes it) */
static int part_level(int t) { return (tps[t].k[3] & 127) ^ LEVEL0; }
static void part_play(int t, int idx, int velo, int on) {
  trk_t *k = &tr[t];
  const pas_t *S = &tps[t];
  const pat_t *P = PT(t);
  uint16_t sounded = 0;
  if (on) {
    int shift = m_trans(S->k[2]) + cond_add(t, V_TRANS, 24) + (S->oct - 4) * 12 + key_tr[t], notes[4], nn = 0;
    for (int j = 0; j < 4; j++) {
      if (P->note[idx][j]) {
        notes[nn++] = clamp(P->note[idx][j] + shift, 0, 127);
      }
    }
    int kit = tp[t].engine == E_DRUM, quiet = mutes >> t & 1;
    if (kit) { /* DRUMS: the notes are the drums, so TRANS tunes them and the octave does nothing */
      nn = 0;
      for (int j = 0; j < 4; j++) {
        if (P->note[idx][j]) {
          notes[nn++] = P->note[idx][j];
          drum_hit(t, P->note[idx][j], velo, m_trans(S->k[2]) + cond_add(t, V_TRANS, 24), k->own_tn);
        }
      }
    }
    start_voice(t, notes[0], velo, t);
    for (int j = 0; j < 4; j++) {
      vo[t].tn[j] = k->own_tn[j];
    }
    vo[t].pnn = (uint8_t)nn; /* a chord: the step's notes, as the voice's own */
    for (int j = 0; j < nn; j++) {
      vo[t].pn[j] = (uint8_t)notes[j];
      if (!quiet) {
        midi_send((uint8_t)(0x90 | t), (uint8_t)notes[j], (uint8_t)velo);
        k->mid[k->mid_n++] = (uint8_t)notes[j];
      }
      sounded |= (uint16_t)(1u << (notes[j] % 12));
    }
    step_mask = (uint8_t)(step_mask | 1u << t);
  }
  int w = (int)(hw[t] % PHIST);
  hr[t][w] = (uint8_t)(idx + 1), hn[t][w] = P->len, hh[t][w] = sounded;
  hw[t] = hw[t] + 1;
}

static int cyc_flat(const pas_t *S, int c) { /* a cycle's level without the cycle: DUR its shortest, ART and ACC the middle of theirs, OSC's knobs as set */
  int len = clamp(S->clen[c], 1, CYCN), sum = 0, n = 0, low = 4, to = S->to[c];
  if (to >= C_TONE) {
    return TONE_MID;
  }
  for (int i = 0; i < len; i++) {
    int v = lv_ok(to, S->cyc[c][i]);
    if (v < LV_LOT) {
      sum += v, n++, low = v < low ? v : low;
    }
  }
  return !n ? FLAT[to] : to == C_DUR ? low : (sum + n / 2) / n;
}
static void pas_step(int t, int under) { /* under: a figure is on; the step is counted and drawn, but silent */
  trk_t *k = &tr[t];
  const pas_t *S = &tps[t];
  int lv[3] = {S->flat[0], S->flat[1], S->flat[2]}, tn[4] = {0, 0, 0, 0};
  for (int c = 0; c < 3; c++) { /* the three cycles, each at its own length */
    int len = clamp(S->clen[c], 1, CYCN), to = S->to[c], v = lv_ok(to, S->cyc[c][k->ci[c] % len]);
    if (v == lv_lot(to)) {
      v = (int)((xorshift(&k->cprng) >> 7) % (to >= C_TONE ? 7u : 5u));
    }
    k->lot[c] = (uint8_t)v;
    k->ci[c] = (k->ci[c] + 1) % len;
    if ((cyc_off >> t & 1) && len > 1) { /* (it goes on, unheard) */
      v = cyc_flat(S, c);
    }
    if (to >= C_TONE) {
      tn[(to - C_TONE) & 3] += (v - TONE_MID) * TONE_STEP; /* (two on one knob: both) */
    } else {
      lv[to] = v;
    }
  }
  for (int j = 0; j < 4; j++) {
    k->own_tn[j] = (int16_t)tn[j];
  }
  k->sn++;
  k->own_rest = lv[C_ACC] == LV_REST;
  lv[C_ACC] = k->own_rest ? 0 : lv[C_ACC];
  k->dmul = (uint8_t)(lv[C_DUR] + 1);
  k->own_art = clamp(ART_Q8[lv[C_ART]] + cond_add(t, V_ART, 243), 13, 256);
  k->own_velo = clamp(ACC_V[lv[C_ACC]] + cond_add(t, V_ACC, 100), 1, 127);
  k->own_idx = m_pick(t);
  k->own_on = k->own_idx >= 0 && PT(t)->note[k->own_idx][0] && (int)(prand(k) % 100u) < part_dens(t) && !k->own_rest;
  if (!under) {
    step_start(t, step_ticks(t) * k->dmul, k->own_art);
    step_let_go(t); /* the pitch first, then the gate: the last note off, then the new one on */
    part_play(t, k->own_idx, k->own_velo, k->own_on);
  }
}

/* ---- MKV: the part's chain, its own steps or a figure */
static void fig_choose(int t, int beat, uint64_t at) { /* a beat: a figure from here? */
  trk_t *k = &tr[t];
  const mk_t *K = &mkp[t];
  int r = K->ratio & 7;
  if (k->fig || (r == MK_MIX && (beat & 1))) {
    return;
  }
  if (r == MK_MIX) {
    r = MK_MIXED[xorshift(&k->mprng) >> 7 & 7];
    r = beat + MK_M[r] > 4 ? 0 : r;
  }
  int m = MK_M[r];
  if (beat % m || beat + m > 4) { /* 2 beats: on 1 and 3; 3 and 4 beats: on 1 */
    return;
  }
  int asked = mk_shot_done[t] != mk_shot[t] || (mk_hold >> t & 1);
  int chance = clamp(mk_pct(K->chance) + cond_add(t, V_MKV, 100), 0, 100), go = (int)((xorshift(&k->mprng) >> 7) % 100u);
  go = chance && go < (k->was_fig ? mk_pct(K->stay) : chance);
  k->was_fig = (uint8_t)go;
  mk_shot_done[t] = mk_shot[t];
  if (go || asked) {
    k->fig_at = at, k->fig_end = at + ((uint32_t)m * 24u << 16);
    k->fig_m = (uint8_t)m, k->fig_i = 0, k->fig_b = (uint8_t)beat;
    k->fig = MK_N[r];
  }
}

static void fig_hit(int t) { /* the figure's next hit: a note of the pattern, from where the part is on; no rests */
  trk_t *k = &tr[t];
  const pas_t *S = &tps[t];
  const pat_t *P = PT(t);
  int n = P->len, ord = m_order(S->k[0]), d = ord == O_REV ? -1 : 1, i = k->fig_i ? k->fig_pos : k->own_idx;
  if (n) {
    if (ord == O_SHUF && !k->fig_i && i >= 0) { /* (in SHUF fig_pos is the place, not the step) */
      int at = 0;
      while (at < n - 1 && shuf_map(t, at) != i) {
        at++;
      }
      i = at;
    }
    if (k->fig_i) {
      i += ord == O_RAND || ord == O_URN ? (int)((xorshift(&k->mprng) >> 7) % (uint32_t)n) : ord == O_DRNK ? (int)((xorshift(&k->mprng) >> 7) % 3u) - 1 : d;
    }
    i = (i + n) % n;
    for (int j = 0; j < n && !P->note[i][0]; j++) {
      i = (i + d + n) % n;
    }
    k->fig_pos = i;
    i = ord == O_SHUF ? shuf_map(t, i) : i;
    step_start(t, ((uint32_t)k->fig_m * 24u << 16) / k->fig, k->own_art);
    step_let_go(t);
    part_play(t, i, k->own_velo, P->note[i][0] && (int)((xorshift(&k->mprng) >> 7) % 100u) < part_dens(t) && !k->own_rest);
  }
  k->fig_i++;
}

/* the start of a 16-frame block: the keys (stopped: voice 3, or POLY all four), the resets, then the clock's
 * events that fall in it, then the gates */
static void player(uint32_t base, uint32_t n, const clock_event_t *ev, int nev) {
  static uint32_t last_trig;
  static uint64_t beat_at; /* the next beat, on the time line, */
  static uint8_t beat_in;  /* and which of the bar's four it is */
  static uint32_t beat_no; /* the beats since the start */
  static int last_mode = -1;
  int kit = tp[cur_trk].engine == E_DRUM; /* DRUMS: a key a drum, however many; all on the part's own voice */
  int new_key = trig != last_trig, poly = kit ? 2 : tp[cur_trk].chord == CH_POLY, note_sync = clk_sync(store.clk[2]) == SY_NOTE;
  last_trig = trig;
  int mode = seq_play || note_sync ? 3 : poly != 0; /* 0 MONO keys, 1 POLY keys, 3 the tracks */
  int sig = mode == 3 ? 3 : mode | poly << 2 | cur_trk << 4; /* (playing, the panel's CH is no matter) */
  static int key_v = -1; /* MONO: the voice the keys have; the others ring on as they are */
  midi_frame(base);
  if (sig != last_mode) { /* a change of how notes are played (or of MONO / POLY, or of track): let go */
    for (int t = 0; t < TRACKS; t++) {
      step_let_go(t);
    }
    all_off();
    key_v = -1;
  }
  last_mode = sig;

  /* the POLY queue: drained in every mode, played only by the POLY keys */
  while (evq_r != evq_w) {
    uint32_t e = evq[evq_r % EVQ];
    evq_r = evq_r + 1;
    if (mode != 1) {
      continue;
    }
    int note = (int)(e & 127), velocity = (int)((e >> 8) & 127);
    if (kit) {
      if (e >> 16) {
        start_voice(cur_trk, note, velocity, cur_trk);
        static const int16_t NO[4];
        drum_hit(cur_trk, note, velocity, 0, NO);
      } else {
        release_note(note);
      }
    } else if (e >> 16) {
      start_voice(alloc_voice(note), note, velocity, cur_trk);
    } else {
      release_note(note);
    }
  }
  if (mode == 0) { /* MONO keys: voice 3, last note wins, legato back to a note still held */
    if (new_key && gate) {
      start_voice(cur_trk, root, vel, cur_trk);
      key_v = cur_trk;
    } else if (key_v == cur_trk) {
      vo[cur_trk].root = vo[cur_trk].pn[0] = root;
      vo[cur_trk].gate = gate;
    }
  }
  if (rst_done != rst_req) { /* RST: the next steps are the first again */
    rst_done = rst_req;
    pas_reset();
  }
  if (!seq_play || note_sync || !store.snap_bar) { /* a snapshot, UNDO, at once (stopped: always) */
    snaps_due(!seq_play);
  }
  if (top_done != top_req && (!seq_play || note_sync)) { /* TOP */
    top_done = top_req;
    for (int t = 0; t < TRACKS; t++) {
      part_top(&tr[t]);
    }
  }
  if (var_ask_done != var_ask_n) { /* VAR: what the keys ask for */
    for (int r = 0; r < VROWS; r++) {
      int c = var_ask >> (r * 3) & 7;
      if (c) {
        var_pend[r] = (uint8_t)(c == 7 ? 0 : c);
      }
    }
    var_ask_done = var_ask_n;
  }
  if (!seq_play || note_sync || var.take == TK_NOW) {
    var_in(0, 0);
  }
  uint32_t x = tempo_x;
  while (clk_done != note_clk) { /* SYNC NOTE: a step a note, every track */
    clk_done++;
    for (int t = 0; t < TRACKS && note_sync; t++) {
      tr[t].fig = 0;
      pas_step(t, 0);
    }
  }
  for (int e = 0; e < nev; e++) {
    if (ev[e].at < base || ev[e].at >= base + n) {
      continue;
    }
    switch (ev[e].what) {
      case CLOCK_START:
        for (int t = 0; t < TRACKS; t++) {
          step_let_go(t);
          tr[t].last_len = 0, tr[t].next_at = tr[t].last_at = 0;
          tr[t].fig = tr[t].was_fig = 0, mk_shot_done[t] = mk_shot[t];
        }
        beat_at = 0, beat_in = 0, beat_no = 0;
        sa_bars = sa_part = 0;
        for (int r = 0; r < VROWS; r++) {
          var_bars[r] = 0;
        }
        mk_ticks = 0, mk_since = 0, mk_now = 0, mk_first = 1;
        top_done = top_req;
        all_off();
        seq_play = 1, beat_cnt = 0;
        pas_reset(); /* a start: the first steps, from the seeds */
        for (int t = 0; t < TRACKS; t++) {
          tr[t].bt_at = 0, tr[t].bt_in = 0;
          step_due(t);
        }
        last_mode = 3; /* (the steps: below, from the time line) */
        break;
      case CLOCK_CONTINUE:
        seq_play = 1;
        break;
      case CLOCK_STOP:
        if (seq_play) {
          seq_play = 0;
          for (int t = 0; t < TRACKS; t++) {
            step_let_go(t);
            tr[t].fig = 0;
          }
          all_off();
        }
        break;
      case CLOCK_TICK:
        beat_cnt = (beat_cnt + 1) % 24;
        if (mk_first) { /* the clock's first tick after a start is the beat's start: tick 0 */
          mk_first = 0;
        } else {
          mk_ticks += x;
        }
        mk_since = base + n - ev[e].at; /* the frames after it, to the block's end */
        break;
      default:
        break;
    }
  }
  beat_led = beat_cnt < 6;
  if (seq_play && !note_sync) { /* the time line: the ticks, and the part of the next one gone */
    uint32_t bpm = clock_bpm(), fpt = bpm ? 11025000u / bpm : 5512u; /* frames a tick */
    uint32_t frac = mk_since > 65535 ? 65535 : (mk_since << 16) / (fpt ? fpt : 1);
    mk_now = ((uint64_t)mk_ticks << 16) + (frac > 65535 ? 65535 : frac) * x; /* (x2: a tick is two) */
    uint8_t back = 0; /* bit t: a figure of part t has just ended */
    for (int t = 0; t < TRACKS; t++) {
      if (tr[t].fig && mk_now >= tr[t].fig_end) {
        tr[t].fig = 0, back = (uint8_t)(back | 1u << t);
      }
    }
    ptrn_new = 0; /* (one that came in just now, between the beats: at the parts' next steps) */
    while (mk_now >= beat_at) {
      if (!beat_in) { /* a bar: the snapshot waiting for it, before the bar's first steps */
        if (!snaps_due(1)) {
          snap_bar(beat_at != 0);
        }
      }
      tempo_beat(beat_no);
      auto_beat(beat_no++);
      if (!beat_in || var.take == TK_BEAT) { /* then VAR's (a snapshot wins) */
        var_in(!beat_in, beat_at != 0);
      }
      if (ptrn_new || (!beat_in && top_done != top_req)) { /* a group come in with the beat, TOP: the first steps are here */
        for (int t = 0; t < TRACKS; t++) {
          part_top(&tr[t]);
          tr[t].next_at = beat_at;
          step_due(t);
        }
        top_done = beat_in ? top_done : top_req, ptrn_new = 0;
      }
      mk_beat = beat_in;
      beat_at += 24u << 16, beat_in = (beat_in + 1) & 3;
    }
    for (int t = 0; t < TRACKS; t++) {
      trk_t *k = &tr[t];
      while (k->bt_at <= mk_now) { /* its beats: the figures keep to them, SWING or not */
        fig_choose(t, k->bt_in, k->bt_at);
        k->bt_at += 24u << 16, k->bt_in = (k->bt_in + 1) & 3;
      }
      for (int guard = 0; guard < 4 && k->due <= mk_now; guard++) {
        int under = k->fig && k->due >= k->fig_at;
        k->last_at = k->due;
        pas_step(t, under);
        k->next_at += step_ticks(t) * k->dmul; /* DUR: this step's length */
        int r = part_rate(t);
        if (r != k->rate_was) { /* TIME has changed (the knob, X-Y, a snapshot): onto its own grid */
          k->next_at = mk_grid(k->next_at, step_ticks(t));
        }
        k->rate_was = (uint8_t)r;
        step_due(t);
        if (!under && swing) { /* its gate, from how long it really is */
          step_start(t, (uint32_t)(k->due - k->last_at), k->own_art);
        }
      }
      if (k->fig) {
        uint32_t span = (uint32_t)k->fig_m * 24u << 16;
        while (k->fig_i < k->fig && k->fig_at + span * k->fig_i / k->fig <= mk_now) {
          fig_hit(t);
        }
      } else if ((back >> t & 1) && k->last_at < k->fig_end) { /* back in the middle of a long step: the rest of it */
        step_let_go(t);
        if (k->own_on && tp[t].engine != E_DRUM && k->next_at > k->fig_end) {
          step_start(t, (uint32_t)(k->due - k->fig_end), k->own_art);
          part_play(t, k->own_idx, k->own_velo, 1);
        }
      }
    }
    mk_since += n;
  }
  for (int t = 0; t < TRACKS; t++) {
    tr[t].step_frames += n;
    if ((step_mask >> t & 1) && tr[t].step_frames >= tr[t].gate_frames) { /* the step's gate is over */
      step_let_go(t);
    }
  }
  for (int v = 0; v < VOICES; v++) {
    if (!vo[v].gate && vo[v].stage && vo[v].stage < 4) {
      vo[v].stage = 4;
    }
    snd_note[v] = vo[v].root;
    snd_on[v] = vo[v].gate;
  }
}

/* the matrix: each route's source now (Q15; bipolar for LFO S&H KEY RAND, 0.. for the rest) times its
 * amount, summed per destination. +-32767 there moves a destination over its whole range. ENV VELO KEY RAND are
 * the voice's own */
static void matrix(const patch_t *P, const voice_t *x, int32_t lfo, int32_t *dst) {
  int32_t src[S_COUNT];
  src[S_OFF] = 0;
  src[S_LFO] = lfo;
  src[S_SH] = sh_cur;
  src[S_ENV] = x->env >> 9;
  src[S_VELO] = x->vel * 258;
  src[S_KEY] = clamp((x->root - 60) * 546, -32767, 32767); /* 0 at C4, full at +-5 octaves */
  src[S_MODWH] = modwh * 258;
  src[S_AFTER] = after * 258;
  src[S_RAND] = x->rand;
  for (int d = 0; d < D_COUNT; d++) {
    dst[d] = 0;
  }
  for (int r = 0; r < ROUTES; r++) {
    int s = P->mtx[r][0], d = P->mtx[r][1], a = P->mtx[r][2] - 64;
    if (s > S_OFF && s < S_COUNT && d < D_COUNT && a) {
      dst[d] += (src[s] * a) >> 6;
    }
  }
}

/* a voice's settings for this 16-frame block */
typedef struct {
  coef_t k;
  int32_t f, q, amp_mod;
  int32_t ai, sus, dc, rc, drv; /* its track's envelope rates and drive */
  int32_t gl[4], gr[4];
  int nn;
  int only; /* CHIPARP: the one chord note sounding this block, -1 all */
} vblock_t;

#define SUB 16
void audio(int32_t *out, uint32_t frames) {
  static vblock_t vb[VOICES];
  static int32_t lead_rate[TRACKS]; /* the matrix on each track's LFO rate (its voice's) */
  const clock_event_t *ev;
  int nev = clock_events(&ev);
  tempo_run(frames);

  /* each track's envelope rates, glide and drive for this call */
  int32_t a_inc[TRACKS], sus[TRACKS], d_coef[TRACKS], r_coef[TRACKS], gl[TRACKS], drive[TRACKS];
  for (int t = 0; t < TRACKS; t++) {
    const patch_t *P = &tp[t];
    a_inc[t] = (int32_t)(ENV_ONE / time_samples(P->p[PG_ENV][0]));
    sus[t] = (P->p[PG_ENV][2] * (ENV_ONE / 127));
    uint32_t td = time_samples(P->p[PG_ENV][1]) / 3u + 1u, trl = time_samples(P->p[PG_ENV][3]) / 3u + 1u;
    d_coef[t] = (1 << 30) - (int32_t)((1u << 30) / td), r_coef[t] = (1 << 30) - (int32_t)((1u << 30) / trl);
    int32_t g = P->p[PG_GLO][2] ? (int32_t)(65536u * SUB / time_samples(P->p[PG_GLO][2])) : 65536;
    gl[t] = g > 65536 ? 65536 : g < 1 ? 1 : g;
    drive[t] = 256 + P->p[PG_GLO][3] * 8; /* 1x .. ~5x into the soft clip */
  }
  static int32_t lim = 32768;                /* MOD's limiter gain, Q15 */
  static int32_t mix[TRACKS] = {32768, 32768, 32768, 32768}; /* MIX: each part's gain now, Q15: to its level in some ms */
  int modular = store.outmode == 1;
  int32_t ceiling = modular ? 32767 : 29000; /* LINE keeps 1 dB of headroom */

  for (uint32_t base = 0; base < frames; base += SUB) {
    for (int t = 0; t < TRACKS; t++) {
      int v = part_level(t);
      int32_t d = (mutes >> t & 1 ? 0 : v * v * 32768 / (LEVEL0 * LEVEL0)) - mix[t];
      mix[t] += d > -8 && d < 8 ? d : d / 8;
    }
    uint32_t n = frames - base < SUB ? frames - base : SUB;
    player(base, n, ev, nev); /* the notes: keys, or the tracks' steps */

    /* an LFO a track; S&H takes a new random value at each of its cycles */
    int32_t lfo[TRACKS], fstep[TRACKS];
    for (int t = 0; t < TRACKS; t++) {
      const patch_t *P = &tp[t];
      int rate = clamp(P->p[PG_LFO][0] + ((lead_rate[t] * 127) >> 15), 0, 127);
      if (lfo_sync[t]) { /* KEYSYNC: from PHASE, a new random value too */
        lfo_sync[t] = 0;
        lfo_ph[t] = (uint32_t)P->p[PG_LFO2][2] << 25;
        lfo_rnd_prev[t] = lfo_rnd_next[t];
        lfo_rnd_next[t] = (int32_t)(random32() >> 16) - 32768;
      }
      uint32_t was = lfo_ph[t];
      lfo_ph[t] += (note_inc(rate) >> 8) * n;
      if (lfo_ph[t] < was) { /* a new cycle: new random values for S&H, SMOOTH and the matrix's S&H */
        sh_val[t] = (int32_t)(random32() >> 16) - 32768;
        lfo_rnd_prev[t] = lfo_rnd_next[t];
        lfo_rnd_next[t] = (int32_t)(random32() >> 16) - 32768;
      }
      lfo[t] = lfo_value(lfo_shape(P->p[PG_LFO2][0]), lfo_ph[t], t);
      fstep[t] = P->p[PG_LFO2][3] ? (int32_t)(32768u * SUB / time_samples(P->p[PG_LFO2][3] * 7 / 8)) : 32768;
      int sounding = 0;
      for (int w = 0; w < VOICES; w++) {
        sounding |= vo[w].stage && vo[w].trk == t;
      }
      if (!sounding) { /* nothing of it sounds: the scope still shows the LFO's part */
        int tg = P->p[PG_LFO][2] >> 5, dp = P->p[PG_LFO][1];
        eff_ta[t] = (uint8_t)eff_param(P->p[PG_MAIN][0], tg, T_TIMBRE, lfo[t], dp);
        eff_tb[t] = (uint8_t)eff_param(P->p[PG_MAIN][1], tg, T_COLOR, lfo[t], dp);
      }
    }
    int32_t lfo_c = lfo[cur_trk];
    lfo_now = lfo_c;
    lfo_phase_now = lfo_ph[cur_trk];
    { /* the history the LFO pages draw: the track on the panel */
      static int32_t lo = 32767, hi = -32767;
      static uint32_t frames_in;
      lo = lfo_c < lo ? lfo_c : lo;
      hi = lfo_c > hi ? lfo_c : hi;
      frames_in += n;
      if (frames_in >= LFO_HIST_FRAMES) {
        frames_in -= LFO_HIST_FRAMES;
        uint32_t i = lfo_hist_w % LFO_HIST;
        lfo_hist_lo[i] = (int16_t)lo, lfo_hist_hi[i] = (int16_t)hi;
        lfo_hist_w = lfo_hist_w + 1;
        lo = 32767, hi = -32767;
      }
    }

    tone_glide();
    for (int i = 0; i < DRUMS; i++) { /* a part that is not DRUMS any more, or whose voice another took */
      int t = dr[i].trk;
      if (dr[i].on && (tp[t].engine != E_DRUM || !vo[t].stage || vo[t].trk != t)) {
        dr[i].on = 0;
      }
    }
    for (int t = 0; t < TRACKS; t++) {
      dr_on[t] = 0, dr_lit[t] = dr_lit[t] && vo[t].stage && vo[t].trk == t ? dr_lit[t] : 0;
    }
    for (int w = 0; w < VOICES; w++) {
      voice_t *x = &vo[w];
      vblock_t *b = &vb[w];
      if (!x->stage) {
        continue;
      }
      int t = x->trk;
      const patch_t *P = &tp[t];
      int poly = P->chord == CH_POLY;
      int own = poly || x->pnn > 1; /* the notes are the voice's own: a step's chord, or POLY */
      int nn = own ? clamp(x->pnn, 1, 4) : CHORDS[P->chord % CHORD_COUNT].n;
      int tgt = P->p[PG_LFO][2] >> 5, depth = P->p[PG_LFO][1];
      b->ai = a_inc[t], b->sus = sus[t], b->dc = d_coef[t], b->rc = r_coef[t];
      b->drv = P->engine == E_DRUM ? drive[t] : drive[t] * 29 / 32; /* room for the drums: -0.9 dB */
      b->drv = (int32_t)(((int64_t)b->drv * mix[t]) >> 11);         /* and MIX: Q12 */
      x->fade = x->fade + fstep[t] > 32768 ? 32768 : x->fade + fstep[t];
      int32_t lv = (int32_t)(((int64_t)lfo[t] * x->fade) >> 15); /* this voice's LFO: faded in */
      int32_t factor = tgt == T_PITCH ? 65536 + ((lv * depth) >> 9) : 65536;
      int32_t md[D_COUNT];
      sh_cur = sh_val[t];
      matrix(P, x, lv, md);
      lead_rate[t] = md[D_LFORATE];
      /* the engine's knobs: the LFO page's target, then the matrix */
      int ta = clamp(eff_param(P->p[PG_MAIN][0], tgt, T_TIMBRE, lv, depth) + ((md[D_TIMBRE] * 127) >> 15) + (P->engine == E_DRUM ? 0 : x->tn[0] + (tone_q[t][0] >> 8)), 0, 127); /* (DRUMS: each hit its own) */
      int tb = clamp(eff_param(P->p[PG_MAIN][1], tgt, T_COLOR, lv, depth) + ((md[D_COLOR] * 127) >> 15) + (P->engine == E_DRUM ? 0 : x->tn[1] + (tone_q[t][1] >> 8)), 0, 127);
      eff_ta[t] = (uint8_t)ta, eff_tb[t] = (uint8_t)tb;
      int width = clamp(P->p[PG_GLO][1] + ((md[D_WIDTH] * 127) >> 15), 0, 127);
      add_trk = t;
      make_coef(&b->k, P->engine, ta, tb, width);
      b->nn = nn;
      b->only = -1;
      if (P->engine == E_CHIPARP && nn > 1) { /* the chord as an arpeggio: a note each 1/50 s, from the root */
        b->only = (int)((x->carp / CHIP_ARP_FRAMES) % (uint32_t)nn);
        x->carp += n;
      }
      int keys_poly = poly && nn == 1; /* a POLY key: a voice a note, spread */
      for (int j = 0; j < nn; j++) {
        int32_t pp = keys_poly ? (PAN[w] * width) >> 7 : nn > 1 ? (PAN[j] * width) >> 7 : 0;
        int32_t g = keys_poly ? NORM_POLY : b->only >= 0 ? NORM[1] : NORM[nn];
        b->gl[j] = (32768 - (pp >> 1)) * g >> 15;
        b->gr[j] = (32768 + (pp >> 1)) * g >> 15;
      }
      /* damping 1.414 (no resonance) .. 0.04; with f <= 0.87 (cutoff 127) f^2 + 2fq < 4 holds: always stable */
      b->q = 46341 - clamp(P->p[PG_MAIN][3] + ((md[D_RESO] * 127) >> 15) + x->tn[3] + (tone_q[t][3] >> 8), 0, 127) * 355;
      b->amp_mod = clamp(32768 + md[D_AMP], 0, 65536);

      /* pitches: the chord (or the voice's notes), bend (+-2), the matrix (+-12 semitones), vibrato, glide */
      int notes[4];
      if (own) {
        for (int j = 0; j < nn; j++) {
          notes[j] = x->pn[j];
        }
      } else {
        chord_notes(x->root, P->chord % CHORD_COUNT, P->p[PG_GLO][0] >> 5, notes);
      }
      int32_t shift = (bend >> 4) + ((md[D_PITCH] * 12) >> 7); /* 1/256 semitones */
      if (P->engine == E_DRUM) {
        b->nn = nn = 0;
        if (w == t) {
          drum_block(t, ta, tb, width, shift, factor);
        }
      }
      for (int j = 0; j < nn; j++) {
        int32_t tt = (int32_t)pitch_inc((notes[j] << 8) + shift, factor);
        if (!x->cur_inc[j] || x->fresh) {
          x->cur_inc[j] = tt;
        } else {
          x->cur_inc[j] += (int32_t)(((int64_t)(tt - x->cur_inc[j]) * gl[t]) >> 16);
        }
        prep_osc(&x->osc[j], &b->k, (uint32_t)x->cur_inc[j]);
      }
      x->fresh = 0;

      /* the cutoff, Q4 steps: knob, the voice's envelope, LFO, matrix */
      int32_t cq = P->p[PG_MAIN][2] * 16 + ((P->p[PG_LFO][3] * (x->env >> 17)) >> 3);
      if (tgt == T_CUTOFF) {
        cq += (lv * depth) >> 11;
      }
      cq = clamp(cq + (md[D_CUTOFF] >> 4) + x->tn[2] * 16 + (tone_q[t][2] >> 4), 0, 127 * 16);
      b->f = FTAB[cq >> 4] + (((FTAB[(cq >> 4) + 1] - FTAB[cq >> 4]) * (cq & 15)) >> 4);
    }
    eff_a = eff_ta[cur_trk], eff_b = eff_tb[cur_trk];

    for (uint32_t i = base; i < base + n; i++) {
      int32_t L = 0, R = 0, any = 0;
      for (int w = 0; w < VOICES; w++) {
        voice_t *x = &vo[w];
        if (!x->stage) {
          continue;
        }
        const vblock_t *b = &vb[w];
        /* the voice's envelope */
        switch (x->stage) {
          case 1:
            x->env += b->ai;
            if (x->env >= ENV_ONE) {
              x->env = ENV_ONE, x->stage = 2;
            }
            break;
          case 2:
            x->env = b->sus + (int32_t)(((int64_t)(x->env - b->sus) * b->dc) >> 30);
            if (x->env - b->sus < 256) {
              x->env = b->sus, x->stage = 3;
            }
            break;
          case 3:
            x->env = b->sus;
            break;
          default:
            x->env = (int32_t)(((int64_t)x->env * b->rc) >> 30);
            if (x->env < 1024) { /* (DRUMS: the voice stays while one rings) */
              x->env = 0, x->stage = b->k.eng == E_DRUM && x->trk == w && dr_on[w] ? 4 : 0;
            }
            break;
        }
        if (!x->stage) {
          continue;
        }
        any = 1;
        int32_t l = 0, r = 0;
        for (int j = 0; j < b->nn; j++) {
          if (b->only >= 0 && j != b->only) {
            continue;
          }
          int32_t d, m = render(&x->osc[j], &b->k, &d);
          l += (int32_t)(((int64_t)m * b->gl[j]) >> 15) + d;
          r += (int32_t)(((int64_t)m * b->gr[j]) >> 15) - d;
        }
        int kit = b->k.eng == E_DRUM;
        for (int j = 0; j < DRUMS && kit && x->trk == w; j++) {
          if (dr[j].on && dr[j].trk == w) {
            int32_t m = drum(&dr[j]);
            l += (int32_t)(((int64_t)m * dr[j].gl) >> 15);
            r += (int32_t)(((int64_t)m * dr[j].gr) >> 15);
          }
        }
        l = svf(&x->filt[0], l, b->f, b->q);
        r = svf(&x->filt[1], r, b->f, b->q);
        int32_t amp = kit ? b->amp_mod : (int32_t)(((((int64_t)(x->env >> 9) * (x->vel * 258)) >> 15) * b->amp_mod) >> 15);
        amp = (int32_t)(((int64_t)amp * b->drv) >> 12); /* its track's drive and level */
        L += (int32_t)(((int64_t)l * amp) >> 15);
        R += (int32_t)(((int64_t)r * amp) >> 15);
      }
      if (!any) {
        continue; /* silent: nothing to add */
      }
      int32_t x2[2];
      x2[0] = clamp(L, -(1 << 19), 1 << 19);
      x2[1] = clamp(R, -(1 << 19), 1 << 19);
      if (modular) { /* +12 dB, then a stereo-linked peak limiter keeps it clean up to full scale */
        int32_t a0 = x2[0] < 0 ? -x2[0] : x2[0], a1 = x2[1] < 0 ? -x2[1] : x2[1];
        int32_t pk = (int32_t)(((int64_t)(a0 > a1 ? a0 : a1) * 4 * lim) >> 15);
        if (pk > 41000) { /* 41000 through the soft clip: ~-0.3 dBFS */
          lim = (int32_t)(((uint32_t)lim * 41000u) / (uint32_t)pk); /* instant attack */
        } else {
          lim += (32768 - lim) >> 11; /* release ~50 ms */
        }
        for (int c = 0; c < 2; c++) {
          x2[c] = (int32_t)(((int64_t)x2[c] * 4 * lim) >> 15);
        }
      }
      for (int c = 0; c < 2; c++) {
        int32_t s = clamp(x2[c], -49151, 49151);
        int32_t s3 = (int32_t)((((int64_t)s * s >> 15) * s) >> 15);
        int32_t y = s - ((s3 * 4855) >> 15); /* soft clip: 1.5 -> 1.0 */
        out[2 * i + c] += (y * ceiling) >> 15;
      }
    }
    for (int w = 0; w < VOICES; w++) { /* a voice at rest starts its filter afresh */
      if (!vo[w].stage) {
        vo[w].filt[0].low = vo[w].filt[0].band = vo[w].filt[1].low = vo[w].filt[1].band = 0;
      }
    }
  }
  int idle = 1;
  for (int w = 0; w < VOICES; w++) {
    idle &= vo[w].stage == 0;
  }
  env_idle = (uint8_t)idle;
  int ev_v = seq_play || clk_sync(store.clk[2]) == SY_NOTE ? cur_trk : lead; /* the ENV page: the panel's track */
  env_now = vo[ev_v].stage ? vo[ev_v].env >> 9 : 0;
}

/* ================================================================ notes */

static uint8_t latch_set[16];
static int latch_n;

static int latching(void) { return 0; } /* (no arpeggiator here) */

static void arp_publish(void) { /* what the arpeggiator plays, for audio() */
  int n = latching() ? latch_n : nstack;
  for (int i = 0; i < n; i++) {
    arp_set[i] = latching() ? latch_set[i] : stack[i];
  }
  arp_n_set = n;
}

static void note_on(int note, int velocity) {
  if (latching()) { /* LATCH: after letting go of all, a new chord; else the note joins */
    if (!nstack) {
      latch_n = 0;
    }
    int there = 0;
    for (int i = 0; i < latch_n; i++) {
      there |= latch_set[i] == note;
    }
    if (!there && latch_n < 16) {
      latch_set[latch_n++] = (uint8_t)note;
    }
  }
  int j = 0;
  for (int i = 0; i < nstack; i++) { /* the same note again: take it out first */
    if (stack[i] != note) {
      stack[j++] = stack[i];
    }
  }
  nstack = j;
  if (nstack == 16) {
    for (int i = 1; i < 16; i++) {
      stack[i - 1] = stack[i];
    }
    nstack--;
  }
  stack[nstack++] = (uint8_t)note;
  root = (uint8_t)note;
  vel = (uint8_t)(velocity < 1 ? 1 : velocity > 127 ? 127 : velocity);
  gate = 1;
  trig = trig + 1;
  if (evq_w - evq_r < EVQ) { /* POLY: audio() takes the note from the queue */
    evq[evq_w % EVQ] = (uint32_t)note | (uint32_t)vel << 8 | 1u << 16;
    evq_w = evq_w + 1;
  }
  arp_publish();
}

static void note_off(int note) {
  int j = 0;
  for (int i = 0; i < nstack; i++) {
    if (stack[i] != note) {
      stack[j++] = stack[i];
    }
  }
  nstack = j;
  if (nstack) {
    root = stack[nstack - 1]; /* back to the note still held: legato */
  } else {
    gate = 0;
  }
  if (evq_w - evq_r < EVQ) {
    evq[evq_w % EVQ] = (uint32_t)note;
    evq_w = evq_w + 1;
  }
  arp_publish(); /* (with LATCH the notes stay) */
}

/* ================================================================ the screen */

#define DIM RGB(100, 100, 100)
#define GRID RGB(40, 40, 40)

static void centered(int y, const char *s, uint16_t color, int font) {
  text((SCREEN_W - text_width(s, font)) / 2, y, s, color, font);
}

static void cat(char *d, const char *s) {
  while (*d) {
    d++;
  }
  while ((*d++ = *s++)) {
  }
}

static int8_t key_oct[TRACKS]; /* OCT: the keyboard's octaves up or down, each part its own; not kept */
static int key_notes(int pg) { /* the pages where the keyboard plays notes */
  return !(pg == PG_MKV || pg == PG_SNAP || pg == PG_TOOLS || pg == PG_CYC || pg == PG_VAR || pg == PG_MOVE || pg == PG_KEYS || pg == PG_COND || pg == PG_MAP || pg == PG_CLK || pg == PG_RANGE);
}
static int key_up(void) { return patch.engine == E_DRUM ? 0 : key_oct[cur_trk]; }
static uint8_t rec_on;      /* loop(): recording the panel's part's pattern */
static uint8_t rec_fresh;   /* nothing entered yet: the pattern before is still there */
static uint8_t cyc_sel, cyc_col; /* the CYC page: the cycle and the step the knobs edit */
static uint8_t cyc_pick; /* and SEL held there: what the cycle can move is on show */
static uint8_t keys_to, keys_lock; /* KEYS: the page it goes to when it closes; it stays without FX */
static uint8_t save_dlg;        /* a dialog is up (DLG_*): the knobs' area is its own */
static uint8_t fac_old;         /* DLG_FACTORY: 1 the memory as N 0.13 had it */
enum { DLG_NONE, DLG_SAVE, DLG_FACTORY, DLG_COPY, DLG_CLEAR };

#define COL CHCOL[cur_trk]
/* the screen: the title's line, a second line (LINE2), the middle (MID_Y .. 177), the knobs */
#define LINE2 20
#define MID_Y 34
static void mid_clear(void) { rect(0, MID_Y, SCREEN_W, 178 - MID_Y, BLACK); }
static uint8_t var_row = R_PTRN; /* the row the keys a..f and the knobs are for */
static char keys_msg[32]; /* what a key just did: said for a moment */
/* the pages where the keyboard is VAR's (KEY_DO); on the others it plays notes, or is the page's own */
static int live(int pg) { return pg == PG_VAR || pg == PG_MOVE || pg == PG_KEYS || pg == PG_COND || pg == PG_MAP || pg == PG_CLK || pg == PG_RANGE; }
static int snd_page(int pg) { return pg == PG_MAIN || pg == PG_GLO || pg == PG_MTX || pg == PG_ENV || pg == PG_LFO || pg == PG_LFO2; } /* SELECT and ALGORITHM: the sound; elsewhere X and Y */
/* the group whose pattern PAT and REC work on: the one playing; recording, the one it began in; the one PAT was opened
 * with (SEL + SELECT) */
static uint8_t rec_cell, pat_edit; /* (pat_edit 1..6: PAT's and TOOLS' group, from when they were opened until both are left, whatever plays; 0 none) */
static uint8_t pat_pick, pat_sent, pat_all; /* PAT, SEL held: the groups to copy into are on show; bit c: it is copied into c, all four parts' */
static int pat_cell(void) { return rec_on ? rec_cell : pat_edit ? pat_edit - 1 : pt_on; }
#define pat_p (&grp[pat_cell()][cur_trk])
static int on_pat(void) { return pat_pg(page); }
static int pat_other(void) { return on_pat() && pat_cell() != pt_on; } /* not what is heard */
static int all_ch(void) { return page == PG_SNAP || page == PG_VAR || page == PG_MOVE || page == PG_CLK || page == PG_RANGE; } /* a page for the four parts together */

static uint8_t ch_shown; /* the parts drawn as sounding */
static uint16_t half(uint16_t c, int n);
#define VY 24 /* VAR: its first row */
#define BPM_Y -3
#define GREY RGB(170, 170, 176)
static void tiny(int x, int y, char ch, uint16_t col);
static void tiny_h(int x, int y, char ch, uint16_t col, int h);
static uint8_t ch_sounds(void) { return seq_play || clk_sync(store.clk[2]) == SY_NOTE ? step_mask : 0; }
static void draw_box(int t) { /* VAR: a part, where its pattern is under its number */
  int x = 3 + t * 34, lit = ch_shown >> t & 1, off = mutes >> t & 1, n = hw[t] ? hn[t][(hw[t] - 1) % PHIST] : 0, at = n ? hr[t][(hw[t] - 1) % PHIST] : 0;
  char s[2] = {(char)('1' + t), 0};
  rect(x, 2, 32, 18, off ? RGB(32, 32, 36) : lit ? CHLIT[t] : CHCOL[t]);
  text(x + 3, 3, s, off ? DIM : BLACK, FONT_SMALL);
  if (off) {
    rect(x + 1, 3, 30, 16, BLACK);
    text(x + 3, 3, s, DIM, FONT_SMALL);
    tiny(x + 13, 8, 'O', DIM);
    tiny(x + 19, 8, 'F', DIM);
    tiny(x + 25, 8, 'F', DIM);
    return;
  }
  rect(x + 13, 9, 17, 5, CHDRK[t]);
  if (n) {
    rect(x + 13, 9, clamp(at, 0, n) * 17 / n, 5, BLACK);
  }
}
static void draw_boxes(void) {
  for (int t = 0; t < TRACKS; t++) {
    draw_box(t);
  }
}
static void draw_chs(void) { /* CH 1..4: the panel's lit; brighter while it sounds */
  uint8_t on = ch_sounds();
  if (page == PG_VAR) {
    ch_shown = on;
    draw_boxes();
    return;
  }
  for (int t = 0; t < TRACKS; t++) {
    int x = 3 + t * 21, sel = all_ch() || t == cur_trk, lit = on >> t & 1;
    char s[2] = {(char)('1' + t), 0};
    rect(x, 2, 19, 17, sel ? (lit ? CHLIT[t] : CHCOL[t]) : lit ? CHDRK[t] : RGB(32, 32, 36));
    if (mutes >> t & 1) { /* muted: only its outline */
      rect(x + 1, 3, 17, 15, BLACK);
      text(x + 6, 3, s, sel ? CHCOL[t] : DIM, FONT_SMALL);
      continue;
    }
    text(x + 6, 3, s, sel ? BLACK : lit ? WHITE : DIM, FONT_SMALL);
  }
  ch_shown = on;
}

/* the tempo as it is now: white TEMPO, green on its way in TEMPO RANGE, grey what comes in (EXT: measured; none, or NOTE, --) */
static int bpm_x, bpm_shown; /* where the header has it (0: not there), and what */
static int bpm_ext; /* EXT's, BPM * 1600, smoothed over about a second: as measured it wobbles by one or two */
static void bpm_follow(void) { /* loop() */
  static uint32_t at;
  int b = (int)clock_bpm() * 16, d = b - bpm_ext;
  if (clk_sync(store.clk[2]) != SY_EXT || !b) {
    bpm_ext = 0;
  } else if (!bpm_ext || d > 6400 || d < -6400) { /* (another tempo: at once) */
    bpm_ext = b;
  } else if (millis() - at >= 40) {
    at = millis();
    bpm_ext += d / 24;
  }
}
static void tiny(int x, int y, char ch, uint16_t col);
static int bpm_now(void) {
  int sync = clk_sync(store.clk[2]);
  int b = sync == SY_NOTE ? 0 : sync == SY_EXT ? bpm_ext / 16 : range_goes() && tempo_now ? (int)tempo_now : seq_bpm(store.clk[0]) * 100;
  b *= tempo_x;
  if (sync == SY_EXT && b && b - bpm_shown * 100 < 80 * tempo_x && bpm_shown * 100 - b < 80 * tempo_x) {
    return bpm_shown;
  }
  return clamp((b + 50) / 100, 0, 999);
}
static uint16_t bpm_str(char *s) { /* and its colour */
  cat(s, "--");
  bpm_shown = bpm_now();
  if (bpm_shown) {
    format_int(s, bpm_shown);
  }
  return clk_sync(store.clk[2]) != SY_INT ? GREY : range_goes() ? COL_GO : WHITE;
}
static void draw_bpm(void) { /* in the header: VAR, KEYS, COND */
  char s[8] = "";
  int big = page == PG_VAR, w = big ? 45 : 24, font = big ? FONT_BIG : FONT_SMALL;
  if (!bpm_x) {
    return;
  }
  uint16_t col = bpm_str(s);
  rect(bpm_x, big ? 0 : LINE2, w, big ? VY - 2 : MID_Y - LINE2, BLACK);
  text(bpm_x + w - text_width(s, font), big ? BPM_Y : LINE2, s, col, font);
}

#define COL_TONE RGB(255, 170, 90)
static const char *cyc_name(int to) { return to < C_TONE ? CYNAME[to] : to < C_TONE + 2 ? ELABEL[patch.engine][to - C_TONE] : PLABEL[PG_MAIN][to - C_TONE]; }
static int cyc_taken(int r, int to);
static uint8_t cond_sel; /* MAP: the row picked, V_*, then the rows of OSC's knobs */
static uint8_t map_pick; /* and SEL held on one of those: what it can move is on show */
static const char *var_name(int t, int v) { return v < V_ALL ? VNAME[v] : cyc_name(C_TONE + tone_to[t][v - V_ALL]); }
static void tall(int x, int y, const char *s, uint16_t col) { /* narrow letters, two lines of the small ones high */
  for (; *s; s++, x += 6) {
    tiny_h(x, y, *s, col, 2);
  }
}
static void draw_picks(void) { /* CYC, SEL held: all a cycle can move; the one it does in yellow, dark what another row has */
  int x = 3;
  for (int to = 0; to < C_TO; to++) {
    const char *n = cyc_name(to);
    int w = 0, on = pas.to[cyc_sel] == to;
    while (n[w]) {
      w++;
    }
    if (on) {
      rect(x - 2, 18, w * 6 + 3, 16, RGB(255, 220, 60));
    }
    tall(x, 19, n, on ? BLACK : cyc_taken(cyc_sel, to) ? RGB(60, 60, 64) : to < C_TONE ? RGB(200, 200, 200) : COL_TONE);
    x += w * 6 + 8;
  }
}
static void draw_dests(void) { /* the same for MAP's row; dark the other row's */
  int x = 3, r = cond_sel - V_ALL;
  for (int to = 0; to < 4; to++) {
    const char *n = cyc_name(C_TONE + to);
    int w = text_width(n, FONT_SMALL), on = tone_to[cur_trk][r] == to;
    if (on) {
      rect(x - 2, LINE2, w + 4, MID_Y - LINE2, RGB(255, 220, 60));
    }
    text(x, LINE2, n, on ? BLACK : tone_to[cur_trk][!r] == to ? RGB(60, 60, 64) : COL_TONE, FONT_SMALL);
    x += w + 10;
  }
}
static void tiny_word(int x, int y, const char *s, uint16_t col) {
  for (; *s; s++, x += 6) {
    tiny(x, y, *s, col);
  }
}
static void ch_tag(int x, int y, int t, uint16_t bg) { /* a part's number on its colour: not a digit of the number beside it */
  char s[2] = {(char)('1' + t), 0};
  rect(x, y + 1, 10, 14, bg);
  text(x + 1, y, s, BLACK, FONT_SMALL);
}
static void draw_pat_to(void) { /* PAT, SEL held: the groups to copy into; dark the one it is, yellow where it went */
  text(3, LINE2, "COPY TO", DIM, FONT_SMALL);
  for (int c = 0; c < VCELLS; c++) {
    char s[2] = {(char)('A' + c), 0};
    int on = pat_sent >> c & 1, x = 83 + c * 25;
    if (on) {
      rect(x - 5, LINE2, 20, MID_Y - LINE2, RGB(255, 220, 60));
    }
    text(x + 1, LINE2, s, on ? BLACK : c == pat_cell() ? RGB(76, 76, 80) : WHITE, FONT_SMALL);
  }
}
static void tiny_2(int x, int y, char ch, uint16_t col);
static void draw_engine(int right) { /* the sound's pages: its engine, large; its chord, narrow where the octave leaves no room (right: where that begins) */
  const char *n = ENAME[patch.engine];
  char s[16] = "", inv[8] = "";
  int x = 3;
  for (; *n; n++, x += 12) {
    tiny_2(x, LINE2 + 1, *n, COL);
  }
  x += 6;
  cat(s, patch.engine == E_DRUM ? "KIT" : CHORDS[patch.chord].name);
  if (patch.engine != E_DRUM && CHORDS[patch.chord].n > 1 && patch.chord != CH_POLY && patch.p[PG_GLO][0] >> 5) {
    cat(inv, "INV");
    format_int(inv + 3, patch.p[PG_GLO][0] >> 5);
  }
  if (x + text_width(s, FONT_SMALL) + (inv[0] ? 8 + text_width(inv, FONT_SMALL) : 0) <= right - 5) {
    x = text(x, LINE2, s, half(COL, 5), FONT_SMALL) + 8;
    text(x, LINE2, inv, half(COL, 5), FONT_SMALL);
  } else {
    tall(x, LINE2, s, half(COL, 5));
    tall(x + text_width(s, FONT_SMALL) * 6 / 8 + 5, LINE2, inv, half(COL, 5));
  }
}
static void draw_line2(void) { /* under the title: what a key just did; the sound on its pages; what SEL does here; at the right OCT, and MOD: the output is
                                * +12 dB, for a modular rig */
  char s[40] = "", num[12];
  uint16_t col = DIM;
  int right = 237;
  if (page == PG_COND && range_goes() && range_by() != TB_WALK && text_width(keys_msg, FONT_SMALL) < 185) { /* X or Y moves the tempo: it, as it is */
    right = store.outmode ? 215 : 237;
    tiny_word(right - 17, LINE2 + 4, "BPM", COL_GO);
    bpm_x = right - 44;
    draw_bpm();
    right = 237;
  }
  if (keys_msg[0] && page != PG_KEYS) {
    text(3, LINE2, keys_msg, COL_GO, FONT_SMALL);
    return;
  }
  if (page == PG_KEYS) {
    bpm_x = 213, right = 207;
    draw_bpm();
  }
  if (store.outmode) {
    tiny_word(right - 17, LINE2 + 4, "MOD", COL_REC);
    right -= 22;
  }
  if (page == PG_KEYS) {
    cat(s, keys_lock ? "FX: CLOSE" : "FX: HOLD, TAP=STAY");
  } else if (pat_other()) {
    cat(s, "EDIT (A PLAYS)");
    s[6] = (char)('A' + pt_on);
    col = RGB(255, 220, 60);
  } else if (snd_page(page)) {
    draw_engine(key_up() ? right - 40 : right);
  } else {
    if (page == PG_MAP && range_goes() && range_by() != TB_WALK) { /* what X or Y does to the tempo */
      cat(s, "TEMPO BY ");
      cat(s, TBNAME[range_by()]);
      text(right - text_width(s, FONT_SMALL), LINE2, s, col, FONT_SMALL);
      s[0] = 0;
    }
    cat(s, page == PG_MAP ? "SEL+KNOB2: DEST" : page == PG_MOVE ? "SEL+KNOB4: TAKE" : page == PG_COND ? auto_on ? "SELECT/ALGO: BOX" : "SELECT/ALGO: X-Y" : page == PG_SNAP ? "SEL+KEY: SET" :
           page == PG_CYC ? "SEL+KNOB1: DEST" : page == PG_TOOLS ? "SEL+E: ALL CH" :
           page == PG_PAT ? store.outmode && key_up() ? "SEL+REC: CLEAR" : "SEL+REC: CLEAR PATTERN" : "");
  }
  text(3, LINE2, s, col, FONT_SMALL);
  if (page == PG_SNAP && EVERY[sa_every] && sa_pause) { /* it rests */
    const char *w = "PAUSE";
    int x = right - text_width(w, FONT_SMALL);
    text(x, LINE2, w, RGB(255, 190, 0), FONT_SMALL);
    rect(x - 13, LINE2 + 2, 3, 10, RGB(255, 190, 0));
    rect(x - 8, LINE2 + 2, 3, 10, RGB(255, 190, 0));
  }
  if (key_notes(page) && key_up()) { /* the keyboard's octave, when it is not 0 */
    s[0] = 0;
    cat(s, key_up() > 0 ? "OCT+" : "OCT");
    format_int(num, key_up());
    cat(s, num);
    text(right - text_width(s, FONT_SMALL), LINE2, s, RGB(255, 220, 60), FONT_SMALL);
  }
}
static void draw_header(void) { /* the parts, the page and which of its button's it is; a mark while it plays, the memory */
  char s[40] = "", num[12];
  int sync = clk_sync(store.clk[2]), var_pg = page == PG_VAR;
  rect(0, 0, SCREEN_W, var_pg ? VY - 2 : MID_Y, BLACK);
  draw_chs();
  bpm_x = 0;
  s[0] = 'P';
  format_int(s + 1, store.slot + 1);
  cat(s, modified ? "*" : "");
  text(237 - text_width(s, FONT_SMALL), 3, s, var_pg ? RGB(255, 200, 80) : DIM, FONT_SMALL);
  const char *from = sync == SY_NOTE ? "NOTE" : sync == SY_EXT ? "EXT" : 0; /* where the steps come from */
  uint16_t go = seq_play || sync == SY_NOTE ? COL_GO : DIM;
  if (rec_on && !var_pg) {
    text(186, 3, "REC", COL_REC, FONT_SMALL);
  } else if (from && (var_pg || sync == SY_NOTE)) {
    tiny_word(186, var_pg ? 3 : 8, from, go);
  } else if (from) {
    text(186, 3, from, go, FONT_SMALL);
  }
  if (seq_play && !from && (var_pg || !rec_on)) {
    for (int i = 0; i < 8; i++) {
      rect(200 + i, 6 + i * 5 / 8, 1, 11 - i * 5 / 8 * 2, COL_GO);
    }
  }
  if (var_pg) { /* the main screen */
    if (store.outmode) {
      tiny_word(186, 13, "MOD", COL_REC);
    }
    bpm_x = 138;
    draw_bpm();
    return;
  }
  s[0] = 0;
  cat(s, PGLONG[page]);
  if (on_pat()) {
    num[0] = ' ', num[1] = (char)('A' + pat_cell()), num[2] = 0;
    cat(s, num);
  }
  int x = text(90, 3, s, WHITE, FONT_SMALL) + 6;
  text(91, 3, s, WHITE, FONT_SMALL); /* (bold) */
  for (int t = 0; t < TABS; t++) {
    for (int i = 0; tab_at(t, page) >= 0 && tab_len(t) > 1 && i < tab_len(t); i++) {
      rect(x + i * 6, 9, 4, 4, i == tab_at(t, page) ? all_ch() ? WHITE : COL : RGB(80, 80, 80));
    }
  }
  if (page == PG_CYC && cyc_pick && !keys_msg[0]) {
    draw_picks();
    return;
  }
  if (page == PG_PAT && pat_pick) {
    draw_pat_to();
    return;
  }
  if (page == PG_MAP && map_pick) {
    draw_dests();
    return;
  }
  draw_line2();
}

/* one engine's cycle at TIMBRE a and COLOR b (the knobs with the LFO and the matrix on them), without the
 * filter; under it two bars, TIMBRE and COLOR: the knob's place (a tick) and how far the modulation has moved it */
static int scope_a = -1, scope_b = -1; /* what the scope shows */

static void mod_bar(int k, int base, int now, uint16_t col) { /* OSC: over KNOB k + 1, 0..127: where it is, and where the modulation has it */
  int x = 6 + k * 60, b = x + base * 47 / 127, v = x + now * 47 / 127;
  rect(x, 170, 48, 3, GRID);
  if (v != b) {
    rect(v < b ? v : b, 170, (v < b ? b - v : v - b) + 1, 3, col);
  }
  rect(b - 1, 168, 3, 7, WHITE);
}
static void mod_bars(int a, int b) {
  if (page == PG_MAIN) {
    mod_bar(0, patch.p[PG_MAIN][0], a, COL);
    mod_bar(1, patch.p[PG_MAIN][1], b, COL);
  }
  scope_a = a, scope_b = b;
}

/* DRUMS: the kit where the scope is, the drums sounding lit */
static uint16_t kit_shown;
static void draw_kit(int a, int b) {
  uint16_t col = COL, lit = dr_lit[cur_trk];
  mid_clear();
  for (int i = 0; i < KIT; i++) {
    int x = 1 + i % 6 * 40, y = MID_Y + 1 + i / 6 * 65, on = lit >> i & 1;
    rect(x, y, 38, 62, on ? col : BLACK);
    frame(x, y, 38, 62, on ? col : GRID);
    text(x + 11, y + 23, KNAME[i], on ? BLACK : WHITE, FONT_SMALL);
  }
  mod_bars(a, b);
  kit_shown = lit;
}

static void draw_scope_ab(int a, int b) {
  if (patch.engine == E_DRUM) {
    draw_kit(a, b);
    return;
  }
  static osc_t o;
  coef_t k;
  int32_t d, prev = 0;
  uint16_t col = COL;
  mid_clear();
  int mid = page == PG_MAIN ? 100 : 106, amp = mid - 37; /* (OSC: the bars are under it) */
  line(0, mid, SCREEN_W - 1, mid, GRID);
  add_trk = cur_trk;
  make_coef(&k, patch.engine, a, b, 0); /* (ADD: its cycle already follows the modulation, update_add) */
  for (int i = 0; i < 7; i++) {
    o.ph[i] = 0;
  }
  o.fb = 0;
  prep_osc(&o, &k, 0xFFFFFFFFu / 120u); /* two cycles over the screen */
  for (int x = 0; x < SCREEN_W; x++) {
    int32_t s = render(&o, &k, &d);
    if (k.eng == E_SUPER) {
      s = s * 2 / 3;
    }
    int32_t y = mid - clamp(s, -32767, 32767) * amp / 32768;
    if (x) {
      line(x - 1, prev, x, y, col);
    }
    prev = y;
  }
  mod_bars(a, b);
}

static void draw_scope(void) { draw_scope_ab(eff_a, eff_b); }

/* ---- the LFO2 page: the LFO's shape over two cycles where the scope is, and where the LFO is now */
static uint32_t lfo_drawn_w = 0xFFFFFFFFu;
static int lfo_drawn_shape = -1;

/* the LFO over the last 2 s, the newest at the right: a faster RATE puts more cycles in. On the LFO page the
 * swing DEPTH gives its TARGET in colour, the LFO's full swing (what the matrix gets) dim behind; LFO2: full */
static void draw_lfo(void) {
  uint16_t col = COL, dim = RGB(60, 60, 60);
  int depth = page == PG_LFO ? patch.p[PG_LFO][1] : 127, mid = page == PG_LFO ? 114 : 106, amp = page == PG_LFO ? 62 : 69; /* (LFO: its rate over it) */
  uint32_t w = lfo_hist_w;
  int prev = mid, prev_full = mid;
  mid_clear();
  line(0, mid, SCREEN_W - 1, mid, GRID);
  for (int t = 1; t < 4; t++) { /* half seconds */
    for (int y = mid - amp; y < mid + amp; y += 6) {
      pixel(t * 60, y, GRID);
    }
  }
  for (int x = 0; x < SCREEN_W; x++) {
    uint32_t i = (w + (uint32_t)(x * LFO_HIST / SCREEN_W)) % LFO_HIST;
    int32_t lo = lfo_hist_lo[i], hi = lfo_hist_hi[i];
    if (lo > hi) { /* (not written yet) */
      lo = hi = 0;
    }
    /* a column from the lowest to the highest value (and on from the last column: no gaps) */
    int ylo = mid - lo * amp / 32768, yhi = mid - hi * amp / 32768;
    int ylo_d = mid - lo * depth / 127 * amp / 32768, yhi_d = mid - hi * depth / 127 * amp / 32768;
    if (depth < 127) {
      int a = yhi < prev_full ? yhi : prev_full, b = ylo > prev_full ? ylo : prev_full;
      rect(x, a, 1, b - a + 1, dim);
    }
    int a = yhi_d < prev ? yhi_d : prev, b = ylo_d > prev ? ylo_d : prev;
    rect(x, x ? a : yhi_d, 1, (x ? b - a : ylo_d - yhi_d) + 1, col);
    prev = (ylo_d + yhi_d) / 2, prev_full = (ylo + yhi) / 2;
  }
  if (page == PG_LFO) { /* its rate in Hz */
    char s[24], n[12];
    uint32_t mhz = (uint32_t)(((uint64_t)(note_inc(patch.p[PG_LFO][0]) >> 8) * 44100000u) >> 32);
    format_int(s, (int32_t)(mhz / 1000));
    cat(s, ".");
    format_int(n, (int32_t)(mhz % 1000 / 10 + 100));
    cat(s, n + 1); /* two decimals */
    cat(s, "Hz");
    text(3, MID_Y + 1, s, DIM, FONT_SMALL);
  }
  lfo_drawn_w = w;
  lfo_drawn_shape = lfo_shape(patch.p[PG_LFO2][0]);
}

/* ---- the ENV page: the ADSR's shape from its knobs, and the lead voice's level now (a line) */
static int32_t env_drawn = -1;

static void env_curve(int x0, int w, int y0, int y1, uint16_t col) { /* from y0 toward y1, falling off like the
                                                                       * envelope (e^-3t) */
  static const uint8_t E[9] = {255, 176, 121, 83, 57, 39, 27, 18, 13};
  int prev = y0;
  for (int i = 1; i <= w; i++) {
    int t = i * 8 * 16 / w, a = t >> 4, f = t & 15;
    int e = a >= 8 ? E[8] : E[a] + ((E[a + 1] - E[a]) * f >> 4);
    int y = y1 + (y0 - y1) * (e - 13) / 242;
    line(x0 + i - 1, prev, x0 + i, y, col);
    prev = y;
  }
}

static void draw_env(void) {
  const uint8_t *e = patch.p[PG_ENV];
  uint16_t col = COL;
  int x = 5, top = 40, bot = 174, h = bot - top;
  int wa = 4 + e[0] * 56 / 127, wd = 4 + e[1] * 56 / 127, ws = 48, wr = 4 + e[3] * 56 / 127;
  int sy = bot - e[2] * h / 127;
  int32_t lv = env_now;
  mid_clear();
  line(x, bot, x + wa, top, col); /* attack */
  env_curve(x + wa, wd, top, sy, col); /* decay */
  line(x + wa + wd, sy, x + wa + wd + ws, sy, col); /* sustain */
  env_curve(x + wa + wd + ws, wr, sy, bot, col); /* release */
  for (int k = 1; k < 4; k++) { /* where each stage starts */
    int gx = x + (k > 0 ? wa : 0) + (k > 1 ? wd : 0) + (k > 2 ? ws : 0);
    for (int y = top; y < bot; y += 4) {
      pixel(gx, y, GRID);
    }
  }
  int ly = bot - (int)(lv * h / 32768);
  if (lv > 0) {
    for (int gx = 0; gx < SCREEN_W; gx += 3) { /* the level now */
      pixel(gx, ly, WHITE);
    }
  }
  env_drawn = lv;
}

/* ---- the sequencer page: 16 steps where the scope is, two rows of 8 */

static void note_name(char *s, int note) {
  s[0] = 0;
  cat(s, NOTE_S[note % 12]);
  char o[12];
  format_int(o, note / 12 - 1);
  cat(s, o);
}

/* ---- CH: the four parts, a lane each: its pattern's steps (the one just played lit, in its sound's colour) */
#define COL_FIG RGB(255, 200, 80)
static uint8_t lap_on; /* bit t: part t's pattern has just begun again */
static void draw_lane(int t) {
  const pat_t *S = rec_on && t == cur_trk ? &grp[rec_cell][t] : PT(t);
  int y = MID_Y + 2 + t * 36, cur = hw[t] ? hr[t][(hw[t] - 1) % PHIST] - 1 : -1;
  int off = mutes >> t & 1;
  uint16_t col = off ? CHDRK[t] : CHCOL[t], on = hw[t] ? hh[t][(hw[t] - 1) % PHIST] : 0;
  char s[4] = {(char)('1' + t), 0};
  rect(0, y, SCREEN_W, 35, BLACK);
  if (t == cur_trk) {
    frame(0, y, 14, 32, rec_on ? COL_REC : WHITE);
  }
  if (tr[t].fig) { /* a figure is on */
    rect(1, y + 1, 12, 30, COL_FIG);
  }
  text(3, y + 8, s, tr[t].fig ? BLACK : col, FONT_SMALL);
  for (int i = 0; i < S->len && i < PSTEPS; i++) {
    int x = 17 + i * 7;
    rect(x, y + 1, 6, 30, i == cur ? (on || off ? col : WHITE) : S->note[i][0] && !off ? DIM : GRID);
  }
  if (lap_on >> t & 1) { /* from its start again */
    rect(17, y + 32, S->len * 7 - 1, 3, CHLIT[t]);
  }
  if (!S->len) {
    text(20, y + 8, rec_on && t == cur_trk ? "KEYS, SEL A REST" : "EMPTY: REC", DIM, FONT_SMALL);
  }
  if (off) {
    rect(200, y, 40, 35, BLACK);
    text(236 - text_width("MUTE", FONT_SMALL), y + 8, "MUTE", COL_REC, FONT_SMALL);
  }
}

static void draw_parts(void) {
  mid_clear();
  for (int t = 0; t < TRACKS; t++) {
    draw_lane(t);
  }
}

/* ---- CYC: the part's three cycles, 16 columns each. DUR ART ACC: 5 levels from the bottom; OSC's knobs: up and down from the line in the middle, where
 * the knob is. Past the length nothing, so that each row is seen to turn at its own end; white the step it is on; ? a level by lot (while it is on, the
 * one drawn), ACC's - a rest. Under them the white keys. On the left what the row moves, and its length */
#define CY_X 44
#define CY_H 40
#define CY_Y(r) (MID_Y + 1 + (r) * 42)
static int cyc_len(int c) { return clamp(pas.clen[c], 1, CYCN); }
static void draw_cyc_cells(void) {
  const pas_t *S = &pas;
  const trk_t *k = &tr[cur_trk];
  for (int r = 0; r < 3; r++) {
    int len = cyc_len(r), at = (k->ci[r] + len - 1) % len, y = CY_Y(r), to = S->to[r], tone = to >= C_TONE; /* (at: the one just played) */
    for (int c = 0; c < CYCN; c++) {
      int lv = lv_ok(to, S->cyc[r][c]), x = CY_X + c * 12, now = seq_play && c == at, lot = lv == lv_lot(to);
      uint16_t col = now ? WHITE : tone ? r == cyc_sel ? COL_TONE : RGB(160, 100, 44) : r == cyc_sel ? COL : CHDRK[cur_trk];
      int show = lot && now ? k->lot[r] : lv;
      rect(x, y, 11, CY_H, c >= len ? BLACK : now ? RGB(70, 70, 80) : RGB(30, 30, 34));
      if (c >= len) {
        rect(x + 5, y + CY_H / 2, 1, 1, len > 1 ? RGB(70, 70, 74) : BLACK);
        continue;
      }
      if (tone) {
        int d = show - TONE_MID;
        rect(x, y + 19, 11, 2, now ? WHITE : RGB(110, 80, 50));
        if (show != TONE_LOT && d) {
          rect(x + 1, d > 0 ? y + 19 - d * 6 : y + 21, 9, (d > 0 ? d : -d) * 6, col);
        }
      } else if (show < 5) {
        rect(x + 1, y + CY_H - 1 - (show + 1) * 38 / 5, 9, (show + 1) * 38 / 5, col);
      }
      if (lot) {
        tiny_h(x + 3, y + 9, '?', now && show >= (tone ? 5 : 3) ? BLACK : COL_GO, 3);
      }
      if (lv == LV_REST && to == C_ACC) {
        rect(x + 2, y + 19, 7, 2, now ? WHITE : COL_GO);
      }
    }
    if (r == cyc_sel) {
      frame(CY_X + cyc_col * 12 - 1, y - 1, 13, CY_H + 2, RGB(255, 220, 60));
    }
  }
}
static void draw_cyc(void) {
  mid_clear();
  for (int r = 0; r < 3; r++) {
    int y = CY_Y(r), n = cyc_len(r), sel = r == cyc_sel;
    if (sel) {
      rect(0, y, 3, CY_H, RGB(255, 220, 60));
    }
    char num[4] = "-";
    if (n > 1) {
      format_int(num, n);
    }
    tall(5, y, cyc_name(pas.to[r]), pas.to[r] >= C_TONE ? sel ? COL_TONE : RGB(190, 125, 64) : sel ? WHITE : DIM);
    text(5, y + 14, num, sel ? WHITE : RGB(150, 150, 150), FONT_BIG); /* its length */
  }
  for (int c = 0; c < CYCN; c++) { /* the keys */
    text(CY_X + c * 12 + 2, MID_Y + 127, NOTE_S[(KEY_FIRST_NOTE + WHITE_KEY[c]) % 12], c == cyc_col ? RGB(255, 220, 60) : RGB(130, 130, 130), FONT_SMALL);
  }
  draw_cyc_cells();
}

/* ---- PAT: the part's pattern (in the group playing, or the one picked with SEL + SELECT) as a piano roll: 32 steps, 18 semitones (DRUMS: the 12 drums). The knobs SCROLL STEP
 * NOTE LENGTH; the keys put notes into the step in the yellow frame, SEL alone a rest; then the next step. Under
 * the knobs, once they run out: how many of the memory's 516 notes are taken */
#define PAT_X 34
#define PAT_Y (MID_Y + 1)
#define PAT_H 144
#define PAT_ROWS 18 /* semitones on the screen */
#define PAT_TOP (128 - PAT_ROWS) /* SCROLL's end */
#define COL_CUR RGB(255, 220, 60)
static uint8_t pat_step;      /* the step in the frame, 0..31; at the pattern's length: a new one */
static uint8_t pat_lo = 55;   /* the lowest note on the screen */
static uint8_t pat_ch = 255;  /* the part and the group shown, once the view fits its notes; 255: fit it again */
static uint8_t pat_app;       /* the step being entered is a new one, at the end */
static uint32_t pat_keys;     /* the keys held that went into the step */
static int pat_drawn = -1;    /* the step drawn as playing */

static int pat_kit(void) { return patch.engine == E_DRUM; }
static int pat_rows(void) { return pat_kit() ? KIT : PAT_ROWS; }
static int pat_row(int note) { return pat_kit() ? note % 12 : note - pat_lo; } /* from the bottom; may be off the screen */
static int black_key(int note) { return 0x54A >> (note % 12) & 1; }
static int pat_now(void) { /* the step playing; -1 none */
  int t = cur_trk;
  return (seq_play || clk_sync(store.clk[2]) == SY_NOTE) && hw[t] && pat_cell() == pt_on ? hr[t][(hw[t] - 1) % PHIST] - 1 : -1;
}

static void pat_see(int note) { /* scroll so that a note is on the screen */
  if (!pat_kit() && note) {
    pat_lo = (uint8_t)clamp(note < pat_lo ? note - 2 : note > pat_lo + PAT_ROWS - 1 ? note - (PAT_ROWS - 3) : pat_lo, 0, PAT_TOP);
  }
}

static uint8_t pat_shows(void) { return (uint8_t)(cur_trk | pat_cell() << 2); }
static void pat_fit(void) { /* the page opened, or another part: all its notes, or as many from the lowest up */
  const pat_t *S = pat_p;
  int lo = 127, hi = 0;
  for (int s = 0; s < S->len; s++) {
    for (int j = 0; j < 4; j++) {
      int n = S->note[s][j];
      if (n) {
        lo = n < lo ? n : lo, hi = n > hi ? n : hi;
      }
    }
  }
  pat_lo = (uint8_t)clamp(!hi ? 55 : hi - lo > PAT_ROWS - 1 ? lo : lo - (PAT_ROWS - 1 - hi + lo) / 2, 0, PAT_TOP);
  pat_step = (uint8_t)clamp(pat_step, 0, S->len < PSTEPS ? S->len : PSTEPS - 1);
  pat_ch = pat_shows(), pat_keys = 0, pat_app = 0;
}

static void draw_pat_col(int s) {
  const pat_t *S = pat_p;
  int x = PAT_X + s * 6, rows = pat_rows(), h = PAT_H / rows, in = s < S->len, now = s == pat_now();
  int on = now && hh[cur_trk][(hw[cur_trk] - 1) % PHIST]; /* it sounds (DENSITY let it) */
  rect(x - 1, PAT_Y, 7, PAT_H, BLACK);
  for (int r = 0; r < rows; r++) {
    int dark = pat_kit() ? r & 1 : black_key(pat_lo + r);
    uint16_t c = !in ? RGB(14, 14, 16) : now ? RGB(84, 84, 92) : dark ? RGB(28, 28, 32) : RGB(46, 46, 52);
    rect(x, PAT_Y + PAT_H - (r + 1) * h, 5, h - 1, c);
  }
  if (!(s & 3)) { /* a line each four steps */
    rect(x - 1, PAT_Y, 1, PAT_H, RGB(90, 90, 90));
  }
  for (int j = 0; j < 4 && in; j++) {
    int n = S->note[s][j], r = pat_row(n);
    uint16_t c = on ? WHITE : COL;
    if (!n) {
      continue;
    }
    if (r < 0 || r >= rows) { /* above or below: a mark at the edge */
      rect(x + 1, r < 0 ? PAT_Y + PAT_H - 2 : PAT_Y, 3, 2, c);
    } else {
      rect(x, PAT_Y + PAT_H - (r + 1) * h, 5, h - 1, c);
    }
  }
}

static void draw_pat_cur(void) { frame(PAT_X + pat_step * 6 - 1, PAT_Y - 1, 7, PAT_H, COL_CUR); }

/* the drums' names, two letters each, five by seven: the small font is too tall for a row */
static const char TINY_CH[] = "ABCDHLMOPRSTYEF123456UN-0789G?IWXKVJQ";
static const uint8_t TINY[37][7] = {
    {14, 17, 17, 31, 17, 17, 17}, {30, 17, 17, 30, 17, 17, 30}, {14, 17, 16, 16, 16, 17, 14}, {30, 17, 17, 17, 17, 17, 30},
    {17, 17, 17, 31, 17, 17, 17}, {16, 16, 16, 16, 16, 16, 31}, {17, 27, 21, 21, 17, 17, 17}, {14, 17, 17, 17, 17, 17, 14},
    {30, 17, 17, 30, 16, 16, 16}, {30, 17, 17, 30, 20, 18, 17}, {15, 16, 16, 14, 1, 1, 30},   {31, 4, 4, 4, 4, 4, 4},
    {17, 17, 10, 4, 4, 4, 4},         {31, 16, 16, 30, 16, 16, 31}, {31, 16, 16, 30, 16, 16, 16}, {4, 12, 4, 4, 4, 4, 14},
    {14, 17, 1, 6, 8, 16, 31},        {14, 17, 1, 6, 1, 17, 14},    {2, 6, 10, 18, 31, 2, 2},     {31, 16, 30, 1, 1, 17, 14},
    {14, 16, 30, 17, 17, 17, 14},     {17, 17, 17, 17, 17, 17, 14}, {17, 25, 21, 19, 17, 17, 17}, {0, 0, 0, 31, 0, 0, 0},
    {14, 17, 19, 21, 25, 17, 14},     {31, 1, 2, 4, 8, 8, 8},         {14, 17, 17, 14, 17, 17, 14}, {14, 17, 17, 15, 1, 2, 12},
    {14, 17, 16, 23, 17, 17, 15},     {14, 17, 1, 2, 4, 0, 4},
    {14, 4, 4, 4, 4, 4, 14},          {17, 17, 17, 21, 21, 27, 17}, {17, 17, 10, 4, 10, 17, 17},  {17, 18, 20, 24, 20, 18, 17},
    {17, 17, 17, 17, 17, 10, 4},      {7, 2, 2, 2, 2, 18, 12},      {14, 17, 17, 17, 21, 18, 13},
};
static void tiny_h(int x, int y, char ch, uint16_t col, int h) { /* h: its rows this high */
  int i = 0;
  while (TINY_CH[i] && TINY_CH[i] != ch) {
    i++;
  }
  for (int r = 0; r < 7 && TINY_CH[i]; r++) {
    for (int q = 0; q < 5; q++) {
      if (TINY[i][r] >> (4 - q) & 1) {
        rect(x + q, y + r * h, 1, h, col);
      }
    }
  }
}
static void tiny_2(int x, int y, char ch, uint16_t col) { /* twice as large: 10 by 13, its second row (stems) one high */
  int i = 0;
  while (TINY_CH[i] && TINY_CH[i] != ch) {
    i++;
  }
  for (int p = 0; p < 35 && TINY_CH[i]; p++) {
    if (TINY[i][p / 5] >> (4 - p % 5) & 1) {
      rect(x + p % 5 * 2, y + p / 5 * 2 - (p > 9), 2, p / 5 == 1 ? 1 : 2, col);
    }
  }
}
static void tiny(int x, int y, char ch, uint16_t col) { tiny_h(x, y, ch, col, 1); }
static void tiny_num(int x, int y, int n, uint16_t col) { /* 0..99, its last digit at x + 6 */
  if (n > 9) {
    tiny(x, y, (char)('0' + n / 10), col);
  }
  tiny(x + 6, y, (char)('0' + n % 10), col);
}
/* the rows' names on VAR: capitals of 4 by 7, each point 2 by 3 */
static const char WIDE_CH[] = "PTRNDESOAUL";
static const uint8_t WIDE[11][7] = {{14, 9, 9, 14, 8, 8, 8}, {7, 2, 2, 2, 2, 2, 2}, {14, 9, 9, 14, 10, 9, 9}, {9, 13, 13, 11, 11, 9, 9}, {14, 9, 9, 9, 9, 9, 14}, {15, 8, 8, 14, 8, 8, 15},
                                    {7, 8, 8, 6, 1, 1, 14}, {6, 9, 9, 9, 9, 9, 6}, {6, 9, 9, 15, 9, 9, 9}, {9, 9, 9, 9, 9, 9, 6}, {8, 8, 8, 8, 8, 8, 15}};
static void wide(int x, int y, const char *s, uint16_t col) {
  for (; *s; s++) {
    int i = 0, w = *s == 'T' ? 3 : 4;
    while (WIDE_CH[i] != *s) {
      i++;
    }
    for (int p = 0; p < 7 * w; p++) {
      if (WIDE[i][p / w] >> (w - 1 - p % w) & 1) {
        rect(x + p % w * 2, y + p / w * 3, 2, 3, col);
      }
    }
    x += w * 2 + 2;
  }
}

static int notes_used(void) { /* of NOTES_MAX, by all six groups */
  int n = 0;
  for (int c = 0; c < VCELLS * TRACKS; c++) {
    n += pat_notes(&grp[c / TRACKS][c % TRACKS]);
  }
  return n;
}
static void draw_pat(void) {
  int rows = pat_rows(), h = PAT_H / rows;
  mid_clear();
  for (int r = 0; r < rows; r++) { /* the keys, C with its octave; or the drums' names */
    int y = PAT_Y + PAT_H - (r + 1) * h;
    if (pat_kit()) {
      tiny(8, y + 3, KNAME[r][0], WHITE);
      tiny(15, y + 3, KNAME[r][1], WHITE);
      continue;
    }
    int n = pat_lo + r;
    rect(18, y, 14, h - 1, RGB(190, 190, 190));
    if (black_key(n)) {
      rect(18, y, 9, h - 1, RGB(20, 20, 20));
    }
    if (n % 12 == 0) {
      char s[8];
      note_name(s, n);
      text(0, clamp(y - 4, MID_Y, PAT_Y + PAT_H - 16), s, DIM, FONT_SMALL);
    }
  }
  for (int s = 0; s < PSTEPS; s++) {
    draw_pat_col(s);
  }
  pat_drawn = pat_now();
  draw_pat_cur();
  int n = notes_used(), w = 191 * n / NOTES_MAX;
  int full = n > NOTES_MAX * 7 / 8;
  rect(PAT_X, 235, 191, 3, full ? GRID : BLACK);
  rect(PAT_X, 235, full ? w : 0, 3, COL_REC);
}

/* ---- TOOLS: the whole pattern turned round, moved, spread out, backward: worked out each time from the one
 * that was there when the page opened, so a knob turned back takes it back. The keys: into another part, a step in or out */
static pat_t tool_base;
static int8_t tool_v[4];        /* ROTATE PITCH SPREAD - 1, REVERSE */
static uint8_t tool_for = 255;  /* whose it is, as pat_shows(); 255: none */
#define TOOL_KEYS 7
static const uint8_t TOOL_KEY[TOOL_KEYS] = {0, 2, 4, 6, 7, 9, 11}; /* F G A B: CH1..4, C INS, D DEL, E CLEAR */
static uint8_t clr_all; /* DLG_CLEAR: the four parts' */
static void tool_open(void) {
  tool_base = *pat_p;
  tool_v[0] = tool_v[1] = tool_v[2] = tool_v[3] = 0;
  tool_for = pat_shows();
}
static void tool_make(pat_t *D) {
  const pat_t *P = &tool_base;
  int n = P->len, by = tool_v[2] + 1;
  if (!n || !(tool_v[0] | tool_v[1] | tool_v[2] | tool_v[3])) {
    *D = *P;
    return;
  }
  for (int s = 0; s < PSTEPS; s++) {
    for (int j = 0; j < 4; j++) {
      D->note[s][j] = 0;
    }
  }
  for (int s = 0; s < n; s++) {
    int to = (((tool_v[3] ? n - 1 - s : s) + tool_v[0]) % n + n) % n * by;
    for (int j = 0; j < 4 && to < PSTEPS; j++) {
      D->note[to][j] = (uint8_t)(P->note[s][j] ? clamp(P->note[s][j] + tool_v[1], 1, 127) : 0);
    }
  }
  D->len = (uint8_t)(n * by);
}
#define TL_H 105
#define TL_K (MID_Y + TL_H + 5) /* the keys */
static void draw_tool_notes(const pat_t *P, int lo, int h, int rows, uint16_t col) {
  for (int s = 0; s < P->len && s < PSTEPS; s++) {
    for (int j = 0; j < 4; j++) {
      int n = P->note[s][j], r = pat_kit() ? n % 12 : n - lo;
      if (n) {
        rect(9 + s * 7, MID_Y + 1 + TL_H - (clamp(r, 0, rows - 1) + 1) * h, 5, h - 1, col);
      }
    }
  }
}
static void draw_tools(void) {
  static const char *const TK[TOOL_KEYS] = {">CH1", ">CH2", ">CH3", ">CH4", "INS", "DEL", "CLEAR"};
  const pat_t *P = pat_p;
  int lo = 127, hi = 0;
  mid_clear();
  for (int s = 0; s < PSTEPS; s++) {
    for (int j = 0; j < 4; j++) {
      for (int w = 0; w < 2; w++) {
        const pat_t *Q = w ? &tool_base : P;
        int n = s < Q->len ? Q->note[s][j] : 0;
        lo = n && n < lo ? n : lo, hi = n > hi ? n : hi;
      }
    }
    rect(8 + s * 7, MID_Y + 1, 6, TL_H, s < P->len ? RGB(30, 30, 34) : RGB(12, 12, 14));
    if (!(s & 3)) {
      rect(7 + s * 7, MID_Y + 1, 1, TL_H, RGB(80, 80, 80));
    }
  }
  int span = hi > lo ? hi - lo + 1 : 1, rows = pat_kit() ? KIT : span < 20 ? 20 : span, h = TL_H / rows < 2 ? 2 : TL_H / rows;
  lo = pat_kit() ? 0 : lo - (rows - span) / 2;
  draw_tool_notes(&tool_base, lo, h, rows, RGB(92, 92, 98));
  draw_tool_notes(P, lo, h, rows, COL);
  if (pat_step < PSTEPS) {
    frame(7 + pat_step * 7, MID_Y, 8, TL_H + 2, COL_CUR);
  }
  for (int i = 0; i < TOOL_KEYS; i++) {
    int x = i * 33, w = i < 6 ? 32 : 42;
    const char *k = NOTE_S[(KEY_FIRST_NOTE + TOOL_KEY[i]) % 12];
    rect(x, TL_K, w, 33, RGB(38, 38, 42));
    text(x + (w - text_width(TK[i], FONT_SMALL)) / 2, TL_K, TK[i], i < 4 ? CHCOL[i] : i < 6 ? WHITE : COL_REC, FONT_SMALL);
    text(x + (w - text_width(k, FONT_SMALL)) / 2, TL_K + 16, k, DIM, FONT_SMALL);
  }
}

/* ---- VAR, the main screen: the five rows and their cells; X-Y, SNAP 1-6 and the cycles beside them; what a key just did; the
 * knobs, a part each, for the row picked (yellow). In a cell the four parts in their colours: PTRN the notes, DENS how much, ORDER none (the knobs say it),
 * TRANS from the middle down or up, TUPL the figure's hits, as long as its CHANCE. White the one on (with a yellow frame: the
 * parts have been moved off it), green the one waiting; under the row, the time until it moves by itself */
#define VX 51
#define VW 23
#define VCW 22 /* a cell */
#define VC 30
#define VH 35
#define SX 191 /* X-Y, SNAP */
#define TITLE_Y 198
#define NUMS_Y 215
#define COL_ROW RGB(255, 205, 60)
#define COL_SNAP RGB(90, 190, 255)
static uint8_t vr_list[VROWS][VCELLS], vr_n[VROWS]; /* a route being made: its cells; the first one's key still held */
static uint32_t vr_at[VROWS];
static uint8_t v_ask[VROWS];                  /* asked for, not yet handed to audio() */
static uint32_t vr_sig[VROWS], vl_sig[VROWS]; /* what is drawn */

static int var_wait(int r) { /* the cell of row r waiting, 1..6; 0 none */
  int c = v_ask[r] ? v_ask[r] : var_ask_done != var_ask_n ? (int)(var_ask >> (r * 3) & 7) : 0;
  return c ? c % 7 : var_pend[r];
}

/* a pattern, small: its steps from x, step px each, w px wide, from its lowest note (at y + h) to its highest */
static void draw_notes(const pat_t *P, int kit, int x, int step, int w, int y, int h, int thick, uint16_t col) {
  int lo = 127, hi = 0;
  for (int pass = 0; pass < 2; pass++) {
    for (int s = 0; s < P->len && s < PSTEPS; s++) {
      for (int j = 0; j < 4; j++) {
        int n = kit && P->note[s][j] ? P->note[s][j] % 12 + 12 : P->note[s][j];
        if (!n) {
          continue;
        }
        if (pass) {
          rect(x + s * step / 2, y + (hi > lo ? (hi - n) * h / (hi - lo) : h / 2), w, thick, col);
        }
        if (!pass) {
          lo = n < lo ? n : lo, hi = n > hi ? n : hi;
        }
      }
    }
  }
}
static int long_pat(int c) { /* one of group c's patterns is longer than 16 steps */
  int n = 0;
  for (int t = 0; t < TRACKS; t++) {
    n |= grp[c][t].len > 16;
  }
  return n;
}
static int row_y(int r) { return VY + (r == R_PTRN ? 0 : r + 1) * VH; }
static void draw_var_cell(int r, int c) {
  int x = VX + c * VW, y = row_y(r), on = var_cur[r] == c + 1, wait = var_wait(r) == c + 1;
  if (!(var.there[r] >> c & 1)) {
    rect(x, y, VCW, VC, BLACK);
    frame(x, y, VCW, VC, GRID);
    tiny_h(x + 8, y + 8, (char)('A' + c), RGB(110, 110, 110), 2);
    return;
  }
  rect(x, y, VCW, VC, on ? WHITE : RGB(26, 26, 30));
  for (int t = 0; t < TRACKS && r != R_ORDER; t++) {
    int v = var.cell[r][c][t], yy = y + 1 + t * 7, x0 = x + 1;
    uint16_t col = on ? CHDRK[t] : CHCOL[t];
    if (r == R_PTRN) {
      draw_notes(&grp[c][t], tp[t].engine == E_DRUM, x0, long_pat(c) ? 1 : 2, 1, yy, 5, 1, col);
    } else if (r == R_DENS) {
      rect(x0, yy, v ? 1 + v * 14 / 127 : 1, 6, col);
    } else if (r == R_TRANS) {
      int n = m_trans(v), a = n < 0 ? -n : n, w = a > 12 ? 7 : (a * 6 + 11) / 12; /* an octave most of the way, two all of it */
      rect(n < 0 ? x0 + 7 - w : x0 + 7, yy, w + 1, 6, col);
    } else if (!(v & 31)) {
      rect(x0, yy + 3, 15, 1, col);
    } else {
      int n = v >> 5 < MK_MIX ? MK_N[v >> 5] : 8, w = 3 + (v & 31) * 12 / MK_LV;
      for (int i = 0; i < n; i++) { /* its hits, a gap between */
        int a = i * (w + 1) / n, b = (i + 1) * (w + 1) / n;
        rect(x0 + a, yy, b - a > 1 ? b - a - 1 : 1, b - a > 1 || !(i & 1) ? 6 : 2, col);
      }
    }
  }
  tiny_h(x + 16, y + 15, (char)('A' + c), on ? BLACK : WHITE, 2);
  if (wait || (on && !var_same(r, c))) {
    uint16_t f = wait ? COL_GO : RGB(255, 190, 0);
    frame(x, y, VCW, VC, f);
    frame(x - 1, y - 1, VCW + 2, VC + 2, f);
  }
}
static uint32_t var_line_sig(int r) {
  int go = seq_play && clk_sync(store.clk[2]) != SY_NOTE;
  return !EVERY[var.every[r]] ? 0 : 1u | (uint32_t)(go ? var_bars[r] * 4 + mk_beat : 0) << 1 | (uint32_t)(var_pause >> r & 1) << 8 | (uint32_t)var.every[r] << 9 | (uint32_t)go << 12;
}
static uint16_t row_bg(int r) { return r == var_row ? RGB(62, 52, 14) : BLACK; }
static void draw_var_line(int r) { /* the time left; stopped, all of it, dim */
  int y = row_y(r) + VC + 1, all = EVERY[var.every[r]] * 4, left = all - var_bars[r] * 4 - mk_beat, go = seq_play && clk_sync(store.clk[2]) != SY_NOTE;
  vl_sig[r] = var_line_sig(r);
  rect(VX, y, VCELLS * VW - 1, 1, row_bg(r));
  if (vl_sig[r] && (!go || left > 0)) {
    rect(VX, y, (VCELLS * VW - 1) * (go ? left : all) / all, 1, var_pause >> r & 1 ? RGB(255, 190, 0) : go ? COL_GO : RGB(40, 100, 48));
  }
}
static uint32_t var_row_sig(int r) {
  return (uint32_t)var_cur[r] | (uint32_t)var_wait(r) << 3 | (uint32_t)(var_cur[r] && !var_same(r, var_cur[r] - 1)) << 6 | (uint32_t)(var_row == r) << 7 | (uint32_t)vr_n[r] << 8 |
         (uint32_t)var.there[r] << 12;
}
static void draw_var_row(int r) {
  int y = row_y(r);
  vr_sig[r] = var_row_sig(r);
  rect(0, y - 2, VX + VCELLS * VW, VH, row_bg(r));
  wide(0, y + 4, VRNAME[r], r == var_row ? COL_ROW : RGB(190, 190, 190));
  for (int c = 0; c < VCELLS; c++) {
    draw_var_cell(r, c);
  }
  draw_var_line(r);
}

/* ---- VAR MOVES: how each row moves by itself */
static void draw_moves(void) {
  mid_clear();
  for (int i = 0; i < ROW_N; i++) {
    int r = ROW_LIST[i], y = MID_Y + 2 + i * 29, e = EVERY[var.every[r]], sel = r == var_row, held = var_pause >> r & 1;
    char s[16] = "", n[8];
    uint16_t dark = RGB(76, 76, 80), col = held ? RGB(255, 190, 0) : COL_GO;
    rect(0, y, SCREEN_W, 27, sel ? RGB(62, 52, 14) : RGB(20, 20, 23));
    text(6, y + 5, VRNAME[r], sel ? COL_ROW : e ? WHITE : dark, FONT_SMALL);
    if (!e) {
      text(200 - text_width("OFF", FONT_SMALL), y + 5, "OFF", dark, FONT_SMALL);
      continue;
    }
    int x = text(58, y + 5, WNAME[var.way[r]], WHITE, FONT_SMALL);
    if (var.way[r] == W_ROUTE) {
      for (int j = 0; j < var.rlen[r]; j++) {
        s[j] = (char)('A' + var.route[r][j]), s[j + 1] = 0;
      }
      text(x + 4, y + 5, s, COL_GO, FONT_SMALL);
      s[0] = 0;
    }
    format_int(s, e);
    cat(s, " BAR");
    text((held ? 190 : 200) - text_width(s, FONT_SMALL), y + 5, s, col, FONT_SMALL);
    if (held) { /* the pause */
      rect(192, y + 8, 3, 10, col);
      rect(197, y + 8, 3, 10, col);
    }
    format_int(n, mk_pct(var.chance[r]));
    cat(n, "%");
    text(237 - text_width(n, FONT_SMALL), y + 5, n, var.chance[r] < MK_LV ? WHITE : RGB(130, 130, 134), FONT_SMALL);
  }
}

/* ---- COND: the X-Y field with the point on it and AUTO's box; and the part's six variables with X's and Y's amounts, which MAP sets */
#define COL_X RGB(90, 220, 255)
#define COL_Y RGB(255, 170, 70)
#define COL_BOX RGB(10, 40, 16) /* AUTO's box, inside */

static void amount_str(char *v, int a);
static void draw_xy(void) { /* X-Y on the main screen: its field; AUTO's box while it goes */
  int px = SX + 2 + clamp(cond_x - 1, 0, 126) * 42 / 126, py = VY + 43 - clamp(cond_y - 1, 0, 126) * 42 / 126;
  rect(SX - 1, VY - 2, SCREEN_W - SX + 1, 50, BLACK);
  if (auto_on) {
    int x0 = SX + 2 + (auto_c[0] - auto_r[0] - 1) * 42 / 126, x1 = SX + 2 + (auto_c[0] + auto_r[0] - 1) * 42 / 126;
    int y0 = VY + 43 - (auto_c[1] + auto_r[1] - 1) * 42 / 126, y1 = VY + 43 - (auto_c[1] - auto_r[1] - 1) * 42 / 126;
    rect(x0, y0, x1 - x0 + 1, y1 - y0 + 1, COL_BOX);
    frame(x0, y0, x1 - x0 + 1, y1 - y0 + 1, RGB(40, 120, 50));
  }
  frame(SX, VY - 1, 47, 47, DIM);
  line(SX + 23, VY, SX + 23, VY + 44, GRID);
  line(SX + 1, VY + 22, SX + 45, VY + 22, GRID);
  line(px, VY, px, VY + 44, COL_X);
  line(SX + 1, py, SX + 45, py, COL_Y);
  rect(px - 2, py - 2, 5, 5, WHITE);
}
static uint32_t snap6_sig, snap6_at;
static int snap_kept(void) { /* the parts are still as the snapshot that came in last (X and Y, which are above it and move by themselves, apart) */
  const snap_t *N = &snaps[(snap_cur - 1) & 15];
  snap_t now;
  int p = SNAP_PTRN ? snap_cell(N) : 0;
  snap_take(&now, tps, mkp, cond_x, cond_y);
  for (int t = 0; t < TRACKS; t++) {
    for (unsigned j = 0; j < sizeof now.v[0]; j++) {
      if ((now.v[t][j] ^ N->v[t][j]) & (j < 4 ? 127 : 255)) { /* (their bit 7: PTRN's cell, MAP's rows) */
        return 0;
      }
    }
  }
  return !p || p - 1 == pt_on || !(var.there[R_PTRN] >> (p - 1) & 1);
}
static uint32_t snap6_now(void) {
  uint32_t s = 0;
  for (int i = 0; i < 6; i++) {
    s |= (uint32_t)(snaps[i].x >> 7) << i;
  }
  return s | (uint32_t)snap_cur << 6 | (uint32_t)snap_req << 11 | (uint32_t)(snap_cur && snap_kept()) << 16 | (snap_req ? millis() / 150 & 1 : 0) << 17 | 1u << 31;
}
static void draw_snap6(void) { /* SNAP 1-6, beside ORDER, TRANS and TUPL: there; waiting (it blinks); in effect (filled), or changed since (framed). Above: 7-16, waiting or in */
  uint32_t s = snap6_sig = snap6_now();
  int cur = snap_cur, req = snap_req, kept = s >> 16 & 1, blink = s >> 17 & 1, n = req > 6 ? req : cur > 6 && !req ? cur : 0;
  rect(SX - 1, VY + 54, SCREEN_W - SX + 1, 12, BLACK);
  for (int j = 0; j < 4; j++) {
    tiny(SX + j * 6, VY + 57, "SNAP"[j], RGB(170, 170, 170));
  }
  if (n) {
    uint16_t col = req ? COL_GO : COL_SNAP;
    int fill = req ? blink : kept;
    if (fill) {
      rect(SX + 31, VY + 55, 16, 11, col);
    }
    tiny_num(SX + 34, VY + 57, n, fill ? BLACK : col);
  }
  for (int i = 0; i < 6; i++) {
    int x = SX + i % 2 * 24, y = VY + 70 + i / 2 * 35, there = snaps[i].x >> 7, wait = req == i + 1, on = cur == i + 1 && there, fill = wait ? blink : on && kept;
    uint16_t col = wait ? COL_GO : COL_SNAP;
    char c[2] = {(char)('1' + i), 0};
    rect(x, y, 23, 30, fill ? col : there ? RGB(20, 40, 56) : BLACK);
    if (wait || on || !there) {
      frame(x, y, 23, 30, wait || on ? col : GRID);
    }
    if (wait || on) {
      frame(x + 1, y + 1, 21, 28, col);
    }
    text_k(x + 4, y + 1, c, fill ? BLACK : there ? col : RGB(70, 70, 70), 2, 2);
  }
}

#define FLD_W 126 /* what X goes over, from x 8 */
#define FLD_H 130 /* and Y, up from FLD_B */
#define FLD_B 171
static void draw_field(void) {
  int px = 8 + clamp(cond_x - 1, 0, 126) * FLD_W / 126, py = FLD_B - clamp(cond_y - 1, 0, 126) * FLD_H / 126;
  rect(4, MID_Y, FLD_W + 10, FLD_H + 12, BLACK);
  frame(5, 36, FLD_W + 7, FLD_H + 10, DIM);
  { /* AUTO's box, there also while it is off, and where the point has been */
    int x0 = 8 + (auto_c[0] - auto_r[0] - 1) * FLD_W / 126, x1 = 8 + (auto_c[0] + auto_r[0] - 1) * FLD_W / 126, n = auto_w < TRAIL ? (int)auto_w : TRAIL;
    int y0 = FLD_B - (auto_c[1] + auto_r[1] - 1) * FLD_H / 126, y1 = FLD_B - (auto_c[1] - auto_r[1] - 1) * FLD_H / 126;
    rect(x0, y0, x1 - x0 + 1, y1 - y0 + 1, auto_on ? COL_BOX : RGB(8, 22, 10));
    line(8 + FLD_W / 2, 37, 8 + FLD_W / 2, FLD_B + 3, GRID); /* the middle: nothing moved */
    line(6, FLD_B - FLD_H / 2, FLD_W + 10, FLD_B - FLD_H / 2, GRID);
    frame(x0, y0, x1 - x0 + 1, y1 - y0 + 1, auto_on ? COL_GO : RGB(50, 110, 56));
    for (int i = n; i > 0; i--) {
      int at = (int)((auto_w - (uint32_t)i) % TRAIL);
      rect(7 + clamp(auto_tr[at][0] - 1, 0, 126) * FLD_W / 126, FLD_B - 1 - clamp(auto_tr[at][1] - 1, 0, 126) * FLD_H / 126, 3, 3, i > 4 ? DIM : RGB(180, 180, 180));
    }
  }
  if (range_goes() && range_by() != TB_WALK) { /* the tempo's ends, on the axis it goes by */
    char s[8];
    int by = range_by(), neg = by == TB_NX || by == TB_NY, ax = by == TB_X || by == TB_NX;
    format_int(s, (neg ? range_hi() : range_lo()) * tempo_x);
    text(7, FLD_B - 13, s, COL_GO, FONT_SMALL);
    format_int(s, (neg ? range_lo() : range_hi()) * tempo_x);
    text(ax ? FLD_W + 10 - text_width(s, FONT_SMALL) : 7, ax ? FLD_B - 13 : 38, s, COL_GO, FONT_SMALL);
  }
  line(px, 37, px, FLD_B + 3, COL_X);
  line(6, py, FLD_W + 10, py, COL_Y);
  rect(px - 3, py - 3, 7, 7, WHITE);
}

static void draw_cond(void) { /* COND: X-Y, and what X and Y move in this part: the amounts, and as bars; from the right: down */
  int n = 0, i = 0;
  draw_field();
  rect(FLD_W + 14, MID_Y, SCREEN_W - FLD_W - 14, 178 - MID_Y, BLACK);
  for (int v = 0; v < V_ROWS; v++) {
    n += *cond_p(cur_trk, v, 0) != 64 || *cond_p(cur_trk, v, 1) != 64;
  }
  int pitch = n > 4 ? 140 / n : 35;
  for (int v = 0; v < V_ROWS; v++) {
    int ax = *cond_p(cur_trk, v, 0) - 64, ay = *cond_p(cur_trk, v, 1) - 64, y = MID_Y + 3 + i * pitch, right = 238;
    if (!ax && !ay) {
      continue;
    }
    i++;
    if (v < V_ALL) {
      text(145, y - 1, VNAME[v], WHITE, FONT_SMALL);
    } else {
      tall(145, y - 1, var_name(cur_trk, v), COL_TONE);
    }
    for (int a = 1, by = y + 14; a >= 0; a--) {
      int amt = a ? ay : ax, w = (amt < 0 ? -amt : amt) * 92 / 63;
      char s[8];
      if (!amt) {
        continue;
      }
      amount_str(s, amt);
      text(right - text_width(s, FONT_SMALL), y - 1, s, a ? COL_Y : COL_X, FONT_SMALL);
      right -= 27;
      if (n > 6) { /* (no room for bars) */
        continue;
      }
      rect(amt < 0 ? 238 - clamp(w, 1, 93) : 145, by, clamp(w, 1, 93), 3, a ? COL_Y : COL_X);
      by += 4;
    }
  }
  if (!n) {
    text(145, 94, "SET IN MAP", DIM, FONT_SMALL);
  }
}
static void draw_map(void) { /* the part's six variables and two of OSC's knobs, how much X and Y move each */
  mid_clear();
  tiny_h(125, 36, 'X', COL_X, 1);
  tiny_h(201, 36, 'Y', COL_Y, 1);
  for (int v = 0; v < V_ROWS; v++) {
    int y = MID_Y + 12 + v * 16, sel = cond_sel == v, any = *cond_p(cur_trk, v, 0) != 64 || *cond_p(cur_trk, v, 1) != 64;
    if (sel) {
      rect(0, y, SCREEN_W, 16, RGB(62, 52, 14));
    }
    text(6, y, var_name(cur_trk, v), sel ? COL_ROW : v < V_ALL ? any ? WHITE : DIM : any ? COL_TONE : RGB(150, 100, 56), FONT_SMALL);
    for (int a = 0; a < 2; a++) {
      char s[8] = "-";
      int amt = *cond_p(cur_trk, v, a) - 64;
      if (amt) {
        amount_str(s, amt);
      }
      text(128 + a * 76 - text_width(s, FONT_SMALL) / 2, y, s, !amt ? RGB(76, 76, 80) : a ? COL_Y : COL_X, FONT_SMALL);
    }
  }
}

/* ---- SNAP: the 16 snapshots, each on its white key (F3 .. G5): there, waiting for the bar, the last one in */
static void draw_snap_cell(int i, int blink) {
  int x = 1 + i % 8 * 30, y = MID_Y + 1 + i / 8 * 72, there = snaps[i].x >> 7;
  int wait = snap_req == i + 1, fill = wait ? blink : snap_cur == i + 1;
  uint16_t col = wait ? COL_GO : WHITE;
  char s[4];
  format_int(s, i + 1);
  rect(x, y, 28, 70, fill ? col : BLACK);
  frame(x, y, 28, 70, wait ? col : there ? DIM : GRID);
  text_k(x + 6, y + 8, s, fill ? BLACK : there && (i < sa_last || wait) ? WHITE : DIM, i < 9 ? 2 : 1, 2);
  const char *k = NOTE_S[(KEY_FIRST_NOTE + WHITE_KEY[i]) % 12];
  text(x + (28 - text_width(k, FONT_SMALL)) / 2, y + 46, k, fill ? BLACK : there && i < sa_last ? DIM : GRID, FONT_SMALL);
}

static void draw_snap(void) {
  mid_clear();
  for (int i = 0; i < SNAPS; i++) {
    draw_snap_cell(i, 1);
  }
}

/* ---- the matrix page: the four routes where the scope is, the chosen one lit */
static uint8_t route; /* the route KNOB1 picked, 0..3 */

static const char *dname(int d) { return d < 2 ? ELABEL[patch.engine][d] : DNAME[d]; }

static void amount_str(char *v, int a) { /* +n, -n or 0 */
  if (a > 0) {
    v[0] = '+';
    format_int(v + 1, a);
  } else {
    format_int(v, a);
  }
}

static void draw_matrix(void) {
  mid_clear();
  for (int r = 0; r < ROUTES; r++) {
    const uint8_t *m = patch.mtx[r];
    int y = MID_Y + 10 + r * 36, on = m[0] != S_OFF && m[2] != 64;
    uint16_t c = r == route ? COL : on ? WHITE : DIM;
    char s[40] = "", num[12];
    if (r == route) {
      frame(2, y - 8, 236, 34, c);
    }
    num[0] = (char)('1' + r), num[1] = 0;
    text(8, y + 1, num, c, FONT_SMALL);
    text(30, y + 1, SNAME[m[0] % S_COUNT], c, FONT_SMALL);
    if (m[0] == S_OFF) {
      continue;
    }
    text(84, y + 1, ">", DIM, FONT_SMALL);
    text(100, y + 1, dname(m[1] % D_COUNT), c, FONT_SMALL);
    amount_str(s, m[2] - 64);
    text(228 - text_width(s, FONT_SMALL), y + 1, s, c, FONT_SMALL);
  }
}

/* the value a knob edits: the sound's pages in the patch, ARP and SEQ in the store (apart from the presets) */
static uint8_t *knob_val(int pg, int k) {
  if (pg == PG_PAS && k == 3) {
    return &pas.rate; /* TIME: the part's RATE */
  }
  return pg == PG_CLK ? &store.clk[k ? 2 : 0] : /* (SWING and OUTPUT are not of these) */ pg == PG_PAS ? &pas.k[k] : &patch.p[pg][k];
}

static void draw_num_tag(int k) { /* VAR: over the number of part k + 1: whose, and what; TUPL: the RATIO */
  int x = k * 60;
  rect(x, TITLE_Y, 60, NUMS_Y - TITLE_Y, BLACK);
  ch_tag(x + 4, TITLE_Y, k, CHCOL[k]);
  text(x + 17, TITLE_Y, var_row == R_PTRN ? "LEVEL" : var_row == R_TUPL ? MK_S[mkp[k].ratio & 7] : VRNAME[var_row], var_row == R_TUPL ? WHITE : DIM, FONT_SMALL);
}
static void big_text(int x, int y, const char *s, uint16_t col) { /* in the 60 from x, 32 high: big, or, where that is too wide, the small letters twice as high */
  if (text_width(s, FONT_BIG) <= 48) {
    text(x + (60 - text_width(s, FONT_BIG)) / 2, y, s, col, FONT_BIG);
  } else {
    text_k(x + (60 - text_width(s, FONT_SMALL)) / 2, y, s, col, 1, 2);
  }
}
static void knob_text(int k, const char *label, const char *s, int font) {
  int x = k * 60;
  rect(x, 178, 60, 54, BLACK);
  text(x + (60 - text_width(label, FONT_SMALL)) / 2, 180, label, DIM, FONT_SMALL);
  if (font == FONT_BIG) {
    text(x + (60 - text_width(s, font)) / 2, 198, s, WHITE, font);
  } else {
    big_text(x, 198, s, WHITE);
  }
}

static int row_str(int t, char *v) { /* the row's number of part t, as it is now; its font */
  int n = var_get(&tps[t], &mkp[t], var_row);
  v[0] = 0;
  if (var_row == R_ORDER) {
    cat(v, ONAME[n % O_COUNT]);
    return FONT_SMALL;
  }
  if (var_row == R_TRANS) {
    amount_str(v, m_trans(n));
  } else {
    format_int(v, var_row == R_PTRN ? part_level(t) : var_row == R_DENS ? m_dens(n) : mk_pct(n & 31));
  }
  return FONT_BIG;
}
static void draw_knob(int k) {
  char v[12];
  if (save_dlg || page == PG_KEYS) { /* (KEYS: the keyboard is there) */
    return;
  }
  if (page == PG_MTX) { /* ROUTE SOURCE DEST AMOUNT, for the chosen route */
    static const char *const ML[4] = {"ROUTE", "SOURCE", "DEST", "AMOUNT"};
    const uint8_t *m = patch.mtx[route];
    if (k == 1 || k == 2) {
      knob_text(k, ML[k], k == 1 ? SNAME[m[0] % S_COUNT] : dname(m[1] % D_COUNT), FONT_SMALL);
      return;
    }
    if (k == 0) {
      format_int(v, route + 1);
    } else {
      amount_str(v, m[2] - 64);
    }
    knob_text(k, ML[k], v, FONT_BIG);
    return;
  }
  if (page == PG_MAP) { /* the part, what X and Y move, and how much */
    static const char *const ML[4] = {"CH", "PARAM", "X AMT", "Y AMT"};
    if (k == 0) {
      format_int(v, cur_trk + 1);
    } else if (k > 1) {
      amount_str(v, *cond_p(cur_trk, cond_sel, k - 2) - 64);
    }
    knob_text(k, k == 1 && map_pick ? "DEST" : ML[k], k == 1 ? var_name(cur_trk, cond_sel) : v, k == 1 ? FONT_SMALL : FONT_BIG);
    return;
  }
  if (page == PG_COND) {
    static const char *const AL[4] = {"RANGE X", "RANGE Y", "EVERY", "AUTO"};
    if (k < 2) {
      format_int(v, auto_r[k]);
    }
    knob_text(k, AL[k], k < 2 ? v : k == 2 ? AENAME[auto_every] : auto_on ? "ON" : "OFF", k < 2 ? FONT_BIG : FONT_SMALL);
    return;
  }
  if (page == PG_SNAP) { /* when one comes in by hand; how they go by themselves */
    static const char *const SL[4] = {"RECALL", "WAY", "EVERY", "LAST"};
    int num = k == 3 || (k == 2 && sa_every);
    format_int(v, k == 3 ? sa_last : EVERY[sa_every]);
    knob_text(k, SL[k], num ? v : k == 0 ? (store.snap_bar ? "BAR" : "NOW") : k == 1 ? SANAME[sa_way] : "OFF", num ? FONT_BIG : FONT_SMALL);
    return;
  }
  if (page == PG_RANGE) {
    static const char *const TL[4] = {"LOW", "HIGH", "BY", "EVERY"};
    format_int(v, (k ? range_hi() : range_lo()) * tempo_x);
    knob_text(k, TL[k], k < 2 ? v : k == 2 ? TBNAME[range_by()] : AENAME[range_every()], k < 2 ? FONT_BIG : FONT_SMALL);
    return;
  }
  if (page == PG_MKV) { /* which part, and its RATIO CHANCE STAY */
    static const char *const MKL[4] = {"CH", "RATIO", "CHANCE", "STAY"};
    const mk_t *K = &mkp[cur_trk];
    format_int(v, k == 0 ? cur_trk + 1 : mk_pct(k == 2 ? K->chance : K->stay));
    knob_text(k, MKL[k], k == 1 ? MK_S[K->ratio & 7] : v, FONT_BIG);
    return;
  }
  if (page == PG_VAR) { /* the row's number of part k + 1 */
    row_str(k, v);
    rect(k * 60, NUMS_Y, 60, SCREEN_H - NUMS_Y, BLACK);
    big_text(k * 60, NUMS_Y - 2, v, WHITE);
    if (!keys_msg[0]) {
      draw_num_tag(k);
    }
    return;
  }
  if (page == PG_MOVE) { /* ROW WAY EVERY CHANCE; SEL held, TAKE */
    int e = EVERY[var.every[var_row]];
    if (k == 3 && !button_held(BTN_SEL)) {
      format_int(v, mk_pct(var.chance[var_row]));
      knob_text(k, "CHANCE", v, FONT_BIG);
      return;
    }
    if (k == 2 && e) {
      format_int(v, e);
      knob_text(k, "EVERY", v, FONT_BIG);
    } else {
      static const char *const VL[4] = {"ROW", "WAY", "EVERY", "TAKE"};
      knob_text(k, VL[k], k == 0 ? VRNAME[var_row] : k == 1 ? WNAME[var.way[var_row]] : k == 2 ? "OFF" : TKNAME[var.take], FONT_SMALL);
    }
    return;
  }
  if (page == PG_TOOLS) {
    static const char *const TL[4] = {"ROTATE", "PITCH", "SPREAD", "REVERSE"};
    if (k == 3) {
      knob_text(k, TL[k], tool_v[3] ? "ON" : "OFF", FONT_SMALL);
      return;
    }
    if (k == 2) {
      v[0] = 'x';
      format_int(v + 1, tool_v[2] + 1);
    } else {
      amount_str(v, tool_v[k]);
    }
    knob_text(k, TL[k], v, FONT_BIG);
    return;
  }
  if (page == PG_PAT) { /* SCROLL STEP NOTE LENGTH */
    static const char *const PTL[4] = {"SCROLL", "STEP", "NOTE", "LENGTH"};
    v[0] = 0;
    if (k == 0) {
      if (!pat_kit()) {
        note_name(v, pat_lo);
      }
      knob_text(k, PTL[k], v[0] ? v : "ALL", v[0] && text_width(v, FONT_BIG) <= 60 ? FONT_BIG : FONT_SMALL);
    } else if (k == 2) { /* the lowest of the step's notes, + a chord */
      const uint8_t *N = pat_p->note[pat_step];
      int lo = 127;
      if (pat_step >= pat_p->len || !N[0]) {
        knob_text(k, PTL[k], pat_step >= pat_p->len ? "NEW" : "REST", FONT_SMALL);
        return;
      }
      for (int j = 0; j < 4; j++) {
        lo = N[j] && N[j] < lo ? N[j] : lo;
      }
      if (pat_kit()) {
        cat(v, KNAME[lo % 12]);
      } else {
        note_name(v, lo);
      }
      cat(v, N[1] ? "+" : "");
      knob_text(k, PTL[k], v, text_width(v, FONT_BIG) <= 60 ? FONT_BIG : FONT_SMALL);
    } else {
      format_int(v, k == 1 ? pat_step + 1 : pat_p->len);
      knob_text(k, PTL[k], v, FONT_BIG);
    }
    return;
  }
  if (page == PG_CLK && k == 3) {
    knob_text(k, CL[k], store.outmode ? "MOD" : "LINE", FONT_SMALL);
    return;
  }
  if (page == PG_CLK && k == 2) {
    format_int(v, 50 + swing);
    knob_text(k, CL[k], v, FONT_BIG);
    return;
  }
  int val = *knob_val(page, k);
  if (page == PG_CLK) { /* TEMPO SYNC */
    int sync = clk_sync(store.clk[2]);
    if (k == 0 && sync == SY_INT) {
      format_int(v, seq_bpm(val) * tempo_x);
      knob_text(k, CL[k], v, FONT_BIG);
    } else {
      knob_text(k, CL[k], SYNAME[sync], FONT_SMALL); /* (EXT, NOTE: the steps come in) */
    }
    return;
  }
  if (page == PG_PAS) { /* ORDER DENSITY TRANS TIME */
    if (k == 0) {
      knob_text(k, PL[k], ONAME[m_order(val)], FONT_SMALL);
    } else if (k == 3) {
      knob_text(k, PL[k], RATE_S[arp_rate(val)], FONT_SMALL);
    } else if (k == 2) {
      amount_str(v, m_trans(val));
      knob_text(k, PL[k], v, FONT_BIG);
      if (key_tr[cur_trk]) { /* and what the keys add */
        char s[12] = "KEY";
        amount_str(v, key_tr[cur_trk]);
        cat(s, v);
        rect(120, 178, 60, 20, BLACK);
        text(120 + (60 - text_width(s, FONT_SMALL)) / 2, 180, s, COL_GO, FONT_SMALL);
      }
    } else {
      format_int(v, m_dens(val));
      knob_text(k, PL[k], v, FONT_BIG);
    }
    return;
  }
  if (page == PG_CYC) { /* CYCLE STEP LEVEL LENGTH */
    static const char *const CYL[4] = {"CYCLE", "STEP", "LEVEL", "LENGTH"};
    if (k == 0) {
      knob_text(k, cyc_pick ? "DEST" : CYL[k], cyc_name(pas.to[cyc_sel]), FONT_SMALL);
    } else {
      int to = pas.to[cyc_sel], lv = lv_ok(to, pas.cyc[cyc_sel][cyc_col]);
      if (k == 2 && to == C_ACC && lv == LV_REST) {
        knob_text(k, CYL[k], "REST", FONT_SMALL);
        return;
      }
      format_int(v, k == 1 ? cyc_col + 1 : k == 2 ? lv + 1 : clamp(pas.clen[cyc_sel], 1, CYCN));
      if (k == 2 && to >= C_TONE) {
        amount_str(v, lv - TONE_MID);
      }
      knob_text(k, CYL[k], k == 2 && lv == lv_lot(to) ? "?" : v, FONT_BIG);
    }
    return;
  }
  const char *label = page == PG_MAIN && k < 2 ? ELABEL[patch.engine][k] : PLABEL[page][k];
  if (page == PG_LFO && k == 2) {
    knob_text(k, label, TNAME[val >> 5], FONT_SMALL);
    return;
  }
  if (page == PG_LFO2) { /* SHAPE KEYSYNC PHASE FADE */
    if (k == 0) {
      knob_text(k, label, LNAME[lfo_shape(val)], FONT_SMALL);
    } else if (k == 1) {
      knob_text(k, label, val >= 64 ? "KEY" : "FREE", FONT_SMALL);
    } else if (k == 3 && !val) {
      knob_text(k, label, "OFF", FONT_SMALL);
    } else {
      format_int(v, k == 2 ? val * 360 / 128 : val); /* PHASE in degrees */
      knob_text(k, label, v, FONT_BIG);
    }
    return;
  }
  if (page == PG_MAIN && k < 2 && is_chip(patch.engine)) { /* WAVE: its name; COLOR: what it does for that wave */
    int m = chip_mode(patch.p[PG_MAIN][0]);
    if (k == 0) {
      knob_text(k, "WAVE", CNAME[m], FONT_SMALL);
    } else {
      format_int(v, val);
      knob_text(k, CCOLOR[m], v, FONT_BIG);
    }
    return;
  }
  if (page == PG_MAIN && k < 2 && patch.engine == E_DRUM) { /* TUNE DECAY: 0 as the kit is */
    amount_str(v, val - 64);
    knob_text(k, label, v, FONT_BIG);
    return;
  }
  if (page == PG_MAIN && k == 1 && patch.engine == E_FM) {
    knob_text(k, label, RATIO_S[val * RATIO_N >> 7], FONT_BIG);
    return;
  }
  format_int(v, page == PG_GLO && k == 0 ? val >> 5 : val);
  knob_text(k, label, v, FONT_BIG);
}

/* the warning over the middle: unsaved changes and a turn of PRESETS (the font has ASCII only) */
#define WARN_MS 3000u
static uint8_t warn_on;
static uint32_t warn_at;

static void draw_warn(void) {
  mid_clear();
  frame(8, 40, 224, 104, COL_REC);
  frame(9, 41, 222, 102, COL_REC);
  centered(52, "SAVE?", COL_REC, FONT_BIG);
  centered(92, "SAVE: SAVE IT FIRST", WHITE, FONT_SMALL);
  centered(114, "TURN AGAIN: DISCARD", WHITE, FONT_SMALL);
}

/* ---- the dialogs: SAVE asks where to (PRESETS picks the slot); with SEL held (SHIFT), SAVE loads the factory
 * sound, REC empties the part's pattern. Each answered YES
 * (SAVE) or NO (SEL); 15 s with nothing is NO */
#define SAVE_DLG_MS 15000u
#define TOAST_MS 1200u
static uint8_t save_to, toast_on; /* save_to: the slot (SAVE) or the pattern (COPY) */
static uint32_t save_dlg_at, toast_at;
static char toast_s[28];

static int overlay(void) { return warn_on || save_dlg || toast_on; } /* something over the middle */

static void draw_save_dlg(void) {
  uint16_t col = save_dlg == DLG_SAVE ? RGB(255, 200, 80) : RGB(255, 70, 60);
  char s[40] = "";
  mid_clear();
  frame(8, 40, 224, 104, col);
  frame(9, 41, 222, 102, col);
  const char *title = "", *more = "";
  switch (save_dlg) {
    case DLG_SAVE: { /* where to; what is there now, to be overwritten */
      const patch_t *t = &store.mem_patch[save_to][0];
      title = "SAVE TO MEMORY", more = "PRESETS: ANOTHER SLOT";
      s[0] = 'P';
      format_int(s + 1, save_to + 1);
      centered(74, s, col, FONT_BIG);
      s[0] = 0;
      if (save_to == store.slot) {
        cat(s, "THIS PRESET");
      } else {
        cat(s, "NOW: ");
        cat(s, ENAME[t->engine % E_COUNT]);
        cat(s, " ");
        cat(s, t->engine % E_COUNT == E_DRUM ? "KIT" : CHORDS[t->chord % CHORD_COUNT].name);
      }
      break;
    }
    case DLG_FACTORY:
      title = "LOAD THE FACTORY MEMORY";
      s[0] = 'P';
      format_int(s + 1, store.slot + 1);
      centered(74, s, col, FONT_BIG);
      s[0] = 0;
      cat(s, fac_old ? "THE OLD ONE, OF N 0.13" : modified ? "YOUR EDITS ARE LOST" : "(SAVE IT TO KEEP IT)");
      more = fac_old ? "PRESETS: THE NEW ONE" : "PRESETS: THE OLD ONE";
      break;
    case DLG_CLEAR:
      title = "EMPTY PATTERN A OF";
      cat(s, "CH");
      if (clr_all) {
        cat(s, "1-4");
      } else {
        format_int(s + 2, cur_trk + 1);
      }
      centered(74, s, col, FONT_BIG);
      s[0] = 0;
      if (clr_all) {
        cat(s, "ALL FOUR PARTS");
        break;
      }
      format_int(s, grp[rec_cell][cur_trk].len);
      cat(s, grp[rec_cell][cur_trk].len == 1 ? " STEP" : " STEPS");
      break;
    default:
      break;
  }
  char ttl[32] = "";
  cat(ttl, title);
  if (save_dlg == DLG_CLEAR) {
    ttl[14] = (char)('A' + rec_cell);
  }
  centered(48, ttl, WHITE, FONT_SMALL);
  centered(116, s, DIM, FONT_SMALL);
  /* the answers, where the knobs are */
  rect(0, 178, SCREEN_W, 54, BLACK);
  centered(182, "YES: SAVE    NO: SEL", WHITE, FONT_SMALL);
  centered(204, more, DIM, FONT_SMALL);
}

static void toast(const char *a, int num) { /* a word for a moment: "SAVED TO P3" */
  char n[12];
  toast_s[0] = 0;
  cat(toast_s, a);
  if (num) {
    format_int(n, num);
    cat(toast_s, n);
  }
  toast_on = 1, toast_at = millis();
}

static void draw_toast(void) {
  mid_clear();
  frame(8, 40, 224, 104, COL_GO);
  centered(84, toast_s, COL_GO, FONT_SMALL);
}

static uint8_t want_scope, want_all;

/* ---- MKV: the four parts, each its RATIO and CHANCE and the bar now: its four beats, or the figure where it is */
static uint32_t mk_sig(int t) { /* what a part's bar shows */
  const trk_t *k = &tr[t];
  return !seq_play ? 0 : 1u | (uint32_t)mk_beat << 1 | (k->fig ? (uint32_t)(k->fig | k->fig_m << 4 | k->fig_i << 8 | k->fig_b << 12) << 4 : 0) |
         (uint32_t)(mk_shot_done[t] != mk_shot[t]) << 24;
}
static uint32_t mk_drawn[TRACKS];

static void draw_mk_bar(int t) {
  const trk_t *k = &tr[t];
  int y = MID_Y + 1 + t * 36, fig = seq_play ? k->fig : 0, b0 = k->fig_b, m = k->fig_m, wait = seq_play && mk_shot_done[t] != mk_shot[t];
  char s[2] = {(char)('1' + t), 0};
  mk_drawn[t] = mk_sig(t);
  rect(0, y, 14, 33, fig ? COL_FIG : BLACK);
  if (t == cur_trk || wait) {
    frame(0, y, 14, 33, wait ? COL_FIG : WHITE);
  }
  text(3, y + 9, s, fig ? BLACK : CHCOL[t], FONT_SMALL);
  rect(83, y, SCREEN_W - 83, 34, BLACK);
  for (int b = 0; b < 4; b++) {
    int x = 84 + b * 39;
    if (fig && b >= b0 && b < b0 + m) {
      continue;
    }
    if (seq_play && b == mk_beat) {
      rect(x, y + 1, 37, 31, DIM);
    } else {
      frame(x, y + 1, 37, 31, GRID);
    }
  }
  for (int i = 0; i < fig; i++) {
    int x = 84 + b0 * 39 + i * m * 39 / fig, w = 84 + b0 * 39 + (i + 1) * m * 39 / fig - x - 2;
    if (i == k->fig_i - 1) {
      rect(x, y + 1, w, 31, COL_FIG);
    } else {
      frame(x, y + 1, w, 31, COL_FIG);
    }
  }
}

static void draw_mkv(void) {
  mid_clear();
  for (int t = 0; t < TRACKS; t++) {
    const mk_t *K = &mkp[t];
    char n[12];
    int y = MID_Y + 10 + t * 36;
    draw_mk_bar(t);
    text(20, y, MK_S[K->ratio & 7], K->chance ? WHITE : DIM, FONT_SMALL);
    format_int(n, mk_pct(K->chance));
    text(77 - text_width(n, FONT_SMALL), y, n, K->chance ? WHITE : DIM, FONT_SMALL);
  }
}

/* ---- the keyboard, on VAR and (FX) from anywhere. To move a key, move its line; the pictures and the lights follow */
enum { KD_MUTE, KD_ROW, KD_CELL, KD_VAR, KD_SNAP, KD_DO };
enum { DO_UNDO, DO_TOP, DO_TAP };
typedef struct {
  uint8_t what, n; /* KD_*; the part, R_*, the cell, VAR's 0 on 1 pause 2 by lot, the snapshot, or DO_* */
  const char *name;
} keydo_t;
static const keydo_t KEY_DO[KEY_COUNT] = {
    {KD_MUTE, 0, "M1"},      {KD_ROW, R_PTRN, "PTRN"}, {KD_MUTE, 1, "M2"},      {KD_ROW, R_DENS, "DENS"}, {KD_MUTE, 2, "M3"},
    {KD_ROW, R_ORDER, "ORDER"}, {KD_MUTE, 3, "M4"},    {KD_CELL, 0, "A"},       {KD_ROW, R_TRANS, "TRANS"}, {KD_CELL, 1, "B"},
    {KD_ROW, R_TUPL, "TUPL"}, {KD_CELL, 2, "C"},       {KD_CELL, 3, "D"},       {KD_VAR, 0, ">"},         {KD_CELL, 4, "E"},
    {KD_VAR, 1, "="},        {KD_CELL, 5, "F"},        {KD_VAR, 2, "?"},        {KD_SNAP, 0, "S1"},       {KD_SNAP, 1, "S2"},
    {KD_DO, DO_TAP, "TAP"},  {KD_SNAP, 2, "S3"},       {KD_DO, DO_TOP, "TOP"},  {KD_SNAP, 3, "S4"},       {KD_SNAP, 4, "S5"},
    {KD_DO, DO_UNDO, "UNDO"}, {KD_SNAP, 5, "S6"}};
static uint32_t keys_said;
static uint32_t keys_drawn;
static uint16_t keys_ms; /* how long it stays */
static void keys_say(const char *a, const char *b) {
  keys_ms = 1500;
  keys_msg[0] = 0;
  cat(keys_msg, a);
  cat(keys_msg, b);
  keys_said = millis();
}
static const char *const ROWLONG[VROWS] = {"DENSITY ", "ORDER ", "TRANSPOSE ", "TUPLET ", "PATTERN "};
static void row_title(char *s) { /* "DENSITY C", "DENSITY C > E": the row, its cell, the one waiting. * the parts are off it */
  int c = var_cur[var_row], w = var_wait(var_row);
  char l[2] = {(char)(c ? 'A' + c - 1 : '-'), 0};
  s[0] = 0;
  cat(s, ROWLONG[var_row]);
  cat(s, l);
  cat(s, c && !var_same(var_row, c - 1) ? "*" : "");
  if (w) {
    l[0] = (char)('A' + w - 1);
    cat(s, " > ");
    cat(s, l);
  }
}
enum { KS_NONE, KS_THERE, KS_ON, KS_WAITS };
static int key_state(int k) {
  const keydo_t *K = &KEY_DO[k];
  int n = K->n;
  switch (K->what) {
    case KD_MUTE: return mutes >> n & 1 ? KS_THERE : KS_ON;
    case KD_ROW: return n == var_row ? KS_ON : KS_THERE;
    case KD_CELL: return var_wait(var_row) == n + 1 ? KS_WAITS : var_cur[var_row] == n + 1 ? KS_ON : var.there[var_row] >> n & 1;
    case KD_VAR: return n == 1 && (var_pause >> var_row & 1) ? KS_ON : KS_THERE;
    case KD_SNAP: return snap_req == n + 1 ? KS_WAITS : !(snaps[n].x >> 7) ? KS_NONE : snap_cur == n + 1 ? KS_ON : KS_THERE;
    default: return n == DO_UNDO ? (undo_req ? KS_WAITS : undo.ok) : n == DO_TOP && top_req != top_done ? KS_WAITS : KS_THERE;
  }
}
static uint16_t key_col(int k) {
  const keydo_t *K = &KEY_DO[k];
  return K->what == KD_MUTE ? CHCOL[K->n] : K->what == KD_ROW ? COL_ROW : K->what == KD_CELL ? WHITE : K->what == KD_VAR ? COL_GO : K->what == KD_SNAP ? COL_SNAP : RGB(210, 210, 210);
}
static uint16_t half(uint16_t c, int n) { /* n eighths of a colour */
  return (uint16_t)((c >> 11) * n / 8 << 11 | (c >> 5 & 63) * n / 8 << 5 | (c & 31) * n / 8);
}
static uint32_t keys_sig(void) { /* what KEYS' pictures show */
  uint32_t s = var_row;
  for (int k = 0; k < KEY_COUNT; k++) {
    s = s * 16777619u + (uint32_t)key_state(k) + 1;
  }
  return s;
}
static const char BLACKS[12] = {0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0}; /* from F */
static void draw_title(void) { /* VAR: over the numbers: a moment what a key just did; else whose they are */
  for (int k = 0; k < TRACKS && !keys_msg[0]; k++) {
    draw_num_tag(k);
  }
  if (keys_msg[0]) { /* (the parts' colours stay) */
    rect(0, TITLE_Y, SCREEN_W, NUMS_Y - TITLE_Y, BLACK);
    text(3, TITLE_Y, keys_msg, COL_GO, FONT_SMALL);
    for (int k = 0; k < TRACKS; k++) {
      rect(k * 60 + 4, NUMS_Y - 2, 52, 2, CHCOL[k]);
    }
  }
}
static void draw_var(void) {
  rect(0, 22, SCREEN_W, SCREEN_H - 22, BLACK);
  for (int r = 0; r < VROWS; r++) {
    draw_var_row(r);
  }
  draw_xy();
  draw_snap6();
  keys_drawn = keys_sig();
  draw_title();
}
#define KB_TOP 37 /* KEYS: the parts' numbers */
#define KB_Y 88  /* the keyboard */
#define KB_B 160 /* where the black keys end */
static void draw_keyboard(void) {
  keys_drawn = keys_sig();
  rect(0, KB_Y, SCREEN_W, SCREEN_H - KB_Y, BLACK);
  for (int black = 0; black < 2; black++) {
    for (int k = 0, w = 0; k < KEY_COUNT; k++) {
      const keydo_t *K = &KEY_DO[k];
      int is = BLACKS[k % 12], x = w * 15, y1 = is ? KB_B : SCREEN_H - 1, n = 0, st = key_state(k);
      w += !is;
      if (is != black) {
        continue;
      }
      x = is ? x - 6 : x;
      uint16_t bg = st == KS_WAITS ? COL_GO : st == KS_ON ? key_col(k) : is ? RGB(24, 24, 28) : RGB(62, 64, 72);
      uint16_t fg = st >= KS_ON ? BLACK : st == KS_NONE ? RGB(110, 110, 120) : key_col(k);
      if (is) {
        rect(x - 1, KB_Y, 14, KB_B - KB_Y + 2, BLACK);
      }
      rect(x, KB_Y, is ? 12 : 14, y1 - KB_Y, bg);
      if (K->what == KD_VAR && K->n == 1) { /* the pause */
        rect(x + 2, y1 - 13, 3, 10, fg);
        rect(x + 7, y1 - 13, 3, 10, fg);
        continue;
      }
      while (K->name[n]) {
        n++;
      }
      for (int i = 0; i < n; i++) { /* its name, downwards */
        char c[2] = {K->name[i], 0};
        text(x + ((is ? 12 : 14) - text_width(c, FONT_SMALL)) / 2, y1 - 17 - (n - 1 - i) * 11, c, fg, FONT_SMALL);
      }
    }
  }
}
static void draw_level(int t) { /* KEYS: the row's number of part t, over its knob */
  int x = t * 60, n = var_get(&tps[t], &mkp[t], var_row), off = mutes >> t & 1;
  int a = var_row == R_PTRN ? part_level(t) : var_row == R_DENS ? n : var_row == R_TUPL ? (n & 31) * 127 / MK_LV : 64;
  int b = var_row == R_TRANS ? 64 + m_trans(n) * 63 / 24 : 0;
  char v[12];
  row_str(t, v);
  rect(x, KB_TOP, 60, 34, BLACK);
  ch_tag(x + 3, KB_TOP + 3, t, off ? DIM : CHCOL[t]);
  text_k(x + 57 - text_width(v, FONT_SMALL), KB_TOP - 5, v, off ? DIM : WHITE, 1, 2);
  if (var_row != R_ORDER) {
    int from = a < b ? a : b, to = a < b ? b : a;
    rect(x + 3, KB_TOP + 25, 54, 7, RGB(32, 32, 36));
    rect(x + 3 + from * 53 / 127, KB_TOP + 25, 1 + (to - from) * 53 / 127, 7, off ? RGB(76, 76, 80) : CHCOL[t]);
  }
}
static void draw_keys_line(void) {
  char s[32];
  row_title(s);
  if (var_row == R_PTRN) {
    cat(s, "  LEVEL");
  }
  rect(0, KB_TOP + 34, SCREEN_W, KB_Y - KB_TOP - 34, BLACK);
  centered(KB_TOP + 34, keys_msg[0] ? keys_msg : s, keys_msg[0] ? COL_GO : COL_ROW, FONT_SMALL);
}
static void draw_keys(void) {
  for (int t = 0; t < TRACKS; t++) {
    draw_level(t);
  }
  draw_keys_line();
  draw_keyboard();
}

/* ---- TEMPO RANGE: the range in 40..240, the tempo now, and at the last eight bars' beats */
static uint32_t range_drawn;
static uint32_t range_sig(void) { return tempo_now ^ tp_w << 16; }
static int range_y(int v, int lo, int hi) { return 173 - clamp(v - lo * 100, 0, (hi - lo) * 100) * 80 / ((hi - lo) * 100 + (hi == lo)); }
static void draw_range(void) {
  char s[12];
  int lo = range_lo(), hi = range_hi(), by = range_by(), sync = clk_sync(store.clk[2]);
  int now = tempo_now ? (int)tempo_now : seq_bpm(store.clk[0]) * 100;
  range_drawn = range_sig();
  mid_clear();
  if (sync != SY_INT) { /* the steps come from outside: no range */
    text(4, 38, SYNAME[sync], WHITE, FONT_BIG);
    text(236 - text_width("SYNC IN GLOBAL", FONT_SMALL), 46, "SYNC IN GLOBAL", DIM, FONT_SMALL);
  } else {
    format_int(s, (now * tempo_x + 50) / 100);
    text_k(3, 28, s, WHITE, 3, 3);
  }
  int on = sync == SY_INT && by;
  rect(4, 76, 232, 8, RGB(30, 30, 34));
  rect(4 + (lo - 40) * 231 / 200, 76, (hi - lo) * 231 / 200 + 1, 8, on ? RGB(66, 150, 78) : RGB(70, 70, 70));
  if (sync == SY_INT) {
    rect(3 + (now - 4000) * 231 / 20000, 73, 2, 14, WHITE);
  }
  for (int i = 0; i < 8; i++) { /* bars */
    line(1 + i * 34, 91, 1 + i * 34, 176, RGB(30, 30, 34));
  }
  if (on && tp_w) {
    uint32_t w = tp_w;
    int n = w < THIST - 4 ? (int)w : THIST - 4, px = 0, py = 0; /* (seven bars) */
    for (int i = 0; i <= n; i++) {
      int v = i < n ? tp_hist[(w - (uint32_t)(n - i)) % THIST] : now, x = 1 + i * 34 / 4 - (i == THIST - 4 ? 2 : 0), y = range_y(v, lo, hi);
      if (i) {
        line(px, py, x, y, COL_GO);
        line(px, py + 1, x, y + 1, COL_GO);
      }
      px = x, py = y;
    }
    rect(px - 2, py - 2, 5, 5, WHITE);
  }
}

/* ---- GLOBAL: the tempo that is heard */
static void draw_global(void) {
  char s[8] = "";
  uint16_t col = bpm_str(s);
  int w = text_width(s, FONT_SMALL) * 5, x = (SCREEN_W - w) / 2;
  mid_clear();
  text_k(x, 66, s, col, 5, 5);
  if (tempo_x > 1) {
    text_k(x + w + 8, 104, "x2", DIM, 2, 2);
  }
}

/* the middle of the screen: the matrix, the steps, or the scope */
static void draw_middle(void) {
  if (page == PG_MTX) {
    draw_matrix();
  } else if (page == PG_PAS) {
    draw_parts();
  } else if (page == PG_CYC) {
    draw_cyc();
  } else if (page == PG_MKV) {
    draw_mkv();
  } else if (page == PG_RANGE) {
    draw_range();
  } else if (page == PG_COND) {
    draw_cond();
  } else if (page == PG_MAP) {
    draw_map();
  } else if (page == PG_SNAP) {
    draw_snap();
  } else if (page == PG_PAT) {
    draw_pat();
  } else if (page == PG_TOOLS) {
    draw_tools();
  } else if (page == PG_VAR) {
    draw_var();
  } else if (page == PG_MOVE) {
    draw_moves();
  } else if (page == PG_KEYS) {
    draw_keys();
  } else if (page == PG_CLK) {
    draw_global();
  } else if (page == PG_LFO2 || page == PG_LFO) {
    draw_lfo();
  } else if (page == PG_ENV) {
    draw_env();
  } else {
    draw_scope();
  }
}

static void draw_all(void) {
  clear(BLACK);
  draw_header();
  if (save_dlg) {
    draw_save_dlg();
  } else if (warn_on) {
    draw_warn();
  } else if (toast_on) {
    draw_toast();
  } else {
    draw_middle();
  }
  if (save_dlg) {
    draw_save_dlg(); /* (its answers sit where the knobs are) */
  } else {
    for (int k = 0; k < 4; k++) {
      draw_knob(k);
    }
  }
}

/* ================================================================ the start screen
 * Black and white, like a film of the early thirties: a hard light falls on a wall, a long shadow walks into
 * it, and a hand writes N in chalk. Grain and a scratch run in the dark. About two and a half seconds; any key,
 * button or knob goes straight to HOME (and the key plays). */

#define SPL_BG RGB(6, 6, 6)
#define SPL_WALL RGB(178, 176, 166)
#define SPL_SHADE RGB(28, 28, 26)
#define SPL_END 2500u /* ms */
static uint8_t splash_on;
static uint32_t splash_t0;
static uint16_t splash_drawn; /* what is on the screen already: bits of the steps below */

static const char SPL_SMALL_CH[] = "oasintrume ";
static const char *const SPL_SMALL[11][7] = {
    {"0000", "0000", "0110", "1001", "1001", "1001", "0110"},           /* o */
    {"0000", "0000", "0110", "0001", "0111", "1001", "0111"},           /* a */
    {"0000", "0000", "0111", "1000", "0110", "0001", "1110"},           /* s */
    {"010", "000", "110", "010", "010", "010", "111"},                  /* i */
    {"0000", "0000", "1110", "1001", "1001", "1001", "1001"},           /* n */
    {"0100", "0100", "1110", "0100", "0100", "0100", "0011"},           /* t */
    {"0000", "0000", "1011", "1100", "1000", "1000", "1000"},           /* r */
    {"0000", "0000", "1001", "1001", "1001", "1001", "0111"},           /* u */
    {"00000", "00000", "11110", "10101", "10101", "10101", "10101"},    /* m */
    {"0000", "0000", "0110", "1001", "1111", "1000", "0111"},           /* e */
    {"0000", "0000", "0000", "0000", "0000", "0000", "0000"},           /* space */
};

static const char *const *spl_small(char ch) {
  int i = 0;
  while (SPL_SMALL_CH[i] && SPL_SMALL_CH[i] != ch) {
    i++;
  }
  return SPL_SMALL[SPL_SMALL_CH[i] ? i : 10];
}

static int spl_glyph_w(const char *const *g) {
  int w = 0;
  while (g[0][w]) {
    w++;
  }
  return w;
}

static void spl_letter(const char *const *g, int x, int y, int k, uint16_t color) {
  int w = spl_glyph_w(g);
  for (int r = 0; r < 7; r++) {
    for (int q = 0; q < w; q++) {
      if (g[r][q] == '1') {
        rect(x + q * k, y + r * k, k, k, color);
      }
    }
  }
}

/* a silent film's title card along the bottom: a double white frame with corner dots, the line inside */
static void spl_card(void) {
  const uint16_t W = RGB(214, 212, 202), D = RGB(120, 118, 110);
  rect(20, 211, 200, 28, SPL_BG);
  frame(22, 212, 196, 26, W);
  frame(25, 215, 190, 20, D);
  for (int c = 0; c < 4; c++) { /* the corners' ornaments */
    int x = c & 1 ? 214 : 22, y = c & 2 ? 234 : 212;
    rect(x, y, 4, 4, W);
  }
  rect(60, 216, 6, 1, D), rect(174, 216, 6, 1, D); /* small rules either side, as cards have */
  const char *s = "oasi instruments";
  int cols = -1;
  for (const char *p = s; *p; p++) {
    cols += spl_glyph_w(spl_small(*p)) + 1;
  }
  int x = 120 - cols, y = 218; /* 2 pixels a dot */
  for (const char *p = s; *p; p++) {
    const char *const *g = spl_small(*p);
    spl_letter(g, x, y, 2, W);
    x += (spl_glyph_w(g) + 1) * 2;
  }
}

/* a filled triangle, kept on the screen */
static void spl_tri(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t c) {
  int t;
#define SPL_SWAP(a, b) (t = a, a = b, b = t)
  if (y1 < y0) {
    SPL_SWAP(x0, x1), SPL_SWAP(y0, y1);
  }
  if (y2 < y0) {
    SPL_SWAP(x0, x2), SPL_SWAP(y0, y2);
  }
  if (y2 < y1) {
    SPL_SWAP(x1, x2), SPL_SWAP(y1, y2);
  }
#undef SPL_SWAP
  if (y2 == y0) {
    return;
  }
  for (int y = y0 < 0 ? 0 : y0; y <= y2 && y < SCREEN_H; y++) {
    int xa = x0 + (x2 - x0) * (y - y0) / (y2 - y0), xb;
    if (y < y1) {
      xb = x0 + (x1 - x0) * (y - y0) / (y1 - y0 ? y1 - y0 : 1);
    } else {
      xb = x1 + (x2 - x1) * (y - y1) / (y2 - y1 ? y2 - y1 : 1);
    }
    if (xa > xb) {
      t = xa, xa = xb, xb = t;
    }
    xa = xa < 0 ? 0 : xa, xb = xb >= SCREEN_W ? SCREEN_W - 1 : xb;
    if (xb >= xa) {
      rect(xa, y, xb - xa + 1, 1, c);
    }
  }
}

static void spl_quad(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy, uint16_t c) {
  spl_tri(ax, ay, bx, by, cx, cy, c);
  spl_tri(ax, ay, cx, cy, dx, dy, c);
}

/* the wall where the light falls: a slanted patch, harder at its edge; its shadow line across the bottom */
static void spl_wall(void) {
  spl_quad(52, 14, 232, 4, 238, 204, 18, 208, RGB(104, 102, 96)); /* the light falls off to the edges */
  spl_quad(56, 18, 228, 8, 226, 196, 26, 200, RGB(140, 138, 130));
  spl_quad(62, 22, 220, 12, 212, 188, 36, 192, SPL_WALL);
  spl_quad(70, 26, 196, 18, 182, 140, 50, 156, RGB(196, 194, 184)); /* where the lamp aims */
  spl_quad(52, 14, 232, 4, 232, 9, 54, 19, RGB(222, 220, 210)); /* the lamp's hot edge */
  spl_quad(18, 196, 238, 192, 238, 204, 18, 208, RGB(132, 130, 122)); /* the floor's edge */
}

/* a man's long shadow on the wall, hat and coat, leaning, its feet at x, lifted by dy; stride 1: its legs
 * apart; arm 1: raised to the wall (writing). It covers what is behind it */
static void spl_figure(int x, int dy, int stride, int arm, uint16_t c) {
  int y = -dy;
  spl_quad(x - 20, 202, x + 22, 202, x + 2, 96 + y, x - 34, 96 + y, c); /* the coat */
  if (stride && c != SPL_BG) {                                          /* between the legs, the wall */
    spl_tri(x - 6, 203, x + 8, 203, x + 1, 168, SPL_WALL);
  }
  spl_quad(x - 34, 96 + y, x + 2, 96 + y, x - 4, 88 + y, x - 30, 88 + y, c); /* the shoulders */
  spl_quad(x - 26, 88 + y, x - 10, 88 + y, x - 12, 72 + y, x - 26, 72 + y, c); /* the head */
  spl_quad(x - 40, 74 + y, x + 2, 72 + y, x + 2, 77 + y, x - 40, 78 + y, c);   /* the brim */
  spl_quad(x - 30, 72 + y, x - 8, 72 + y, x - 12, 50 + y, x - 29, 52 + y, c);  /* the crown */
  if (arm) { /* reaching up and out toward the wall */
    spl_quad(x - 36, 104 + y, x - 24, 92 + y, x - 50, 80 + y, x - 56, 88 + y, c);
    spl_quad(x - 56, 88 + y, x - 50, 80 + y, x - 60, 76 + y, x - 64, 82 + y, c); /* the hand */
  } else {
    spl_quad(x - 34, 100 + y, x - 26, 100 + y, x - 44, 150 + y, x - 50, 146 + y, c);
  }
}

/* the chalk: N in three strokes, each overshooting its corner, wobbling, pressed hardest where it starts;
 * each point a scatter of rough dots, the same every time it is drawn */
static const int16_t SPL_N[3][4] = {{68, 174, 73, 56}, {66, 58, 144, 172}, {137, 176, 143, 50}};

static uint32_t spl_hash(uint32_t v) {
  v ^= v >> 16, v *= 0x7FEB352Du, v ^= v >> 15, v *= 0x846CA68Bu, v ^= v >> 16;
  return v;
}

static int spl_wob(int seg, int q) { /* a slow wobble across the stroke, -3..3 */
  int a = q / 8, f = q % 8;
  int w0 = (int)(spl_hash((uint32_t)(seg * 64 + a) + 3u) % 7u) - 3;
  int w1 = (int)(spl_hash((uint32_t)(seg * 64 + a + 1) + 3u) % 7u) - 3;
  return w0 + (w1 - w0) * f / 8;
}

static void spl_chalk(int from, int to) { /* points from..to of 3 x 48 */
  for (int n = from; n < to && n < 144; n++) {
    int seg = n / 48, q = n % 48;
    const int16_t *S = SPL_N[seg];
    int w = spl_wob(seg, q);
    int ddx = S[2] - S[0], ddy = S[3] - S[1]; /* the wobble goes across: x for the uprights, both for the diagonal */
    int x = S[0] + ddx * q / 47 + (ddy ? w : 0), y = S[1] + ddy * q / 47 + (seg == 1 ? -w : 0);
    int dots = q < 6 ? 14 : q > 42 ? 6 : 10, r = q < 6 ? 6 : 5; /* pressed at the start, lifting at the end */
    for (int d = 0; d < dots; d++) {
      uint32_t h = spl_hash((uint32_t)(n * 16 + d) + 7u);
      int dx = (int)(h % (uint32_t)(2 * r + 1)) - r, dy = (int)(h >> 8 & 7u) - 3;
      int g = 205 + (int)(h >> 16 & 47u);
      if ((h >> 24 & 7u) > 1) { /* chalk skips on the plaster */
        rect(x + dx, y + dy, (h >> 27 & 1u) ? 3 : 2, 2, RGB(g, g, g - 10));
      }
    }
    if (q % 9 == 4) { /* dust falling under the stroke */
      uint32_t h = spl_hash((uint32_t)n + 999u);
      rect(x + (int)(h % 7u) - 3, y + 6 + (int)((h >> 8) % 6u), 1, 1, RGB(200, 198, 188));
    }
  }
}

/* grain in the dark: specks that come and go, and a scratch down the left */
static void spl_grain(uint32_t t) {
  static int16_t gx[12], gy[12];
  static int16_t sx = -1;
  uint32_t f = t / 40;
  for (int i = 0; i < 12; i++) {
    if (gx[i] || gy[i]) {
      rect(gx[i], gy[i], 2, 2, SPL_BG);
    }
    uint32_t h = spl_hash(f * 31u + (uint32_t)i);
    if (h & 1u) { /* in the bottom strip, or left of the wall */
      gx[i] = (int16_t)(h >> 4 & 255u) % 236, gy[i] = (int16_t)(209 + (h >> 12 & 1u)); /* above the card */
    } else {
      gy[i] = (int16_t)(h >> 4 & 255u) % 190 + 12, gx[i] = (int16_t)((h >> 12 & 7u) + 2);
    }
    rect(gx[i], gy[i], 2, 2, (h >> 20 & 1u) ? RGB(90, 90, 86) : RGB(160, 158, 150));
  }
  if (sx >= 0) {
    rect(sx, 0, 1, 210, SPL_BG);
  }
  sx = (int16_t)(4 + (spl_hash(f / 3u + 99u) % 9u));
  rect(sx, 0, 1, 210, RGB(70, 70, 66));
}

/* the steps, by time (ms): dark 0..250, the light 250, the shadow walks in 300..1000 (slowing to a stop),
 * its arm up 1000, the chalk 1050..1850, the title card 1900 */
static void splash_frame(void) {
  uint32_t t = millis() - splash_t0;
  static int16_t fig = -1, fdy, fst, farm;
  static uint8_t chalk;
  if (!(splash_drawn & 1)) {
    clear(SPL_BG);
    splash_drawn |= 1;
  }
  if (t >= 250 && !(splash_drawn & 2)) {
    spl_wall();
    splash_drawn |= 2;
  }
  if (t >= 300) {
    int u = t >= 1000 ? 700 : (int)(t - 300), x = 196 + 94 * (700 - u) * (700 - u) / 490000; /* easing to a stop */
    int walking = t < 1000, step = (int)(t / 130);
    int dy = walking && (step & 1) ? 2 : 0, st = walking && (step & 1), arm = t >= 1000;
    if (x != fig || dy != fdy || st != fst || arm != farm) {
      if (fig >= 0) {
        spl_figure(fig, fdy, 0, farm, SPL_BG); /* gone from where it was: the wall again over it */
        spl_wall();
        spl_chalk(0, chalk);
      }
      spl_figure(x, dy, st, arm, SPL_SHADE);
      fig = (int16_t)x, fdy = (int16_t)dy, fst = (int16_t)st, farm = (int16_t)arm;
    }
  }
  if (t >= 1050) {
    int n = t >= 1850 ? 144 : (int)(t - 1050) * 144 / 800;
    if (n > chalk) {
      spl_chalk(chalk, n);
      chalk = (uint8_t)n;
    }
  }
  if (t >= 1900 && !(splash_drawn & 4)) {
    splash_drawn |= 4;
    spl_card();
  }
  spl_grain(t);
}

/* anything touched: the start screen is over */
static int splash_touched(void) {
  if (buttons()) {
    return 1;
  }
  for (int k = 0; k < KEY_COUNT; k++) {
    if (key_held(k)) {
      return 1;
    }
  }
  for (int e = 0; e < ENC_COUNT; e++) {
    if (encoder(e)) {
      return 1;
    }
  }
  return 0;
}

/* ================================================================ setup / loop */

/* A wide knob: one a detent when turned slowly, up to `most` a detent when turned fast; back to one as it turns round,
 * so that the way back to a value passed is a fine one */
static int accel(int e, int32_t detents, int most) {
  static uint32_t last[ENC_COUNT];
  static int8_t way[ENC_COUNT];
  uint32_t now = millis();
  int n = detents < 0 ? -detents : detents, w = detents < 0 ? -1 : 1;
  if (!detents) {
    return 0;
  }
  uint32_t dt = (now - last[e]) / (uint32_t)n; /* (several in one pass: the time of each) */
  int by = w != way[e] ? 1 : dt < 35 ? 8 : dt < 90 ? 4 : dt < 220 ? 2 : 1;
  last[e] = now, way[e] = (int8_t)w;
  return detents * (by < most ? by : most);
}

/* a knob of 0..127 that picks one of a few (v * n >> 7): how many; 0 for an amount */
static int choices(int pg, int k) {
  switch (pg) {
    case PG_MAIN: return k == 0 && is_chip(patch.engine) ? C_COUNT : k == 1 && patch.engine == E_FM ? RATIO_N : 0;
    case PG_LFO: return k == 2 ? 4 : 0;                              /* TARGET */
    case PG_LFO2: return k == 0 ? L_COUNT : k == 1 ? 2 : 0;          /* SHAPE KEYSYNC */
    case PG_GLO: return k == 0 ? 4 : 0;                              /* INVERT */
    case PG_CLK: return k == 1 ? SY_COUNT : 0;                    /* SYNC */
    case PG_PAS: return k == 0 ? O_COUNT : k == 3 ? RATES : 0;       /* ORDER TIME */
    default: return 0;
  }
}
static int knob_turn(int pg, int k, int v, int32_t det, int shift) { /* the value v of a page's knob k, det detents on */
  int n = choices(pg, k);
  if (!det) {
    return v;
  }
  if (n) { /* the next one a detent, in the middle of its share */
    int ord = pg == PG_PAS && k == 0, was = ord ? m_order(v) : v * n >> 7, c = clamp(was + det, 0, n - 1);
    if (ord) {
      return c == was ? v : ord_val(c);
    }
    return c == was ? v : (2 * c + 1) * 64 / n;
  }
  if (pg == PG_CLK && k == 0) { /* TEMPO: a BPM each */
    return bpm_val(clamp(seq_bpm(v) + (shift ? det : accel(ENC_KNOB1 + k, det, 8)), 40, 240));
  }
  if (pg == PG_PAS && k == 2) { /* TRANS: a semitone each, from -24 to +24 and no further */
    return clamp(m_trans(v) + (shift ? det : accel(ENC_KNOB1 + k, det, 2)), -24, 24) + 64;
  }
  return clamp(v + (shift ? det : accel(ENC_KNOB1 + k, det, 8)), 0, 127); /* SHIFT: fine, one a detent */
}

/* SELECT to or from DRUMS: the knobs mean other things there, so each side finds its own settings again */
static patch_t alt[TRACKS];
static uint8_t alt_ok; /* bit t: alt[t] is there */
static void set_engine(int e) {
  int kit = e == E_DRUM;
  if (kit != (patch.engine == E_DRUM)) {
    patch_t was = patch;
    if (alt_ok >> cur_trk & 1) {
      patch = alt[cur_trk];
    } else if (kit) {
      patch = DRUM_INIT;
    } else { /* a part that began as drums: the factory sound with that engine */
      patch = FACTORY[e == E_CHIP ? E_CHIPARP : e];
      patch.chord = 0;
    }
    alt[cur_trk] = was;
    alt_ok = (uint8_t)(alt_ok | 1u << cur_trk);
  }
  patch.engine = (uint8_t)e;
}

#define X2_ON 0x82
static void extra_first(int i) { /* what is new in CYC6, as a memory begins: nothing goes by itself */
  store.mem_auto[i][0] = 32, store.mem_auto[i][1] = 32 >> 2 | 2 << 4; /* RANGE 32 32, 1BAR, off */
  for (int s = 0; s <= SHOWS; s++) {
    store.mem_show[i][s] = (uint8_t)(s < 4 ? (s + 1) | 3 << 5 : 0); /* (for a N before 0.27) */
  }
  store.mem_show[i][SHOWS] = 1;
  store.mem_shuf[i][0] = (uint8_t)(i * 37 + 11), store.mem_shuf[i][1] = 0;
  for (int t = 0; t < TRACKS; t++) {
    store.mem_swph[i][t][0] = store.mem_swph[i][t][1] = 0;
  }
  store.mem_rng[i][0] = store.mem_rng[i][1] = store.mem_rng[i][2] = store.mem_ctr[i][0] = store.mem_ctr[i][1] = 0;
}
static void box_fit(void) { /* the box stays on the field */
  for (int a = 0; a < 2; a++) {
    auto_c[a] = (uint8_t)clamp(auto_c[a], 1 + auto_r[a], 127 - auto_r[a]);
  }
}
static void extra_load(int i) {
  const uint8_t *a = store.mem_auto[i];
  int v = a[0] | a[1] << 8;
  auto_r[0] = v & 63, auto_r[1] = v >> 6 & 63, auto_every = (uint8_t)((v >> 12 & 7) % AEVERYS), auto_on = v >> 15 & 1;
  auto_w = 0;
  int go = store.mem_swph[i][1][1], last = store.mem_swph[i][2][1];
  sa_way = go >> 7 ? go & 3 : SA_SEQ, sa_every = go >> 7 && (go >> 2 & 31) < EVERYS ? (uint8_t)(go >> 2 & 31) : 0;
  sa_last = last >> 7 ? (uint8_t)clamp((last & 127) + 1, 2, SNAPS) : SA_LAST;
  sa_pause = 0, sa_first = 1, sa_bars = sa_part = 0, sa_dir = 1;
  shuf_seed = (uint16_t)(store.mem_shuf[i][0] | store.mem_shuf[i][1] << 8);
  int most = 0;
  for (int t = 0; t < TRACKS; t++) { /* (they may differ in one from before N 0.11: the most of them) */
    most = store.mem_swph[i][t][0] > most ? store.mem_swph[i][t][0] : most;
  }
  swing = (uint8_t)clamp(most, 0, SWING_MAX);
  tempo_x = store.mem_swph[i][0][1] == X2_ON ? 2 : 1;
  auto_c[0] = (store.mem_ctr[i][0] ^ 64) & 127, auto_c[1] = (store.mem_ctr[i][1] ^ 64) & 127;
  box_fit();
  for (int b = 0; b < 3; b++) {
    rng[b] = store.mem_rng[i][b];
  }
  tp_new = 1;
  if (!range_by() && clk_sync(store.clk[2]) != SY_EXT) { /* (the one before may have moved it) */
    clock_tempo((uint32_t)seq_bpm(store.clk[0]) * 100u);
  }
}
static void extra_save(int i) {
  int v = auto_r[0] | auto_r[1] << 6 | auto_every << 12 | auto_on << 15;
  store.mem_auto[i][0] = (uint8_t)v, store.mem_auto[i][1] = (uint8_t)(v >> 8);
  store.mem_shuf[i][0] = (uint8_t)shuf_seed, store.mem_shuf[i][1] = (uint8_t)(shuf_seed >> 8);
  for (int t = 0; t < TRACKS; t++) {
    store.mem_swph[i][t][0] = swing, store.mem_swph[i][t][1] = 0;
  }
  store.mem_swph[i][0][1] = tempo_x > 1 ? X2_ON : 0;
  if (sa_way || sa_every) {
    store.mem_swph[i][1][1] = (uint8_t)(128 | sa_way | sa_every << 2);
  }
  if (sa_last != SA_LAST) {
    store.mem_swph[i][2][1] = (uint8_t)(128 | (sa_last - 1));
  }
  store.mem_ctr[i][0] = auto_c[0] ^ 64, store.mem_ctr[i][1] = auto_c[1] ^ 64;
  for (int b = 0; b < 3; b++) {
    store.mem_rng[i][b] = rng[b];
  }
}
static void kept_none(void);
/* Up to N 0.18 OCT moved the pattern. A memory with it moved: its notes, in all six groups, go where they sounded, and it is 0; its snapshots keep
 * what theirs is from that. Saved so, there is nothing more to move; not saved, the store is as it was. Past the ends of MIDI's notes: the last one,
 * as it sounded */
static void oct_in(void) {
  for (int t = 0; t < TRACKS; t++) {
    int was = tps[t].oct, kit = tp[t].engine == E_DRUM; /* (the drums never heard it) */
    key_oct[t] = 0;
    if (was == 4) {
      continue;
    }
    for (int c = 0; c < VCELLS * PSTEPS * 4 && !kit; c++) {
      uint8_t *n = &grp[c / (PSTEPS * 4)][t].note[c / 4 % PSTEPS][c % 4];
      *n = (uint8_t)(*n ? clamp(*n + (was - 4) * 12, 1, 127) : 0);
    }
    for (int i = 0; i < SNAPS; i++) {
      uint8_t *v = &snaps[i].v[t][4];
      *v = (uint8_t)((*v & 0xF8) | (kit ? 4 : clamp((*v & 7) - was + 4, 0, 7)));
    }
    tps[t].oct = 4;
  }
}
static void load_slot(void) {
  alt_ok = 0, pat_ch = 255, tool_for = 255;
  undo.ok = undo_req = 0;
  kept_none();
  for (int r = 0; r < VROWS; r++) {
    v_ask[r] = 0;
  }
  for (int t = 0; t < TRACKS; t++) {
    pas_t *S = &tps[t];
    key_tr[t] = 0;
    tp[t] = store.mem_patch[store.slot & 7][t];
    pas_unpack(S, &store.mem_pas[store.slot & 7][t]);
    tone_bits(store.slot & 7, t, S, 0);
    mkp[t] = mk_unpack(&S->oct, S->clen);
    S->oct &= 7;
    tp[t].engine %= E_COUNT;
    tp[t].chord %= CHORD_COUNT;
    for (int c = 0; c < 3; c++) {
      S->clen[c] = (uint8_t)clamp(S->clen[c] & 31, 1, CYCN);
    }
    for (int k = 0; k < 4; k++) {
      S->k[k] &= 127;
    }
    S->rate &= 127;
  }
  snap_req = 0, snap_cur = 0; /* its conducting and its snapshots */
  cond = store.mem_cond[store.slot & 7];
  for (int t = 0; t < TRACKS; t++) {
    for (int v = 0; v < V_COUNT; v++) {
      for (int a = 0; a < 2; a++) {
        cond.a[t][v][a] = (uint8_t)clamp(cond.a[t][v][a], 1, 127);
      }
    }
    condm[t][0] = (uint8_t)clamp(store.mem_condm[store.slot & 7][t][0], 1, 127);
    condm[t][1] = (uint8_t)clamp(store.mem_condm[store.slot & 7][t][1], 1, 127);
  }
  cond_x = store.mem_xy[store.slot & 7][0] & 127, cond_y = store.mem_xy[store.slot & 7][1] & 127;
  for (int i = 0; i < SNAPS; i++) {
    snaps[i] = store.mem_snap[store.slot & 7][i];
    snaps[i].y &= 127;
    for (int t = 0; t < TRACKS; t++) {
      uint8_t *v = snaps[i].v[t];
      v[1] &= 127, v[2] &= 127, v[3] &= 127; /* (bit 7 of the first: snap_cell()) */
      for (int c = 5; c < 8; c++) {
        v[c] = (uint8_t)((v[c] & 0xE0) | clamp(v[c] & 31, 1, CYCN));
      }
    }
  }
  tone_map(store.slot & 7, 0);
  patch.engine %= E_COUNT;
  patch.chord %= CHORD_COUNT;
  var_bits(store.slot & 7, &var, 0);
  chance_bits(store.slot & 7, &var, 0);
  pats_unpack(store.slot & 7, grp);
  oct_in();
  pt_on = (uint8_t)(var.ptrn - 1), rec_cell = pt_on, pat_edit = 0;
  var_none();
  extra_load(store.slot & 7);
  modified = 0;
}

static int add_a = -1, add_b = -1; /* (-1: the panel asks for the cycles again) */
static void update_add(void) { /* the additive cycles follow their knobs (and the LFO, and the matrix) */
  static int ta[TRACKS] = {-1, -1, -1, -1}, tb[TRACKS] = {-1, -1, -1, -1};
  if (add_a < 0) {
    for (int t = 0; t < TRACKS; t++) {
      ta[t] = -1;
    }
    add_a = 0;
  }
  for (int t = 0; t < TRACKS; t++) {
    int a = eff_ta[t], b = eff_tb[t]; /* audio() works them out every block */
    if (tp[t].engine != E_ADD || (a == ta[t] && b == tb[t])) {
      continue;
    }
    int back = !add_front[t];
    gen_add(ADDT[t][back], a, b);
    add_front[t] = (uint8_t)back;
    ta[t] = a, tb[t] = b;
  }
  (void)add_b;
}

/* the clock: its own tempo (INT) or the one coming in over MIDI (EXT); with NOTE, MIDI notes are the steps */
static void clock_setup(void) {
  if (clk_sync(store.clk[2]) == SY_EXT) {
    clock_follow(MIDI_ANY);
  } else {
    clock_follow(0);
    if (!range_by()) { /* (else audio()'s: tempo_run()) */
      clock_tempo((uint32_t)seq_bpm(store.clk[0]) * 100u);
    }
  }
}

/* a store from N 0.1 or 0.2: a memory still as its factory was becomes this one's. An edited one stays as it is */
static int same(const void *a, const void *b, uint32_t n) {
  const uint8_t *x = a, *y = b;
  while (n && *x == *y) {
    x++, y++, n--;
  }
  return !n;
}
static pas_t tmp_pas[TRACKS]; /* setup()'s */
static pat_t tmp_grp[VCELLS][TRACKS]; /* the same: only group a is ever filled */
static void var_first(int i, int keep) { /* memory i's VAR, from its parts; keep: but CYC4's rows as they are */
  static var_t V;
  mk_t K[TRACKS];
  for (int t = 0; t < TRACKS; t++) {
    pas_unpack(&tmp_pas[t], &store.mem_pas[i][t]);
    K[t] = mk_unpack(&tmp_pas[t].oct, tmp_pas[t].clen);
    for (int k = 0; k < 4; k++) {
      tmp_pas[t].k[k] &= 127;
    }
  }
  var_make(&V, store.mem_patch[i], tmp_pas, K);
  if (keep) {
    var_bits4(i, &V, 0);
  }
  for (int c = 1; c < VCELLS; c++) { /* PTRN's cells: where a part has a pattern */
    for (int t = 0; t < TRACKS; t++) {
      V.there[R_PTRN] |= (uint8_t)((store.mem_len[i][c][t] != 0) << c);
    }
  }
  var_bits(i, &V, 1);
}
static void demo_var(int i, var_t *V) { /* DEMOS' memory 1: the rows go by themselves, round in 48, 12, 16 and 24 bars */
  if (!demo_was()) {
    const song_t *W = &SONG(i);
    for (int c = 0; c < VCELLS; c++) {
      for (int t = 0; t < TRACKS; t++) {
        for (int r = R_DENS; r <= R_TUPL; r++) {
          V->cell[r][c][t] = W->cell[r][c][t];
        }
      }
    }
    for (int m = 0; m < W->moves; m++) {
      const uint8_t *M = W->move[m];
      V->every[M[0]] = M[1], V->way[M[0]] = M[2], V->rlen[M[0]] = M[3];
      for (int j = 0; j < M[3]; j++) {
        V->route[M[0]][j] = M[4 + j];
      }
    }
    return;
  }
  static const struct {
    uint8_t r, every, way, n, c[4];
  } M[] = {{R_PTRN, 4, W_SEQ, 0, {0}}, {R_DENS, 3, W_ROUTE, 3, {0, 1, 5}}, {R_TRANS, 3, W_ROUTE, 4, {0, 2, 4, 3}}, {R_ORDER, 4, W_ROUTE, 3, {0, 3, 2}}};
  for (int m = 0; m < 4 && !i && demo_old == 1; m++) {
    int r = M[m].r;
    V->every[r] = M[m].every, V->way[r] = M[m].way, V->rlen[r] = M[m].n;
    for (int j = 0; j < M[m].n; j++) {
      V->route[r][j] = M[m].c[j];
    }
  }
}
static void demo_extra(int i) { /* DEMOS' memory 1: X-Y wanders: RANGE 24 24, 1BAR, on. This N's SONGS: as each says */
  if (!demo_was() && SONG(i).x2) {
    store.mem_swph[i][0][1] = X2_ON;
  }
  if (!demo_old) {
    const song_t *W = &SONG(i);
    int v = W->au[0] | W->au[1] << 6 | W->au[2] << 12 | W->au[3] << 15;
    store.mem_auto[i][0] = (uint8_t)v, store.mem_auto[i][1] = (uint8_t)(v >> 8);
    store.mem_ctr[i][0] = (uint8_t)((64 + W->ctr[0]) ^ 64), store.mem_ctr[i][1] = (uint8_t)((64 + W->ctr[1]) ^ 64);
    store.mem_rng[i][0] = W->rng[0] ^ 10, store.mem_rng[i][1] = W->rng[1] ^ 10, store.mem_rng[i][2] = (uint8_t)(W->rng[2] | (W->rng[3] ^ 2) << 4);
  }
  if (!i && demo_old == 1) {
    store.mem_auto[i][0] = (uint8_t)(24 | 24 << 6), store.mem_auto[i][1] = 24 >> 2 | 2 << 4 | 1 << 7;
  }
}
static uint8_t demo_plain; /* 1: the factory's memories as in 0.8, group a alone */
static void factory_memory(int i) {
  mk_t K[TRACKS];
  for (int t = 0; t < TRACKS; t++) {
    factory_track(i, t, &store.mem_patch[i][t], &tmp_pas[t], &tmp_grp[0][t]);
    K[t] = factory_mk(i, t);
  }
  factory_play(tmp_pas, K, &store.mem_cond[i], store.mem_condm[i], store.mem_snap[i]);
  song_play(i, tmp_pas, K, &store.mem_cond[i], store.mem_condm[i], store.mem_snap[i]);
  for (int t = 0; t < TRACKS; t++) {
    mk_pack(&tmp_pas[t].oct, tmp_pas[t].clen, &K[t]);
    pas_pack(&store.mem_pas[i][t], &tmp_pas[t]);
  }
  store.mem_xy[i][0] = store.mem_xy[i][1] = 64;
  if (!demo_plain) {
    demo_groups_in(i, tmp_grp);
  }
  pats_pack(i, tmp_grp);
  for (int c = TRACKS; c < VCELLS * TRACKS; c++) { /* (empty again for the next) */
    tmp_grp[c / TRACKS][c % TRACKS].len = 0;
  }
  var_first(i, 0);
  extra_first(i);
  if (!demo_plain) {
    static var_t V;
    var_bits(i, &V, 0);
    demo_var(i, &V);
    var_bits(i, &V, 1);
    demo_extra(i);
  }
}
/* the store of N 0.3 (or up to mem_condm 0.1's, 0.2's) is in store_u: CYC4's, in its place. Every byte moves down, or
 * stays, so from the first to the last */
static void convert3(void) {
  static pas4_t M;
  static pas_t P;
  uint8_t *d = (uint8_t *)store.mem_pas;
  for (int i = 0; i < 8 * TRACKS; i++) {
    const pas3_t *O = &store_u.s3.mem_pas[0][0] + i;
    for (int s = 0; s < PSTEPS; s++) {
      for (int j = 0; j < 4; j++) {
        M.note[s][j] = O->note[s][j];
      }
    }
    M.len = O->len, P.oct = O->oct, P.rate = O->rate;
    for (int k = 0; k < 4; k++) {
      P.k[k] = O->k[k];
    }
    for (int c = 0; c < 3; c++) {
      P.clen[c] = O->clen[c];
      for (int s = 0; s < CYCN; s++) {
        P.cyc[c][s] = O->cyc[c][s] % 5;
      }
    }
    pas_pack(&M.m, &P);
    for (uint32_t j = 0; j < sizeof M; j++) {
      *d++ = ((const uint8_t *)&M)[j];
    }
  }
  d = store.clk;
  const uint8_t *s = store_u.s3.rest;
  for (uint32_t j = 0; j < sizeof store_u.s3.rest + sizeof store_u.s3.mem_condm; j++) {
    d[j] = s[j];
  }
}
/* CYC4's: its patterns are group a, the numbers and the notes where the two were together. Then var_first() */
static void convert4(void) {
  static POOL pas4_t M[8][TRACKS];
  const uint8_t *s = (const uint8_t *)store.mem_pas;
  for (uint32_t j = 0; j < sizeof M; j++) {
    ((uint8_t *)M)[j] = s[j];
  }
  for (int i = 0; i < 8; i++) {
    for (int t = 0; t < TRACKS; t++) {
      pat_t *P = &tmp_grp[0][t];
      store.mem_pas[i][t] = M[i][t].m;
      for (int n = 0; n < PSTEPS; n++) {
        for (int j = 0; j < 4; j++) {
          P->note[n][j] = M[i][t].note[n][j] & 127;
        }
      }
      P->len = M[i][t].len > PSTEPS ? 0 : M[i][t].len;
    }
    pats_pack(i, tmp_grp);
  }
}
static void migrate(void) {
  static patch_t P[TRACKS];
  pas_t *S = tmp_pas;
  static pasm_t M[TRACKS];
  static pat_t G[TRACKS];
  static cond_t C;
  static snap_t N[SNAPS];
  uint8_t CM[TRACKS][2];
  mk_t K[TRACKS];
  demo_old = 2;
  for (int i = 0; i < 8; i++) {
    int plain = 0;
    for (int t = 0; t < TRACKS; t++) {
      store.mem_condm[i][t][0] = store.mem_condm[i][t][1] = 64;
    }
    for (int old = 1; old <= 2 && !plain; old++) {
      factory_old = (uint8_t)old;
      for (int t = 0; t < TRACKS; t++) {
        factory_track(i, t, &P[t], &S[t], &G[t]);
        K[t] = factory_mk(i, t);
      }
      factory_play(S, K, &C, CM, N);
      for (int t = 0; t < TRACKS; t++) {
        pas_pack(&M[t], &S[t]);
      }
      pats_unpack(i, tmp_grp);
      plain = same(P, store.mem_patch[i], sizeof P) && same(G, tmp_grp[0], sizeof G) && same(M, store.mem_pas[i], sizeof M) && same(&C, &store.mem_cond[i], sizeof C) &&
              same(N, store.mem_snap[i], sizeof N) && store.mem_xy[i][0] == 64 && store.mem_xy[i][1] == 64;
    }
    factory_old = 0;
    if (plain) { /* (0.8's: store_new6() makes it this N's) */
      factory_memory(i);
    }
  }
  demo_old = 0;
  for (int k = 0; k < 4; k++) {
    store.range[k] = 0;
  }
}

/* a store from before CYC6: its new part as it begins, ORDER's 127 not SHUF; and a memory nobody has touched becomes this
 * one's (a is the same: b..f are new). One that was changed stays as it is */
static POOL struct store_s W;
static void store_new6(void) {
  static const struct {
    uint16_t at, n;
  } F[] = {{OFF(struct store_s, mem_patch), sizeof store.mem_patch[0]}, {OFF(struct store_s, mem_pas), sizeof store.mem_pas[0]},
           {OFF(struct store_s, mem_note), sizeof store.mem_note[0]},   {OFF(struct store_s, mem_cond), sizeof store.mem_cond[0]},
           {OFF(struct store_s, mem_xy), sizeof store.mem_xy[0]},       {OFF(struct store_s, mem_snap), sizeof store.mem_snap[0]},
           {OFF(struct store_s, mem_condm), sizeof store.mem_condm[0]}, {OFF(struct store_s, mem_var), sizeof store.mem_var[0]},
           {OFF(struct store_s, mem_len), sizeof store.mem_len[0]},     {OFF(struct store_s, mem_var2), sizeof store.mem_var2[0]}};
  for (int i = 0; i < 8; i++) {
    for (int t = 0; t < TRACKS; t++) {
      uint8_t *k = &store.mem_pas[i][t].k[0];
      *k = (*k & 127) == 127 ? *k & 0xFE : *k;
      for (int s = 0; s < SNAPS; s++) {
        k = &store.mem_snap[i][s].v[t][0];
        *k = (*k & 127) == 127 ? *k & 0xFE : *k;
      }
    }
    extra_first(i);
    var_bits(i, &var, 0); /* (without VEL, as the factory's it is held against) */
    var_bits(i, &var, 1);
  }
  W = store;
  demo_plain = 1;
  for (int i = 0; i < 8; i++) {
    int plain = 1;
    demo_old = 2;
    factory_memory(i);
    demo_old = 0;
    for (int f = 0; f < (int)(sizeof F / sizeof F[0]); f++) {
      plain = plain && same((uint8_t *)&store + F[f].at + i * F[f].n, (uint8_t *)&W + F[f].at + i * F[f].n, F[f].n);
    }
    if (plain) {
      demo_plain = 0;
      factory_memory(i);
      demo_plain = 1;
      continue;
    }
    for (int f = 0; f < (int)(sizeof F / sizeof F[0]); f++) {
      for (int b = 0; b < F[f].n; b++) {
        ((uint8_t *)&store)[F[f].at + i * F[f].n + b] = ((uint8_t *)&W)[F[f].at + i * F[f].n + b];
      }
    }
  }
  demo_plain = 0;
  for (int k = 0; k < 4; k++) {
    store.range[k] = 0;
  }
  store.magic = STORE_MAGIC;
}

/* a store of N 0.9 .. 0.15. A memory as it was from the factory, untouched: the new one. Changed in anything, it stays, and keeps the TEMPO
 * RANGE that was one for all */
static void demos_new(void) {
  static const struct {
    uint16_t at, n;
  } F[] = {
#define AS(f) {OFF(struct store_s, f), sizeof store.f[0]}
      AS(mem_var), AS(mem_var2), AS(mem_patch), AS(mem_pas),  AS(mem_note), AS(mem_cond), AS(mem_xy),
      AS(mem_snap), AS(mem_condm), AS(mem_len), AS(mem_auto), AS(mem_show), AS(mem_shuf), AS(mem_swph)
#undef AS
  };
  static uint8_t v1[VAR_BYTES], v2[VAR2_BYTES];
  uint8_t had = store.range[3], g[3] = {store.range[0], store.range[1], store.range[2]};
  store.range[0] = store.range[1] = store.range[2] = 0;
  W = store;
  for (int i = 0; i < 8; i++) {
    int plain = 0;
    var_bits(i, &var, 0); /* (without VEL, as in store_new6()) */
    var_bits(i, &var, 1);
    for (int b = 0; b < VAR_BYTES; b++) {
      v1[b] = store.mem_var[i][b];
    }
    for (int b = 0; b < VAR2_BYTES; b++) {
      v2[b] = store.mem_var2[i][b];
    }
    int first = had > 1 ? 4 : had ? 3 : 1, last = had ? first : i ? 1 : 2;
    for (int old = first; old <= last && !plain; old++) {
      demo_old = (uint8_t)old;
      factory_memory(i);
      plain = same(store.mem_var[i], v1, sizeof v1) && same(store.mem_var2[i], v2, sizeof v2);
      for (int f = 2; f < (int)(sizeof F / sizeof F[0]); f++) {
        plain = plain && same((uint8_t *)&store + F[f].at + i * F[f].n, (uint8_t *)&W + F[f].at + i * F[f].n, F[f].n);
      }
    }
    demo_old = 0;
    if (plain) {
      factory_memory(i);
      continue;
    }
    for (int f = 0; f < (int)(sizeof F / sizeof F[0]); f++) {
      for (int b = 0; b < F[f].n; b++) {
        ((uint8_t *)&store)[F[f].at + i * F[f].n + b] = ((uint8_t *)&W)[F[f].at + i * F[f].n + b];
      }
    }
    for (int b = 0; b < 3; b++) {
      store.mem_rng[i][b] = g[b];
    }
    store.mem_ctr[i][0] = store.mem_ctr[i][1] = 0;
  }
}

void setup(void) {
  for (int t = 0; t < WT_N; t++) {
    gen_table(WT[t], HARM[t]);
  }
  for (int c = 0; c <= 127; c++) { /* cutoff 0..127 -> MIDI note 12..127, f = 2 sin(pi fc / 2fs) */
    FTAB[c] = 2 * sine(note_inc(12 + c * 115 / 127) / 4);
  }
  FTAB[128] = FTAB[127];
  int loaded = !settings_load(&store, sizeof store) && store.magic == STORE_MAGIC;
  if (!loaded && !settings_load(&store, OFF(struct store_s, mem_rng)) && store.magic == STORE_MAGIC) { /* 0.9's .. 0.15's */
    demos_new(); /* (once: an old memory loaded with SEL + SAVE and kept is not to be renewed) */
    loaded = 1;
  }
  if (!loaded && !settings_load(&store, OFF(struct store_s, mem_auto)) && store.magic == STORE_CYC5) { /* 0.8's */
    store_new6();
    loaded = 1;
  }
  if (!loaded && !settings_load(&store, OFF(struct store_s, mem_len)) && store.magic == STORE_CYC4) { /* 0.4's .. 0.7's */
    convert4();
    for (int i = 0; i < 8; i++) {
      var_first(i, 1);
    }
    store_new6();
    loaded = 1;
  }
  if (!loaded && !settings_load(&store_u.s3, sizeof store_u.s3) && store.magic == STORE_CYC3) { /* N 0.3's */
    convert3();
    convert4();
    for (int i = 0; i < 8; i++) {
      var_first(i, 0);
    }
    store_new6();
    loaded = 1;
  }
  if (!loaded && !settings_load(&store_u.s3, OFF(store3_t, mem_condm)) && store.magic == STORE_CYC2) { /* 0.1's, 0.2's */
    convert3();
    convert4();
    for (int i = 0; i < 8; i++) {
      var_first(i, 0);
    }
    demo_plain = 1;
    migrate();
    store_new6();
    loaded = 1;
  }
  store.clk[3] = 0;
  if (!loaded) {
    store.magic = STORE_MAGIC;
    store.slot = 0;
    store.outmode = 0;
    store.snap_bar = 1;
    store.wheel = 0;
    for (int i = 0; i < 8; i++) {
      factory_memory(i);
    }
    for (int k = 0; k < 4; k++) {
      store.clk[k] = CLK_INIT[k];
      store.range[k] = 0;
    }
  }
  store.slot &= 7;
  store.outmode = store.outmode == 1; /* anything else: LINE */
  store.snap_bar = store.snap_bar == 1, store.wheel = 0;
  store.clk[0] = store.clk[0] < TEMPOS ? store.clk[0] : CLK_INIT[0];
  for (int k = 1; k < 4; k++) {
    store.clk[k] &= 127;
  }
  store.range[0] = store.range[1] = store.range[2] = 0, store.range[3] = 3;
  for (int i = 0; i < 8; i++) {
    uint8_t *r = store.mem_rng[i];
    if ((r[0] ^ 10) > 200 || (r[1] ^ 10) > 200 || (r[2] & 15) >= TB_COUNT || (r[2] >> 4 ^ 2) >= AEVERYS) {
      r[0] = r[1] = r[2] = 0;
    }
  }
  page = PG_VAR;
  pas_reset(); /* the tracks' draws from their seeds (NOTE: before any start) */
  load_slot();
  eff_a = patch.p[PG_MAIN][0], eff_b = patch.p[PG_MAIN][1]; /* until audio() works them out */
  update_add();
  clock_setup();
  led_backlight(1);
  splash_on = 1, splash_t0 = millis(); /* the start screen first; loop() draws it */
  print("N ready");
}

static uint8_t store_dirty;
static uint32_t store_at;

static uint32_t rec_at;
static uint8_t rec_open; /* the step just entered can take another note of its chord */

static int notes_full(void) { /* more than a memory holds: say so (and the caller takes it back) */
  if (notes_used() <= NOTES_MAX) {
    return 0;
  }
  toast("FULL: 516 NOTES", 0);
  want_all = 1;
  return 1;
}
static void pat_len(pat_t *P, int n) { /* its LENGTH: up only as far as there is room */
  int was = P->len;
  P->len = (uint8_t)n;
  if (n > was && notes_full()) {
    while (P->len > was && notes_used() > NOTES_MAX) {
      P->len--;
    }
  }
}
static void pat_kept(void) { var.there[R_PTRN] |= (uint8_t)(1u << pat_cell()); } /* a group begun on PAT is there */
static int ptrn_keep(int c) { /* the group on into c, if there is room for it */
  int need = notes_used();
  for (int t = 0; t < TRACKS; t++) {
    need += pat_notes(PT(t)) - pat_notes(&grp[c][t]);
  }
  if (need > NOTES_MAX) {
    toast("FULL: 516 NOTES", 0);
    want_all = 1;
    return 0;
  }
  for (int t = 0; t < TRACKS && c != pt_on; t++) {
    grp[c][t] = *PT(t);
  }
  var.there[R_PTRN] |= (uint8_t)(1u << c);
  return 1;
}

static void pat_clear(pat_t *S) { /* no steps, none hidden past the end either */
  S->len = 0;
  for (int s = 0; s < PSTEPS; s++) {
    for (int j = 0; j < 4; j++) {
      S->note[s][j] = 0;
    }
  }
}

static void rec_first(void) { /* the first note or rest: only now the pattern before goes */
  if (rec_fresh) {
    rec_fresh = 0;
    pat_clear(pat_p);
  }
}

static void pat_changed(int dirty) { /* the page again */
  if (dirty && !modified) {
    modified = 1;
    draw_header();
  }
  if (!overlay()) {
    draw_pat();
  }
  for (int k = 0; k < 4; k++) {
    draw_knob(k);
  }
}
static int pat_put(int note, int chord) { /* a key: the step's note, or with the keys held its chord; 0 a rest. 0: no room */
  pat_t *S = pat_p, was = *S;
  uint8_t *N = S->note[pat_step];
  if (chord) {
    for (int j = 0; j < 4 && N[j] != note; j++) {
      if (!N[j]) {
        N[j] = (uint8_t)note;
        break;
      }
    }
  } else {
    N[1] = N[2] = N[3] = 0;
    N[0] = (uint8_t)note;
    pat_app = pat_step >= S->len;
    if (pat_app) {
      S->len = (uint8_t)(pat_step + 1);
    }
  }
  if (notes_full()) {
    *S = was;
    return 0;
  }
  pat_kept();
  pat_see(note);
  return 1;
}
static void pat_next(void) { /* on: a new pattern goes on at its end, one that was there comes round */
  int n = pat_app && pat_p->len < PSTEPS ? pat_p->len + 1 : pat_p->len;
  pat_step = (uint8_t)(pat_step + 1 < n ? pat_step + 1 : 0);
  pat_app = 0;
}
static void rec_shown(int note) { /* REC took a step: on HOME its lane, on PAT the roll */
  if (page == PG_PAS && !overlay()) {
    draw_lane(cur_trk);
  }
  if (page == PG_PAT) {
    pat_step = (uint8_t)(pat_p->len < PSTEPS ? pat_p->len : PSTEPS - 1);
    pat_see(note);
    pat_changed(1);
  }
}

static void rec_note(int note) { /* a key while recording */
  pat_t *S = pat_p, was;
  rec_first();
  was = *S;
  if (rec_open && S->len && millis() - rec_at < 60) { /* with the last: a chord */
    for (int j = 1; j < 4; j++) {
      if (!S->note[S->len - 1][j]) {
        S->note[S->len - 1][j] = (uint8_t)note;
        break;
      }
    }
  } else if (S->len < PSTEPS) {
    for (int j = 0; j < 4; j++) {
      S->note[S->len][j] = 0;
    }
    S->note[S->len][0] = (uint8_t)note;
    S->len = (uint8_t)(S->len + 1);
    rec_open = 1;
  } else {
    rec_on = 0; /* 32 steps: the end */
  }
  rec_at = millis();
  modified = 1;
  if (notes_full()) { /* no more: the end, with what is there */
    *S = was;
    rec_on = 0;
    return;
  }
  pat_kept();
  rec_shown(note);
}

static void rec_rest(void) {
  pat_t *S = pat_p, was;
  rec_first();
  was = *S;
  if (S->len < PSTEPS) {
    for (int j = 0; j < 4; j++) {
      S->note[S->len][j] = 0;
    }
    S->len = (uint8_t)(S->len + 1);
  }
  rec_open = 0;
  modified = 1;
  if (notes_full()) {
    *S = was;
    rec_on = 0;
    return;
  }
  pat_kept();
  if (S->len >= PSTEPS) {
    rec_on = 0;
  }
  rec_shown(0);
}

static uint8_t want_field; /* X or Y moved from outside: the COND page's field */
static void cond_move(int y, int v) { /* X (0) or Y (1), from MIDI */
  if (y) {
    cond_y = (uint8_t)v;
  } else {
    cond_x = (uint8_t)v;
  }
  want_field = 1;
}

static void var_ask_for(int r, int c) { /* c: 1..6; 0: nothing after all */
  v_ask[r] = (uint8_t)(c ? c : 7);
}
static void var_go(int rows, int what) { /* the rows of these bits: 0 on, 1 the pause, 2 by lot */
  static uint32_t rnd;
  if (what == 1) { /* (several: if one of them rests, all go on) */
    var_pause = (uint8_t)(var_pause & rows ? var_pause & ~rows : var_pause | rows);
    return;
  }
  rnd ^= micros() | 1u;
  for (int r = 0; r < VROWS; r++) {
    if (!(rows >> r & 1)) {
      continue;
    }
    int from = var_wait(r) ? var_wait(r) : var_cur[r], c = var_next(r, from, what ? W_RAND : var.way[r], &rnd);
    if (c && c != from) {
      var_ask_for(r, c);
    }
  }
}
static int ptrn_store(int c) { /* the group on, into the cell; that one plays on from there, the first stays as it is */
  int ok = ptrn_keep(c);
  if (ok) {
    var_ask_for(R_PTRN, 0);
    pt_on = (uint8_t)c, var_cur[R_PTRN] = (uint8_t)(c + 1);
    vr_n[R_PTRN] = 0;
    modified = 1;
  }
  return ok;
}
/* two taps, or more, evenly: the tempo. As fine as TEMPO's knob */
static void row_shown(void);
static void tempo_set(int bpm) { /* TEMPO, from any page: what shows it, anew */
  char s[12];
  int sync = clk_sync(store.clk[2]);
  if (sync != SY_INT) {
    keys_say("TEMPO: SYNC IS ", SYNAME[sync]);
  } else {
    store.clk[0] = (uint8_t)bpm_val(clamp(bpm, 40, 240));
    clock_setup();
    store_dirty = 1, store_at = millis();
    format_int(s, seq_bpm(store.clk[0]) * tempo_x);
    cat(s, " BPM");
    keys_say("TEMPO ", s);
    keys_ms = 3000;
  }
  if (want_all) {
    return;
  }
  draw_header();
  if (overlay()) {
    return;
  }
  if (page == PG_VAR) {
    draw_title();
  } else if (page == PG_KEYS) {
    draw_keys_line();
  } else if (page == PG_CLK) {
    draw_global();
    draw_knob(0);
  } else if (page == PG_RANGE) {
    draw_range();
    draw_knob(0); /* LOW and HIGH go with TEMPO */
    draw_knob(1);
  }
}
static void tap_tempo(void) {
  static uint32_t first, last;
  static int n;
  uint32_t now = millis(), gap = now - last;
  if (clk_sync(store.clk[2]) != SY_INT) {
    keys_say("TAP: SYNC IS NOT INT", "");
    return;
  }
  if (!n || gap > 2000 || (n > 1 && (gap * (uint32_t)(n - 1) > (last - first) * 3 / 2 || gap * (uint32_t)(n - 1) * 3 / 2 < last - first))) {
    first = now, n = 0; /* (a pause, or another tempo: from here) */
  }
  last = now, n++;
  if (n < 2) {
    keys_say("TAP", "");
    return;
  }
  int bpm = clamp((int)((60000u * (uint32_t)(n - 1) + (last - first) / 2) / (last - first ? last - first : 1)), 40 * tempo_x, 240 * tempo_x);
  tempo_set((bpm + tempo_x - 1) / tempo_x); /* (what is tapped is what the screen says) */
}
static int tool_set(const pat_t *D) { /* a pattern of TOOLS, if there is room */
  pat_t was = *pat_p;
  *pat_p = *D;
  if (notes_full()) {
    *pat_p = was;
    return 0;
  }
  pat_kept();
  modified = 1;
  return 1;
}
static void pat_hold(void) { /* PAT or TOOLS opened: the group there now, and that one until both are left */
  if (!on_pat() && !(page == PG_KEYS && pat_pg(keys_to))) {
    pat_edit = 0;
  } else if (!pat_edit) {
    pat_edit = (uint8_t)(pat_cell() + 1);
  }
}
static const uint8_t PAT_TO[VCELLS] = {7, 9, 11, 12, 14, 16}; /* SEL and C D E F G A: group a..f, the keys VAR has them on */
static void pat_copy(int c) { /* PAT: the part's pattern into group c; into one that is not there yet all four parts', or the others would be silent in it */
  static pat_t was[TRACKS];
  int from = pat_cell(), all = !(var.there[R_PTRN] >> c & 1);
  if (c == from) {
    return;
  }
  for (int t = 0; t < TRACKS; t++) {
    was[t] = grp[c][t];
    if (all || t == cur_trk) {
      grp[c][t] = grp[from][t];
    }
  }
  if (notes_full()) {
    for (int t = 0; t < TRACKS; t++) {
      grp[c][t] = was[t];
    }
    return;
  }
  var.there[R_PTRN] |= (uint8_t)(1u << c);
  pat_sent |= (uint8_t)(1u << c), pat_all |= (uint8_t)(all << c);
  modified = 1;
  draw_header();
}
static void pat_said(void) { /* SEL let go: where it went */
  char s[24] = "", *p = s;
  for (int c = 0; c < VCELLS; c++) {
    if (pat_sent >> c & 1) {
      *p++ = (char)('A' + c);
    }
  }
  if (pat_all) {
    *p++ = ',', *p++ = ' ';
    for (int c = 0; c < VCELLS; c++) {
      if (pat_all >> c & 1) {
        *p++ = (char)('A' + c);
      }
    }
  }
  *p = 0;
  cat(s, pat_all ? ": CH1-4" : "");
  keys_say("COPIED TO ", s);
}
static void clear_ask(int all) { /* empty the part's pattern, or all four's, in the group on show? */
  rec_cell = (uint8_t)pat_cell(), clr_all = (uint8_t)all;
  rec_on = 0;
  save_dlg = DLG_CLEAR, save_dlg_at = millis();
  warn_on = toast_on = 0;
  want_all = 1;
}
static void tools_keys(int shift) {
  pat_t N = *pat_p;
  int at = clamp(pat_step, 0, PSTEPS - 1);
  for (int i = 0; i < TOOL_KEYS; i++) {
    if (!key_pressed(TOOL_KEY[i])) {
      continue;
    }
    if (i == 6) {
      clear_ask(shift);
      return;
    }
    if (i < TRACKS) { /* into part i + 1, in the same group */
      pat_t *D = &grp[pat_cell()][i], was = *D;
      if (i == cur_trk) {
        continue;
      }
      *D = N;
      if (notes_full()) {
        *D = was;
      } else {
        pat_kept();
        modified = 1;
        toast("COPIED TO CH", i + 1);
      }
    } else if (i == 4 && N.len < PSTEPS && at <= N.len) { /* a rest in, at the frame */
      for (int s = PSTEPS - 1; s >= at; s--) {
        for (int j = 0; j < 4; j++) {
          N.note[s][j] = s > at ? N.note[s - 1][j] : 0;
        }
      }
      N.len++;
      if (tool_set(&N)) {
        tool_open();
      }
    } else if (i == 5 && at < N.len) { /* the step out */
      for (int s = at; s < PSTEPS; s++) {
        for (int j = 0; j < 4; j++) {
          N.note[s][j] = s < PSTEPS - 1 ? N.note[s + 1][j] : 0;
        }
      }
      N.len--;
      if (tool_set(&N)) {
        tool_open();
      }
      pat_step = (uint8_t)clamp(at, 0, N.len < PSTEPS ? N.len : PSTEPS - 1);
    }
    want_all = 1;
    return;
  }
}
static void snap_page(void) { /* SNAP: RECALL, for every memory: kept by itself; WAY EVERY LAST, this one's */
  int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
  int bar = e0 ? e0 > 0 : store.snap_bar;
  int way = clamp(sa_way + e1, 0, SA_COUNT - 1), every = clamp(sa_every + e2, 0, EVERYS - 1), last = clamp(sa_last + e3, 2, SNAPS);
  if (bar != store.snap_bar) {
    store.snap_bar = (uint8_t)bar;
    store_dirty = 1, store_at = millis();
    draw_knob(0);
  }
  if (way == sa_way && every == sa_every && last == sa_last) {
    return;
  }
  if (!sa_every && every) { /* on: the bars from here */
    sa_bars = 0, sa_part = seq_play, sa_first = 1;
  }
  int cells = last != sa_last;
  sa_way = (uint8_t)way, sa_every = (uint8_t)every, sa_last = (uint8_t)last;
  modified = 1;
  draw_header();
  if (cells && !overlay()) {
    draw_snap();
  }
  for (int k = 1; k < 4; k++) {
    draw_knob(k);
  }
}
static void snap_go(int what) { /* SNAP's black keys, as var_go(): 0 on, 1 the pause, 2 by lot */
  static uint32_t rnd;
  char s[4] = "";
  if (what == 1) {
    sa_pause = EVERY[sa_every] && !sa_pause;
    keys_say(!EVERY[sa_every] ? "EVERY IS OFF" : "SNAP GOES ON", "");
    if (sa_pause) { /* (the line itself says so) */
      keys_msg[0] = 0;
    }
    return;
  }
  rnd ^= micros() | 1u;
  int i = snap_next(snap_req ? snap_req : snap_cur, what ? SA_RAND : sa_way, &rnd);
  if (i) {
    snap_req = (uint8_t)i;
    format_int(s, i);
  }
  keys_say(i ? "SNAP " : "NO OTHER SNAPSHOT", s);
}
static void auto_page(int shift) {
  int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
  if (!shift) {
    e0 = accel(ENC_KNOB1, e0, 4), e1 = accel(ENC_KNOB2, e1, 4);
  }
  int x = clamp(auto_r[0] + e0, 0, 63), y = clamp(auto_r[1] + e1, 0, 63), v = clamp(auto_every + e2, 0, AEVERYS - 1), on = e3 ? e3 > 0 : auto_on;
  if (x == auto_r[0] && y == auto_r[1] && v == auto_every && on == auto_on) {
    return;
  }
  auto_r[0] = (uint8_t)x, auto_r[1] = (uint8_t)y, auto_every = (uint8_t)v, auto_on = (uint8_t)on;
  box_fit();
  modified = 1;
  draw_header();
  if (!overlay()) {
    draw_field();
  }
  for (int k = 0; k < 4; k++) {
    draw_knob(k);
  }
}
/* what a row was before it moved something else: there again when it goes back, until the memory is loaded. DUR ART ACC wherever they were; and
 * each row as it moved a knob. With the lengths the snapshots have for it */
typedef struct {
  uint8_t ok, lv[CYCN], len, snap[SNAPS];
} kept_t;
static kept_t kept[TRACKS][6];
static void kept_none(void) {
  for (int i = 0; i < TRACKS * 6; i++) {
    kept[i / 6][i % 6].ok = 0;
  }
}
static int cyc_taken(int r, int to) { /* DUR, ART or ACC that another row moves */
  int n = 0;
  for (int c = 0; c < 3; c++) {
    n |= c != r && to < C_TONE && pas.to[c] == to;
  }
  return n;
}
static void cyc_goes(int r, int d) { /* row r moves the next thing (d 1) or the one before (-1) that is free */
  static const uint8_t FIRST[5] = {TONE_MID, TONE_MID + 1, TONE_MID + 3, TONE_MID - 1, TONE_MID + 2}; /* to be heard at once */
  pas_t *S = &pas;
  int was = S->to[r], to = was;
  do {
    to = (to + d + C_TO) % C_TO;
  } while (cyc_taken(r, to));
  if (was >= C_TONE && to >= C_TONE) { /* the same moves on another knob */
    S->to[r] = (uint8_t)to;
    return;
  }
  kept_t *K = &kept[cur_trk][was < C_TONE ? was : 3 + r], *N = &kept[cur_trk][to < C_TONE ? to : 3 + r];
  K->ok = 1, K->len = S->clen[r];
  for (int i = 0; i < CYCN; i++) {
    K->lv[i] = S->cyc[r][i];
  }
  for (int i = 0; i < SNAPS; i++) {
    K->snap[i] = snaps[i].v[cur_trk][5 + r] & 31;
  }
  if (was < C_TONE) {
    S->flat[was] = (uint8_t)cyc_flat(S, r);
  }
  if (!N->ok) {
    N->len = to < C_TONE ? 1 : 5;
    for (int i = 0; i < CYCN; i++) {
      N->lv[i] = to < C_TONE ? S->flat[to] : i < 5 ? FIRST[i] : TONE_MID;
    }
    for (int i = 0; i < SNAPS; i++) {
      N->snap[i] = N->len;
    }
  }
  S->to[r] = (uint8_t)to, S->clen[r] = N->len;
  cyc_col = cyc_col < N->len ? cyc_col : (uint8_t)(N->len - 1);
  for (int i = 0; i < CYCN; i++) {
    S->cyc[r][i] = N->lv[i];
  }
  for (int i = 0; i < SNAPS; i++) {
    uint8_t *v = &snaps[i].v[cur_trk][5 + r];
    *v = (uint8_t)((*v & 0xE0) | N->snap[i]);
  }
  undo.s.v[cur_trk][5 + r] = (uint8_t)((undo.s.v[cur_trk][5 + r] & 0xE0) | N->len);
}
/* CYC's keys: white the step 1..16 (SEL: the cycle ends there); black F# G# A# the cycle (SEL: it moves the next thing), C# D# the step's level down and up; the last black one,
 * held: the part without its cycles, to compare */
static const uint8_t CYC_KEY[3] = {1, 3, 5};
#define CYC_DOWN 8
#define CYC_UP 10
#define CYC_CMP 25
static int cyc_keys(int shift) { /* 1: something is another; 2: in the memory */
  int did = 0;
  for (int i = 0; i < CYCN; i++) {
    if (key_pressed(WHITE_KEY[i])) {
      did |= 1;
      cyc_col = (uint8_t)i;
      if (shift && pas.clen[cyc_sel] != i + 1) {
        pas.clen[cyc_sel] = (uint8_t)(i + 1), did |= 2;
      }
    }
  }
  for (int c = 0; c < 3; c++) {
    if (key_pressed(CYC_KEY[c])) {
      cyc_sel = (uint8_t)c, did |= 1;
      if (shift) {
        cyc_goes(c, 1), did |= 2;
      }
    }
  }
  int d = key_pressed(CYC_UP) - key_pressed(CYC_DOWN), to = pas.to[cyc_sel], was = lv_ok(to, pas.cyc[cyc_sel][cyc_col]), v = clamp(was + d, 0, lv_max(to));
  if (d && v != was) {
    pas.cyc[cyc_sel][cyc_col] = (uint8_t)v, did |= 3;
  }
  return did;
}
static void range_page(int shift) { /* TEMPO RANGE: the memory's */
  int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
  int t = seq_bpm(store.clk[0]), by = clamp(range_by() + e2, 0, TB_COUNT - 1), ev = clamp(range_every() + e3, 0, AEVERYS - 1);
  uint8_t was[3] = {rng[0], rng[1], rng[2]};
  if (!shift) {
    e0 = accel(ENC_KNOB1, e0, 8), e1 = accel(ENC_KNOB2, e1, 8);
  }
  if (e0) {
    rng[0] = (uint8_t)((t - clamp(range_lo() + e0, 40, t)) ^ 10);
  }
  if (e1) {
    rng[1] = (uint8_t)((clamp(range_hi() + e1, t, 240) - t) ^ 10);
  }
  rng[2] = (uint8_t)(by | (ev ^ 2) << 4);
  if (was[0] == rng[0] && was[1] == rng[1] && was[2] == rng[2]) {
    return;
  }
  if ((was[2] & 15) != by) {
    clock_setup(); /* (OFF: TEMPO again) */
  }
  modified = 1;
  draw_header();
  if (!overlay()) {
    draw_range();
  }
  for (int k = 0; k < 4; k++) {
    draw_knob(k);
  }
}
static void tools_knobs(int shift) {
  int32_t e[4] = {encoder(ENC_KNOB1), encoder(ENC_KNOB2), encoder(ENC_KNOB3), encoder(ENC_KNOB4)};
  int8_t was[4];
  static pat_t N;
  if (!(e[0] | e[1] | e[2] | e[3])) {
    return;
  }
  int n = tool_base.len, lo = 127, hi = 0;
  for (int s = 0; s < n; s++) {
    for (int j = 0; j < 4; j++) {
      int v = tool_base.note[s][j];
      lo = v && v < lo ? v : lo, hi = v > hi ? v : hi;
    }
  }
  for (int k = 0; k < 4; k++) {
    was[k] = tool_v[k];
  }
  tool_v[0] = (int8_t)clamp(tool_v[0] + e[0], n ? 1 - n : 0, n ? n - 1 : 0);
  tool_v[1] = (int8_t)clamp(tool_v[1] + (shift ? e[1] : accel(ENC_KNOB2, e[1], 2)), hi ? (lo > 24 ? -24 : 1 - lo) : 0, hi ? (hi < 103 ? 24 : 127 - hi) : 0);
  tool_v[2] = (int8_t)clamp(tool_v[2] + e[2], 0, n ? clamp(PSTEPS / n, 1, 4) - 1 : 0); /* (no further than all of it goes in) */
  tool_v[3] = (int8_t)(e[3] ? e[3] > 0 : tool_v[3]);
  if (was[0] == tool_v[0] && was[1] == tool_v[1] && was[2] == tool_v[2] && was[3] == tool_v[3]) {
    return;
  }
  tool_make(&N);
  if (!tool_set(&N)) {
    for (int k = 0; k < 4; k++) {
      tool_v[k] = was[k];
    }
    return;
  }
  draw_header();
  if (!overlay()) {
    draw_tools();
  }
  for (int k = 0; k < 4; k++) {
    draw_knob(k);
  }
}
/* a cell's key: it is called, or not after all; the first of its row still held (0.3 s): on into a
 * route. 1: that. route_up(): a key let go; the first one's: the route is made, 1 */
static int route_down(int r, int c) {
  if (vr_n[r] && (vr_n[r] > 1 || millis() - vr_at[r] >= 300)) {
    int in = 0;
    for (int i = 0; i < vr_n[r]; i++) {
      in |= vr_list[r][i] == c;
    }
    if (!in && vr_n[r] < VCELLS) {
      vr_list[r][vr_n[r]++] = (uint8_t)c;
    }
    return 1;
  }
  var_ask_for(r, var_wait(r) == c + 1 ? 0 : c + 1);
  vr_list[r][0] = (uint8_t)c, vr_n[r] = 1, vr_at[r] = millis();
  return 0;
}
static int route_up(int r, int c) {
  if (!vr_n[r] || vr_list[r][0] != c) {
    return 0;
  }
  if (vr_n[r] > 1) {
    for (int i = 0; i < VCELLS; i++) {
      var.route[r][i] = i < vr_n[r] ? vr_list[r][i] : 0;
    }
    var.rlen[r] = vr_n[r], var.way[r] = W_ROUTE;
    modified = 1;
  }
  vr_n[r] = 0;
  return 1;
}
static void keep_cell(int r, int c) { /* what is on now, into the cell; SAVE keeps it with the memory */
  char l[2] = {(char)('A' + c), 0}, s[24] = "KEPT IN ";
  vr_n[r] = 0;
  if (r == R_PTRN) {
    if (!ptrn_store(c)) {
      return;
    }
  } else {
    for (int t = 0; t < TRACKS; t++) {
      var.cell[r][c][t] = (uint8_t)var_get(&tps[t], &mkp[t], r);
    }
    var.there[r] |= (uint8_t)(1u << c);
    var_ask_for(r, 0);
    var_cur[r] = (uint8_t)(c + 1);
    modified = 1;
  }
  cat(s, ROWLONG[r]);
  keys_say(s, l);
}
static void row_turn(int t, int e, int shift) { /* part t's number in the row, at once; and in the cell that is on */
  int r = var_row, c = var_cur[r], v = r == R_PTRN ? part_level(t) : var_get(&tps[t], &mkp[t], r), was = v;
  e = shift || r == R_ORDER ? e : accel(ENC_KNOB1 + t, e, r == R_PTRN || r == R_DENS ? 8 : 2);
  if (r == R_PTRN || r == R_DENS) {
    v = clamp(v + e, 0, 127);
  } else if (r == R_ORDER) {
    v = clamp(v + e, 0, O_COUNT - 1);
  } else if (r == R_TRANS) {
    v = clamp(m_trans(v) + e, -24, 24) + 64;
  } else if (shift) {
    v = clamp((v >> 5) + e, 0, MK_MIX) << 5 | (v & 31);
  } else {
    v = (v & 0xE0) | clamp((v & 31) + e, 0, MK_LV);
  }
  if (v == was) {
    return;
  }
  if (r == R_PTRN) { /* the level: not PTRN's, the memory's */
    tps[t].k[3] = (uint8_t)(v ^ LEVEL0);
  } else {
    var_set(r, t, v);
    if (c) {
      var.cell[r][c - 1][t] = (uint8_t)v;
    }
  }
  if (!modified) {
    modified = 1;
    draw_header();
  }
  if (page == PG_KEYS && !overlay()) {
    draw_level(t);
  } else if (page == PG_VAR && !overlay() && r != R_PTRN) {
    draw_var_row(r);
  }
  draw_knob(t);
}
static void snap_key(int i, int shift) {
  if (shift) { /* as the parts are now, X and Y too; SAVE keeps it with the memory */
    snap_req = 0; /* (not one waiting to come in over it) */
    snap_take(&snaps[i], tps, mkp, cond_x, cond_y);
    snap_cells(&snaps[i], pt_on + 1);
    snap_cur = (uint8_t)(i + 1);
    modified = 1;
  } else if (snaps[i].x >> 7) {
    snap_req = (uint8_t)(i + 1);
  }
}
static void row_shown(void) { /* the row, or what is on in it, has changed: the knobs and what is over them */
  for (int k = 0; k < 4 && page == PG_VAR; k++) {
    draw_knob(k);
  }
  if (overlay()) {
    return;
  }
  if (page == PG_VAR) {
    draw_title();
  } else if (page == PG_KEYS) {
    for (int t = 0; t < TRACKS; t++) {
      draw_level(t);
    }
    draw_keys_line();
  }
}
static void do_key(int what);
static int play_keys(int shift) { /* the keyboard as KEY_DO has it; 1: a key was pressed */
  int any = 0;
  for (int k = 0; k < KEY_COUNT; k++) {
    const keydo_t *K = &KEY_DO[k];
    int n = K->n, r = var_row;
    char s[32] = {(char)('A' + n), 0};
    if (K->what == KD_CELL && key_released(k)) {
      any |= route_up(r, n);
    }
    if (!key_pressed(k)) {
      continue;
    }
    any = 1, keys_msg[0] = 0;
    if (K->what == KD_MUTE) {
      mutes ^= (uint8_t)(1u << n);
    } else if (K->what == KD_ROW) {
      vr_n[r] = 0, var_row = (uint8_t)n;
    } else if (K->what == KD_CELL && shift) {
      keep_cell(r, n);
    } else if (K->what == KD_CELL && !(var.there[r] >> n & 1)) {
      keys_say("EMPTY (SEL FILLS): ", s);
    } else if (K->what == KD_CELL) {
      if (route_down(r, n)) {
        for (int i = 0; i < vr_n[r]; i++) {
          s[i] = (char)('A' + vr_list[r][i]), s[i + 1] = 0;
        }
        keys_say("ROUTE ", s);
      }
    } else if (K->what == KD_VAR) { /* the row's; SEL: all five */
      var_go(shift ? (1 << VROWS) - 1 : 1 << r, n);
      if (shift) {
        keys_say("ALL ROWS: ", n == 0 ? "ON" : n == 2 ? "BY LOT" : var_pause ? "PAUSE" : "MOVE");
      } else if (n == 1) {
        keys_say(ROWLONG[r], var_pause >> r & 1 ? "PAUSE" : EVERY[var.every[r]] ? "MOVES" : "EVERY IS OFF");
      }
    } else if (K->what == KD_SNAP) {
      s[0] = (char)('1' + n);
      keys_say(shift ? "KEPT IN SNAP " : snaps[n].x >> 7 ? "SNAP " : "EMPTY (SEL FILLS): ", s);
      snap_key(n, shift);
    } else {
      do_key(n);
    }
    if (!keys_msg[0] && page != PG_VAR && page != PG_KEYS && K->what <= KD_VAR && K->what != KD_MUTE) { /* (there it is to be seen) */
      row_title(s);
      keys_say(s, "");
    }
  }
  return any;
}
static uint32_t rst_at;
static void do_key(int what) { /* UNDO TOP TAP */
  if (what == DO_UNDO) {
    undo_req = undo.ok;
    keys_say(undo.ok ? "BEFORE THE SNAPSHOT" : "NO SNAPSHOT TO UNDO", "");
  } else if (what == DO_TOP) {
    top_req = (uint8_t)(top_req + (top_req == top_done));
    keys_say("ALL FROM THE TOP", "");
  } else {
    tap_tempo();
  }
}
static void new_seed(void) { /* a new phrase, from its start */
  pas_seed = (pas_seed * 1664525u + 1013904223u) ^ micros();
  shuf_seed = (uint16_t)(pas_seed >> 9);
  for (int t = 0; t < TRACKS; t++) { /* (SHUF's is the memory's) */
    modified |= m_order(tps[t].k[0]) == O_SHUF;
  }
  rst_req = rst_req + 1, rst_at = millis();
}

void loop(void) {
  static uint8_t held[KEY_COUNT], held_ch[KEY_COUNT]; /* the note a key plays, and on which MIDI channel */
  static uint32_t key_on; /* the keys whose note is on: let go on any page, it ends */
  static uint8_t save_pending, shown_play = 0xFF;
  static uint32_t shown_w;
  static uint32_t scope_at;
  int note_sync = clk_sync(store.clk[2]) == SY_NOTE, running = seq_play || note_sync;
  uint8_t st, d1, d2;
  int shift = button_held(BTN_SEL); /* SEL held: SHIFT (fine knobs; SAVE PRESETS REC do their other things) */

  if (splash_on) { /* the start screen: until it ends, or anything is touched (which then works as usual) */
    if (splash_touched() || millis() - splash_t0 >= SPL_END) {
      splash_on = 0;
      want_all = 1;
    } else {
      while (midi_read(&st, &d1, &d2)) { /* notes still play */
        uint8_t t = st & 0xF0;
        if (t == 0x90 && d2) {
          note_on(d1, d2);
        } else if (t == 0x80 || t == 0x90) {
          note_off(d1);
        }
      }
      splash_frame();
      return;
    }
  }

  /* SEL is SHIFT and a rest: a rest when it is let go and nothing else was touched meanwhile */
  static uint8_t sel_used;
  if (button_pressed(BTN_SEL)) {
    sel_used = 0;
  }
  if (shift || button_released(BTN_SEL)) {
    int other = keys() != 0 || (buttons() & ~(1u << BTN_SEL)) != 0 || save_dlg;
    for (int i = 0; i < KEY_COUNT; i++) {
      other |= key_pressed(i);
    }
    for (int i = 0; i < BTN_COUNT; i++) {
      other |= i != BTN_SEL && button_pressed(i);
    }
    for (int i = 0; i < ENC_COUNT; i++) {
      other |= encoder(i) != 0;
    }
    sel_used |= other != 0;
  }
  int rest = button_released(BTN_SEL) && !sel_used;

  /* MKV: the keys F G A B (from F3): a figure in part 1..4, at the next place for one; on and on while held */
  static uint8_t mk_keys, mk_ccs;
  for (int i = 0; i < TRACKS; i++) {
    if (page == PG_MKV && key_pressed(MK_KEY[i])) {
      mk_shot[i]++, mk_keys = (uint8_t)(mk_keys | 1u << i);
    }
    if (key_released(MK_KEY[i])) { /* (on any page) */
      mk_keys = (uint8_t)(mk_keys & ~(1u << i));
    }
  }

  /* FX: KEYS while it is held; let go soon and with nothing done, it stays. A dialog keeps it out */
  static uint8_t keys_used;
  static uint32_t keys_at;
  if (button_pressed(BTN_FX) && !save_dlg) {
    if (page == PG_KEYS) { /* it stayed: closed */
      page = keys_to;
    } else {
      keys_to = page, page = PG_KEYS;
      keys_used = keys_lock = 0, keys_msg[0] = 0, keys_at = millis();
    }
    warn_on = toast_on = 0;
    want_all = 1;
  }
  if (page == PG_KEYS && !save_dlg) {
    for (int k = 0; k < KEY_COUNT; k++) {
      keys_used |= key_pressed(k) != 0;
    }
    for (int i = 0; i < ENC_COUNT; i++) {
      keys_used |= encoder(i) != 0;
    }
    keys_used |= (buttons() & ~(1u << BTN_FX)) != 0;
  }
  if (button_released(BTN_FX) && page == PG_KEYS && !keys_lock) {
    if (keys_used || millis() - keys_at > 400) {
      page = keys_to;
      want_all = 1;
    } else {
      keys_lock = 1;
      draw_header();
    }
  }

  /* the keys: stopped, a key plays (in the part's octave). REC: each key a step of the part's pattern, keys
   * within 60 ms of each other one chord; SEL a rest; 32 steps or REC again: the end */
  for (int i = 0; i < SNAPS && page == PG_SNAP && !save_dlg; i++) { /* SNAP: the white keys */
    if (!key_pressed(WHITE_KEY[i])) {
      continue;
    }
    snap_key(i, shift);
    draw_header();
    if (!overlay()) {
      draw_snap();
    }
  }
  for (int k = 0; k < KEY_COUNT && page == PG_SNAP && !save_dlg; k++) { /* and VAR's > || ? */
    if (key_pressed(k) && KEY_DO[k].what == KD_VAR) {
      snap_go(KEY_DO[k].n);
      draw_header();
    }
  }
  if (live(page) && !save_dlg && play_keys(shift)) {
    draw_header();
    row_shown();
    if (page == PG_MOVE && !overlay()) {
      draw_moves();
    }
    for (int k = 0; k < 4 && page == PG_MOVE; k++) {
      draw_knob(k);
    }
  }
  cyc_off = page == PG_CYC && !save_dlg && key_held(CYC_CMP) ? (uint8_t)(1u << cur_trk) : 0;
  static uint8_t sel_was;
  if (sel_was != shift) { /* VAR MOVES: KNOB4 is TAKE with SEL */
    sel_was = (uint8_t)shift;
    if (page == PG_MOVE && !want_all) {
      draw_knob(3);
    }
  }
  int pick = page == PG_CYC && !save_dlg && shift;
  if (pick != cyc_pick) {
    cyc_pick = (uint8_t)pick;
    if (page == PG_CYC && !want_all) {
      draw_header();
      if (!overlay()) {
        draw_knob(0);
      }
    }
  }
  pick = page == PG_MAP && !save_dlg && shift && cond_sel >= V_ALL;
  if (pick != map_pick) {
    map_pick = (uint8_t)pick;
    if (page == PG_MAP && !want_all) {
      draw_header();
      if (!overlay()) {
        draw_knob(1);
      }
    }
  }
  pick = page == PG_PAT && !save_dlg && !rec_on && shift;
  if (pick != pat_pick) { /* PAT: where to */
    pat_pick = (uint8_t)pick;
    if (!pick && pat_sent && page == PG_PAT) {
      pat_said();
    }
    pat_sent = pat_all = 0;
    if (page == PG_PAT && !want_all) {
      draw_header();
    }
  }
  static uint8_t cmp_was;
  int cyk = page == PG_CYC && !save_dlg ? cyc_keys(shift) : 0;
  if (cyk & 2) {
    modified = 1;
  }
  if (cmp_was != (cyc_off != 0)) {
    cmp_was = cyc_off != 0;
    keys_msg[0] = 0;
    if (cyc_off) {
      keys_say("WITHOUT THE CYCLES", "");
    }
    cyk |= 1;
  }
  if (cyc_off) {
    keys_said = millis();
  }
  if (cyk && !want_all && page == PG_CYC) {
    draw_header();
    if (!overlay()) {
      draw_cyc();
    }
    for (int k = 0; k < 4; k++) {
      draw_knob(k);
    }
  }
  uint32_t asks = 0;
  for (int r = 0; r < VROWS; r++) {
    vr_n[r] = r == var_row && live(page) ? vr_n[r] : 0;
    asks |= (uint32_t)v_ask[r] << (r * 3);
  }
  if (asks && var_ask_done == var_ask_n) { /* to audio(), all rows at once */
    var_ask = asks;
    for (int r = 0; r < VROWS; r++) {
      v_ask[r] = 0;
    }
    var_ask_n = var_ask_n + 1;
  }
  if (page == PG_TOOLS && !save_dlg) {
    tools_keys(shift);
  }
  pat_hold();
  for (int k = 0; k < KEY_COUNT; k++) {
    int key = KEY_FIRST_NOTE + k;
    if (key_pressed(k) && page == PG_PAT && pat_pick) { /* no notes: a copy, or nothing */
      for (int c = 0; c < VCELLS; c++) {
        if (PAT_TO[c] == k) {
          pat_copy(c);
        }
      }
    } else if (key_pressed(k) && key_notes(page)) {
      key += key_up() * 12; /* (as it sounds, it is written) */
      held[k] = (uint8_t)key;
      if (!running) {
        key_on |= 1u << k;
        note_on(held[k], 100);
        held_ch[k] = cur_trk;
        midi_send((uint8_t)(0x90 | cur_trk), held[k], 100);
      }
      if (page == PG_PAS && running && !rec_on && !save_dlg && patch.engine != E_DRUM) { /* CH, playing: the part moves, from C4 */
        key_tr[cur_trk] = (int8_t)(key - 60);
        draw_knob(2);
      }
      if (rec_on) {
        rec_note(key);
      } else if (page == PG_PAT && !save_dlg) { /* PAT: into the step */
        if (pat_put(key, pat_keys != 0)) {
          pat_keys |= 1u << k;
          pat_changed(1);
        }
      }
    }
    if (key_released(k) && (pat_keys >> k & 1)) { /* the last of them let go: the next step */
      pat_keys &= ~(1u << k);
      if (!pat_keys && page == PG_PAT) {
        pat_next();
        pat_changed(0);
      }
    }
    if (key_released(k) && (key_on >> k & 1)) {
      key_on &= ~(1u << k);
      note_off(held[k]);
      midi_send((uint8_t)(0x80 | held_ch[k]), held[k], 0);
    }
  }
  while (midi_read(&st, &d1, &d2)) {
    uint8_t t = st & 0xF0;
    if (t == 0x90 && d2 && d1 == PAS_RST_NOTE) { /* C1: RST */
      rst_req = rst_req + 1, rst_at = millis();
    } else if (t == 0x90 && d2 && note_sync) { /* NOTE: a note a step */
      note_clk = note_clk + 1;
    } else if (t == 0x90 && d2) {
      note_on(d1, d2);
    } else if ((t == 0x80 || t == 0x90) && d1 != PAS_RST_NOTE && !note_sync) {
      note_off(d1);
    } else if (t == 0xB0 && d1 >= CC_MKV && d1 < CC_MKV + TRACKS) { /* a figure in a part from outside */
      int i = d1 - CC_MKV, on = d2 >= 64;
      if (on && !(mk_ccs >> i & 1)) {
        mk_shot[i]++;
      }
      mk_ccs = (uint8_t)((mk_ccs & ~(1u << i)) | (unsigned)on << i);
    } else if (t == 0xC0 && d1 < 8) { /* PRG: the memory, at the next step (the draws read it then) */
      store.slot = d1;
      load_slot();
      add_a = -1;
      want_all = 1;
    } else if (t == 0xC0 && d1 >= SNAP_PRG && d1 < SNAP_PRG + SNAPS) { /* PRG 16..31: a snapshot */
      if (snaps[d1 - SNAP_PRG].x >> 7) {
        snap_req = (uint8_t)(d1 - SNAP_PRG + 1);
      }
    } else if (t == 0xB0 && (d1 == CC_COND_X || d1 == CC_COND_X + 1)) { /* the conducting's X and Y */
      cond_move(d1 - CC_COND_X, d2);
    } else if (t == 0xE0) {
      bend = (int32_t)((d2 << 7) | d1) - 8192;
    } else if (t == 0xD0) {
      after = d1; /* channel pressure: the matrix's AFTER */
    } else if (t == 0xB0 && d1 == 1) {
      modwh = d2; /* the mod wheel: the matrix's MODWH */
    } else if (t == 0xB0 && (d1 == 74 || d1 == 71)) {
      patch.p[PG_MAIN][d1 == 74 ? 2 : 3] = d2;
      modified = 1;
      if (page == PG_MAIN) {
        draw_knob(d1 == 74 ? 2 : 3);
      }
    }
  }

  mk_hold = mk_keys | mk_ccs;

  /* pages: a tab's button, and again its next page; with SEL the one before. Not under a dialog */
  for (int t = 0; t < TABS && !save_dlg; t++) {
    int p = TAB_PAGE[t];
    if (!button_pressed(PGBTN[p])) {
      continue;
    }
    int at = tab_at(t, page), n = tab_len(t);
    if (at >= 0) {
      p = TAB_GROUP[t][(at + (shift ? n - 1 : 1)) % n];
    }
    if (p == PG_SNAP || p == PG_TOOLS || p == PG_CYC || live(p)) { /* (the keys are not notes there: no recording) */
      rec_on = 0;
    }
    if (p != page) {
      page = (uint8_t)p;
      want_all = 1;
      pat_hold();
    }
  }

  /* the four knobs: on the matrix page ROUTE SOURCE DEST AMOUNT */
  if (page == PG_MTX && !save_dlg) {
    int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3);
    int32_t e3 = shift ? encoder(ENC_KNOB4) : accel(ENC_KNOB4, encoder(ENC_KNOB4), 8); /* SHIFT: one a detent */
    int r = clamp(route + e0, 0, ROUTES - 1); /* the route first: turns in the same pass go to the new one */
    uint8_t *m = patch.mtx[r];
    int s = clamp(m[0] + e1, 0, S_COUNT - 1), d = clamp(m[1] + e2, 0, D_COUNT - 1), a = clamp(m[2] + e3, 0, 127);
    int edit = s != m[0] || d != m[1] || a != m[2];
    if (r != route || edit) {
      route = (uint8_t)r;
      if (edit) {
        m[0] = (uint8_t)s, m[1] = (uint8_t)d, m[2] = (uint8_t)a;
        if (!modified) {
          modified = 1;
          draw_header();
        }
      }
      draw_matrix();
      for (int k = 0; k < 4; k++) {
        draw_knob(k);
      }
    }
  }
  if (page == PG_CYC && !save_dlg) { /* CYC: CYCLE STEP LEVEL LENGTH */
    int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
    if (e0 || e1 || e2 || e3) {
      for (int i = 0; i < (e0 < 0 ? -e0 : e0) && shift; i++) {
        cyc_goes(cyc_sel, e0 < 0 ? -1 : 1);
        modified = 1, keys_msg[0] = 0;
      }
      cyc_sel = (uint8_t)(shift ? cyc_sel : (cyc_sel + e0 % 3 + 3) % 3);
      cyc_col = (uint8_t)clamp(cyc_col + e1, 0, CYCN - 1);
      int to = pas.to[cyc_sel], lv = clamp(lv_ok(to, pas.cyc[cyc_sel][cyc_col]) + e2, 0, lv_max(to)), len = clamp(pas.clen[cyc_sel] + e3, 1, CYCN);
      if (e2 || e3) {
        pas.cyc[cyc_sel][cyc_col] = (uint8_t)lv;
        pas.clen[cyc_sel] = (uint8_t)len;
        if (!modified) {
          modified = 1;
          draw_header();
        }
      }
      if (shift && e0) {
        draw_header();
      }
      draw_cyc();
      for (int k = 0; k < 4; k++) {
        draw_knob(k);
      }
    }
  }
  for (int t = 0; t < TRACKS && (page == PG_VAR || page == PG_KEYS) && !save_dlg; t++) { /* a knob a part, for the row */
    int32_t e = encoder(ENC_KNOB1 + t);
    if (e) {
      row_turn(t, e, shift);
    }
  }
  if (page == PG_MOVE && !save_dlg) { /* VAR MOVES: ROW, its WAY, EVERY and CHANCE; with SEL, TAKE for all */
    int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
    if (e0 || e1 || e2 || e3) {
      int at = 0;
      while (at < ROW_N - 1 && ROW_LIST[at] != var_row) {
        at++;
      }
      int r = ROW_LIST[clamp(at + e0, 0, ROW_N - 1)], w = clamp(var.way[r] + e1, 0, W_COUNT - 1), e = clamp(var.every[r] + e2, 0, EVERYS - 1);
      int tk = clamp(var.take + (shift ? e3 : 0), 0, TK_COUNT - 1), ch = clamp(var.chance[r] + (shift ? 0 : accel(ENC_KNOB4, e3, 2)), 0, MK_LV);
      var_row = (uint8_t)r;
      if (w != var.way[r] || e != var.every[r] || tk != var.take || ch != var.chance[r]) {
        if (e != var.every[r]) {
          var_bars[r] = 0;
        }
        var.way[r] = (uint8_t)w, var.every[r] = (uint8_t)e, var.take = (uint8_t)tk, var.chance[r] = (uint8_t)ch;
        if (!modified) {
          modified = 1;
          draw_header();
        }
      }
      if (!overlay()) {
        draw_moves();
      }
      for (int k = 0; k < 4; k++) {
        draw_knob(k);
      }
    }
  }
  if (page == PG_TOOLS && !save_dlg) {
    if (tool_for != pat_shows()) { /* opened, or another part or group */
      tool_open();
      want_all = 1;
    }
    tools_knobs(shift);
  } else if (page != PG_TOOLS) {
    tool_for = 255;
  }
  if (page == PG_PAT && !save_dlg) { /* PAT: SCROLL STEP NOTE LENGTH; recording, only SCROLL */
    int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
    if (rec_on) {
      e1 = e2 = e3 = 0;
    }
    if (!shift) {
      e0 = accel(ENC_KNOB1, e0, 4), e3 = accel(ENC_KNOB4, e3, 2);
    }
    if (e0 || e1 || e2 || e3) {
      pat_t *P = pat_p;
      int was = pat_step, dirty = 0;
      pat_lo = (uint8_t)clamp(pat_lo + e0, 0, PAT_TOP);
      if (e3) { /* the notes past the end stay, hidden */
        int n = clamp(P->len + e3, P->len ? 1 : 0, PSTEPS);
        dirty = n != P->len;
        pat_len(P, n);
        if (dirty) {
          pat_kept();
        }
      }
      pat_step = (uint8_t)clamp(pat_step + e1, 0, P->len < PSTEPS ? P->len : PSTEPS - 1);
      uint8_t *N = P->note[pat_step];
      if (pat_step != was) { /* the keys still held were the other step's */
        pat_keys = 0, pat_app = 0;
        if (pat_step < P->len) {
          pat_see(N[0]);
        }
      }
      if (e2 && pat_step < P->len && N[0]) { /* the step's notes a semitone up or down, a chord as it is */
        int lo = 127, hi = 0;
        for (int j = 0; j < 4; j++) {
          if (N[j]) {
            lo = N[j] < lo ? N[j] : lo, hi = N[j] > hi ? N[j] : hi;
          }
        }
        int d = clamp(e2, 1 - lo, 127 - hi);
        for (int j = 0; j < 4; j++) {
          N[j] = (uint8_t)(N[j] ? N[j] + d : 0);
        }
        dirty |= d != 0;
        pat_see(e2 > 0 ? hi + d : lo + d);
      }
      pat_changed(dirty);
    }
  }
  if (page == PG_MAP && !save_dlg) { /* MAP: CH, what is moved, how much by X and by Y */
    int32_t e0 = encoder(ENC_KNOB1), e1 = encoder(ENC_KNOB2), e2 = encoder(ENC_KNOB3), e3 = encoder(ENC_KNOB4);
    if (!shift) { /* SHIFT: one a detent */
      e2 = accel(ENC_KNOB3, e2, 8), e3 = accel(ENC_KNOB4, e3, 8);
    }
    if (e0) { /* the part first: turns in the same pass go to the new one */
      cur_trk = (uint8_t)clamp(cur_trk + e0, 0, TRACKS - 1);
      add_a = -1;
      want_all = 1;
    }
    if (e1 || e2 || e3) {
      if (shift && e1 && cond_sel < V_ALL) { /* SEL: the first of the rows it is for */
        cond_sel = V_ALL;
      } else if (shift && e1) { /* the next knob the other row has not */
        uint8_t *to = tone_to[cur_trk];
        int r = cond_sel - V_ALL;
        for (int n = e1 < 0 ? -e1 : e1, d = e1 < 0 ? -1 : 1; n; n--) {
          int c = to[r] + d;
          c += c == to[!r] ? d : 0;
          if (c < 0 || c > 3) {
            break;
          }
          to[r] = (uint8_t)c;
          modified = 1;
        }
        draw_header();
      } else {
        cond_sel = (uint8_t)clamp(cond_sel + e1, 0, V_ROWS - 1);
      }
      for (int a = 0; a < 2; a++) {
        uint8_t *p = cond_p(cur_trk, cond_sel, a);
        int now = clamp(*p + (a ? e3 : e2), 1, 127);
        if (now != *p) {
          *p = (uint8_t)now;
          if (!modified) {
            modified = 1;
            draw_header();
          }
        }
      }
      if (!overlay()) {
        page == PG_MAP ? draw_map() : draw_cond();
      }
      for (int k = 1; k < 4; k++) {
        draw_knob(k);
      }
    }
  }
  if (page == PG_MKV && !save_dlg) { /* MKV: PART RATIO CHANCE STAY */
    int32_t e3 = encoder(ENC_KNOB1), e0 = encoder(ENC_KNOB2), e1 = encoder(ENC_KNOB3), e2 = encoder(ENC_KNOB4);
    if (e3) { /* the part first: turns in the same pass go to the new one */
      cur_trk = (uint8_t)clamp(cur_trk + e3, 0, TRACKS - 1);
      rec_on = 0;
      add_a = -1;
      want_all = 1;
    }
    if (!shift) {
      e1 = accel(ENC_KNOB3, e1, 2), e2 = accel(ENC_KNOB4, e2, 2);
    }
    if (e0 || e1 || e2) {
      mk_t *K = &mkp[cur_trk];
      K->ratio = (uint8_t)clamp(K->ratio + e0, 0, MK_MIX);
      K->chance = (uint8_t)clamp(K->chance + e1, 0, MK_LV);
      K->stay = (uint8_t)clamp(K->stay + e2, 0, MK_LV);
      if (!modified) {
        modified = 1;
        draw_header();
      }
      if (!overlay()) {
        draw_mkv();
      }
      for (int k = 0; k < 4; k++) {
        draw_knob(k);
      }
    }
  }
  if (!save_dlg && page == PG_SNAP) {
    snap_page();
  } else if (!save_dlg && page == PG_COND) {
    auto_page(shift);
  } else if (!save_dlg && page == PG_RANGE) {
    range_page(shift);
  }
  for (int k = 0; k < 4 && page != PG_MTX && page != PG_CYC && page != PG_COND && page != PG_SNAP && page != PG_MKV && page != PG_PAT && page != PG_VAR && page != PG_MOVE && page != PG_KEYS && page < PG_TOOLS && !(page == PG_CLK && k > 1) && !save_dlg; k++) {
    uint8_t *pv = knob_val(page, k);
    int32_t det = encoder(ENC_KNOB1 + k);
    int v = knob_turn(page, k, *pv, det, shift);
    if (v == *pv) {
      continue;
    }
    int was = *pv;
    *pv = (uint8_t)v;
    draw_knob(k);
    if (page == PG_CLK) { /* not the memory: kept by itself, a moment after the last turn */
      store_dirty = 1, store_at = millis();
      clock_setup();
      if (k == 1) {
        draw_knob(0);
        draw_header();
      }
      if (!overlay()) {
        draw_global();
      }
      continue;
    }
    if (page == PG_PAS) { /* the part's ORDER DENSITY TRANS TIME: the memory's */
      modified = 1;
      draw_header();
      continue;
    }
    if (!modified) {
      modified = 1;
      draw_header();
    }
    if (page == PG_MAIN && k == 0 && is_chip(patch.engine)) {
      draw_knob(1); /* COLOR's name follows the wave */
    }
    if ((page == PG_MAIN && k < 2) || page == PG_ENV || page == PG_LFO || page == PG_LFO2) {
      want_scope = 1;
    }
    if (page == PG_GLO && k == 0 && (was >> 5) != (v >> 5)) {
      draw_header();
    }
  }

  /* engine, chord (the last one: POLY), preset, octave */
  int32_t de = encoder(ENC_SELECT), dc = encoder(ENC_ALGORITHM), dp = encoder(ENC_PRESETS);
  /* every detent counts, even several in one pass */
  if (!snd_page(page)) { /* off the sound's pages: X and Y; on PAT with SEL, SELECT: the group to see and edit, heard or not */
    if (on_pat() && shift && de && !rec_on && !save_dlg) {
      int c = clamp(pat_cell() + de, 0, VCELLS - 1);
      pat_edit = (uint8_t)(c + 1);
      want_all = 1;
    } else if ((de || dc) && !save_dlg) {
      int mx = shift ? de : accel(ENC_SELECT, de, 8), my = shift ? dc : accel(ENC_ALGORITHM, dc, 8);
      if (auto_on) { /* AUTO: its box, and the point with it */
        int x = auto_c[0], y = auto_c[1];
        auto_c[0] = (uint8_t)clamp(x + mx, 1, 127), auto_c[1] = (uint8_t)clamp(y + my, 1, 127);
        box_fit();
        mx = auto_c[0] - x, my = auto_c[1] - y;
        if ((mx || my) && !modified) {
          modified = 1;
          draw_header();
        }
      }
      cond_x = (uint8_t)clamp(cond_x + mx, 1, 127);
      cond_y = (uint8_t)clamp(cond_y + my, 1, 127);
      want_field = 1;
    }
    de = dc = 0;
  }
  if (de) {
    set_engine((int)(((patch.engine + de) % E_COUNT + E_COUNT) % E_COUNT));
    modified = 1;
    add_a = -1;
    want_all = 1;
  }
  if (dc && patch.engine != E_DRUM) {
    patch.chord = (uint8_t)(((patch.chord + dc) % CHORD_COUNT + CHORD_COUNT) % CHORD_COUNT);
    modified = 1;
    draw_header();
  }
  int sel = button_pressed(BTN_SEL);
  if (save_dlg) { /* a dialog: PRESETS picks where to (SAVE, COPY), SEL says no, 15 s with nothing says no too */
    if (dp && (save_dlg == DLG_SAVE || save_dlg == DLG_COPY)) {
      save_to = (uint8_t)((save_to + dp) & 7);
      save_dlg_at = millis();
      draw_save_dlg();
      dp = 0;
    } else if (dp && save_dlg == DLG_FACTORY) { /* this N's, or 0.13's */
      fac_old ^= 1;
      save_dlg_at = millis();
      draw_save_dlg();
      dp = 0;
    }
    if (sel || millis() - save_dlg_at > SAVE_DLG_MS) {
      save_dlg = 0;
      sel = 0;
      want_all = 1;
    }
  }
  if (toast_on && millis() - toast_at > TOAST_MS) {
    toast_on = 0;
    want_all = 1;
  }
  if (dp && shift) { /* SHIFT + PRESETS, on every page: TEMPO */
    tempo_set(seq_bpm(store.clk[0]) + accel(ENC_PRESETS, dp, 8));
    dp = 0;
  }
  if (dp) {
    if (modified && !warn_on) { /* unsaved: the first turn only warns (SAVE keeps the sound, a second turn drops it) */
      warn_on = 1, warn_at = millis();
      draw_warn();
    } else {
      warn_on = 0;
      store.slot = (uint8_t)((store.slot + dp) & 7);
      load_slot();
      add_a = -1;
      want_all = 1;
    }
  }
  if (warn_on && millis() - warn_at >= WARN_MS) { /* not turned again: the warning goes, the sound stays */
    warn_on = 0;
    want_all = 1;
  }
  int oup = button_pressed(BTN_OCT_UP), odn = button_pressed(BTN_OCT_DOWN);
  if (shift && (oup || odn) && !save_dlg) { /* SHIFT + OCT: the track the panel edits */
    cur_trk = (uint8_t)((cur_trk + oup - odn + TRACKS) % TRACKS);
    rec_on = 0;
    add_a = -1;
    want_all = 1;
    oup = odn = 0;
  }
  if (page == PG_TOOLS && (oup || odn)) { /* TOOLS: the step INS and DEL are for */
    if (!save_dlg) {
      pat_step = (uint8_t)clamp(pat_step + oup - odn, 0, pat_p->len < PSTEPS ? pat_p->len : PSTEPS - 1);
      want_all = 1;
    }
    oup = odn = 0;
  }
  int oct = clamp(key_oct[cur_trk] + oup - odn, -4, 3);
  if (oct != key_oct[cur_trk] && key_notes(page) && patch.engine != E_DRUM && !save_dlg) { /* the keyboard's octave, where it plays notes */
    key_oct[cur_trk] = (int8_t)oct;
    if (!want_all) {
      draw_header();
    }
  }
  int32_t es = page == PG_CLK && !save_dlg ? encoder(ENC_KNOB3) : 0, eo = page == PG_CLK && !save_dlg ? encoder(ENC_KNOB4) : 0;
  if (es && shift) { /* SEL + SWING's knob: x1 x2, the memory's too */
    if ((es > 0) != (tempo_x > 1)) {
      tempo_x = es > 0 ? 2 : 1;
      modified = 1;
      draw_header();
      draw_knob(0);
      if (!overlay()) {
        draw_global();
      }
    }
    es = 0;
  }
  int sw = clamp(swing + es, 0, SWING_MAX);
  if (sw != swing) { /* SWING: the memory's */
    swing = (uint8_t)sw;
    modified = 1;
    draw_header();
    if (!overlay()) {
      draw_global();
    }
    draw_knob(2);
  }
  if (eo && (eo > 0) != store.outmode) { /* OUTPUT: LINE or MOD (kept in flash, for every preset) */
    store.outmode = eo > 0;
    save_pending = 1;
    draw_header();
    if (!overlay()) {
      draw_global();
    }
    draw_knob(3);
  }
  if (button_pressed(BTN_SAVE)) {
    if (!save_dlg) { /* the first press asks: SAVE where to (this preset unless PRESETS says another); SHIFT: the
                      * factory sound */
      save_dlg = shift ? DLG_FACTORY : DLG_SAVE;
      save_to = store.slot, fac_old = 0;
      save_dlg_at = millis();
      warn_on = 0;
      toast_on = 0;
      want_all = 1;
    } else { /* SAVE again: yes */
      switch (save_dlg) {
        case DLG_SAVE: /* the sound into the slot, which becomes the one playing */
          for (int t = 0; t < TRACKS; t++) { /* the memory: all three tracks */
            store.mem_patch[save_to][t] = tp[t];
            pasm_t *D = &store.mem_pas[save_to][t];
            pas_pack(D, &tps[t]);
            mk_pack(&D->oct, D->clen, &mkp[t]);
            store.mem_condm[save_to][t][0] = condm[t][0], store.mem_condm[save_to][t][1] = condm[t][1];
          }
          store.mem_cond[save_to] = cond;
          var.ptrn = (uint8_t)(pt_on + 1);
          var_bits(save_to, &var, 1);
          for (int t = 0; t < TRACKS; t++) {
            tone_bits(save_to, t, &tps[t], 1);
          }
          chance_bits(save_to, &var, 1);
          pats_pack(save_to, grp);
          extra_save(save_to);
          store.mem_xy[save_to][0] = cond_x, store.mem_xy[save_to][1] = cond_y;
          for (int i = 0; i < SNAPS; i++) {
            store.mem_snap[save_to][i] = snaps[i];
          }
          tone_map(save_to, 1);
          store.slot = save_to;
          modified = 0;
          save_pending = 1;
          toast("SAVED TO P", save_to + 1);
          break;
        case DLG_FACTORY: /* this slot's factory sound, unsaved (SAVE keeps it) */
          demo_old = fac_old;
          for (int c = 0; c < VCELLS * TRACKS; c++) {
            pat_clear(&grp[c / TRACKS][c % TRACKS]);
          }
          pt_on = rec_cell = 0, pat_edit = 0;
          for (int t = 0; t < TRACKS; t++) {
            factory_track(store.slot, t, &tp[t], &tps[t], &grp[0][t]);
            mkp[t] = factory_mk(store.slot, t);
          }
          demo_groups_in(store.slot, grp);
          { /* (what is new in CYC6: the store's own stays until SAVE) */
            static uint8_t was[2 + SHOWS + 1 + 2 + TRACKS * 2 + 3 + 2];
            uint8_t *m[6] = {store.mem_auto[store.slot], store.mem_show[store.slot], store.mem_shuf[store.slot], store.mem_swph[store.slot][0], store.mem_rng[store.slot], store.mem_ctr[store.slot]};
            static const uint8_t N[6] = {2, SHOWS + 1, 2, TRACKS * 2, 3, 2};
            int n = 0;
            for (int j = 0; j < 6; j++) {
              for (int b = 0; b < N[j]; b++) {
                was[n++] = m[j][b];
              }
            }
            extra_first(store.slot);
            demo_extra(store.slot);
            extra_load(store.slot);
            n = 0;
            for (int j = 0; j < 6; j++) {
              for (int b = 0; b < N[j]; b++) {
                m[j][b] = was[n++];
              }
            }
          }
          alt_ok = 0, pat_ch = 255, tool_for = 255;
          undo.ok = undo_req = 0;
          kept_none();
          snap_req = 0, snap_cur = 0;
          cond_x = cond_y = 64;
          factory_play(tps, mkp, &cond, condm, snaps);
          song_play(store.slot, tps, mkp, &cond, condm, snaps);
          tone_none();
          var_make(&var, tp, tps, mkp);
          var.there[R_PTRN] = (1 << VCELLS) - 1;
          demo_var(store.slot, &var);
          var_none();
          modified = 1;
          add_a = -1;
          demo_old = 0;
          toast("FACTORY MEMORY, UNSAVED", 0);
          break;
        case DLG_CLEAR: /* the part's pattern */
          for (int t = 0; t < TRACKS; t++) {
            if (clr_all || t == cur_trk) {
              pat_clear(&grp[rec_cell][t]);
            }
          }
          pat_ch = tool_for = 255;
          modified = 1;
          toast(clr_all ? "EMPTIED: CH1-4" : "EMPTIED: CH", clr_all ? 0 : cur_trk + 1);
          break;
        default:
          break;
      }
      save_dlg = 0;
      want_all = 1;
    }
  }

  /* PLAY: the clock (SHIFT + PLAY: a new seed, a new phrase); REC: RST, the draws from the start again */
  if (button_pressed(BTN_PLAY)) {
    if (shift) {
      new_seed();
      toast("NEW SEED", 0);
      want_all = 1;
    } else if (!note_sync) {
      seq_play ? clock_stop() : clock_start();
    }
  }
  if (button_pressed(BTN_REC) && !save_dlg) { /* REC: the part's pattern from the keys; SHIFT + REC: empty it */
    if (shift) { /* it asks */
      clear_ask(0);
    } else if (!rec_on) {
      rec_cell = (uint8_t)pat_cell(); /* (VAR may bring another in meanwhile) */
      rec_on = rec_fresh = 1, rec_open = 0; /* (the pattern plays on until the first note) */
      if (page != PG_PAT) { /* (PAT: recorded there) */
        page = on_pat() ? PG_PAT : PG_PAS;
      }
      pat_keys = 0;
    } else {
      rec_on = 0;
    }
    want_all = 1;
  }
  if (rest && rec_on) { /* recording: SEL a rest */
    rec_rest();
  } else if (rest && page == PG_PAT) { /* PAT: SEL alone, the step a rest */
    if (pat_put(0, 0)) {
      pat_next();
      pat_keys = 0;
      pat_changed(1);
    }
  }
  if (page == PG_KEYS && save_dlg) { /* a dialog: over the page that was there */
    page = keys_to;
    want_all = 1;
  }
  if (store_dirty && millis() - store_at > 2000) { /* ARP, SEQ, the steps: kept a while after the last change */
    store_dirty = 0;
    save_pending = 1;
  }
  if (save_pending && env_idle && !gate && !step_mask) { /* saving stalls the sound: only when silent */
    settings_save(&store, sizeof store);
    save_pending = 0;
  }

  update_add();

  /* the screen: what audio() changed */
  if (shown_play != seq_play) {
    shown_play = seq_play;
    draw_header();
  }
  if (ch_shown != ch_sounds() && !want_all) {
    draw_chs();
  }
  for (int t = 0; t < TRACKS && page == PG_MKV && !overlay() && !want_all; t++) { /* a part's bar */
    if (mk_drawn[t] != mk_sig(t)) {
      draw_mk_bar(t);
    }
  }
  for (int r = 0; r < VROWS && page == PG_VAR && !overlay() && !want_all; r++) {
    if (vr_sig[r] != var_row_sig(r)) {
      draw_var_row(r);
      if (r == var_row) {
        row_shown();
      }
    } else if (vl_sig[r] != var_line_sig(r)) {
      draw_var_line(r);
    }
  }
  if (keys_msg[0] && millis() - keys_said > keys_ms) { /* said */
    keys_msg[0] = 0;
    if (page == PG_VAR || page == PG_KEYS) {
      row_shown();
    } else if (!want_all) {
      draw_header();
    }
  }
  if (page == PG_KEYS && keys_drawn != keys_sig() && !overlay() && !want_all) {
    draw_keyboard();
    row_shown();
  }
  if (page == PG_VAR && !overlay() && !want_all && millis() - snap6_at > 30) {
    snap6_at = millis();
    if (snap6_sig != snap6_now()) {
      draw_snap6();
    }
  }
  static uint32_t shown_var;
  if (shown_var != var_done) { /* a cell came in: the numbers on HOME and TUPLET */
    shown_var = var_done;
    if (page == PG_MKV && !overlay() && !want_all) {
      draw_mkv();
    }
    for (int k = 0; k < 4 && (page == PG_PAS || page == PG_MKV) && !want_all; k++) {
      draw_knob(k);
    }
    if (!want_all) {
      row_shown();
    }
  }
  static uint8_t shown_pt;
  if (shown_pt != pt_on) { /* another pattern group: HOME's lanes; PAT, its or not */
    shown_pt = pt_on;
    if (page == PG_PAS && !overlay() && !want_all) {
      draw_parts();
    }
    want_all |= on_pat();
  }
  if (!running) { /* stopped: the keys' transposition goes */
    for (int t = 0; t < TRACKS; t++) {
      if (key_tr[t]) {
        key_tr[t] = 0;
        if (page == PG_PAS && t == cur_trk && !want_all) {
          draw_knob(2);
        }
      }
    }
  }
  static uint8_t lap_was[TRACKS]; /* a pattern from its start again: a light, on CH */
  static uint32_t lap_at[TRACKS];
  uint8_t laps = 0;
  for (int t = 0; t < TRACKS; t++) {
    if (lap_was[t] != lap[t]) {
      lap_was[t] = lap[t], lap_at[t] = millis() | 1u;
    }
    if (!running || (lap_at[t] && millis() - lap_at[t] > 120)) {
      lap_at[t] = 0;
    }
    laps = (uint8_t)(laps | (lap_at[t] != 0) << t);
  }
  if (laps != lap_on) {
    uint8_t moved = laps ^ lap_on;
    lap_on = laps;
    for (int t = 0; t < TRACKS && page == PG_PAS && !overlay() && !want_all; t++) {
      if (moved >> t & 1) {
        draw_lane(t);
      }
    }
  }
  if (page != PG_PAT) {
    pat_ch = 255, pat_keys = 0;
  } else if (pat_ch != pat_shows()) { /* opened, or another part or group */
    pat_fit();
    want_all = 1;
  } else if (pat_drawn != pat_now() && !overlay() && !want_all) { /* the step playing */
    int was = pat_drawn;
    pat_drawn = pat_now();
    if (was >= 0) {
      draw_pat_col(was);
    }
    if (pat_drawn >= 0) {
      draw_pat_col(pat_drawn);
    }
    draw_pat_cur();
  }
  static uint32_t shown_tw[TRACKS];
  for (int t = 0; t < TRACKS && page == PG_PAS && !overlay() && !want_all; t++) { /* a part's step: its lane */
    if (shown_tw[t] != hw[t]) {
      shown_tw[t] = hw[t];
      draw_lane(t);
    }
  }
  static uint32_t shown_bw[TRACKS];
  for (int t = 0; t < TRACKS && page == PG_VAR && !want_all; t++) { /* its place, on VAR */
    if (shown_bw[t] != hw[t]) {
      shown_bw[t] = hw[t];
      draw_box(t);
    }
  }
  if (shown_w != ph_w && !overlay() && !want_all) { /* the panel's part's step: the CYC page, the header */
    shown_w = ph_w;
    if (page == PG_CYC) {
      draw_cyc_cells(); /* (over the frame before, too) */
    }
  }
  static uint32_t shown_auto, shown_flags;
  if (shown_auto != auto_w) { /* AUTO has moved */
    shown_auto = auto_w;
    want_field = 1;
  }
  uint32_t flags = auto_on;
  if (shown_flags != flags) {
    shown_flags = flags;
    if (page == PG_COND || page == PG_MAP || page == PG_VAR) {
      want_all = 1;
    }
  }
  static uint32_t range_t, bpm_t;
  bpm_follow();
  if ((bpm_x || (page == PG_CLK && !overlay())) && !want_all && millis() - bpm_t > 100 && bpm_shown != bpm_now()) {
    bpm_t = millis();
    page == PG_CLK ? draw_global() : draw_bpm();
  }
  if (millis() - range_t > 100 && !overlay() && !want_all) { /* the tempo moves */
    if (page == PG_RANGE && range_drawn != range_sig()) {
      range_t = millis();
      draw_range();
    }
  }
  static uint32_t shown_snap, snap_at;
  if (shown_snap != snap_done) { /* a snapshot came in: the values on every page are its own */
    shown_snap = snap_done;
    want_all = 1;
  }
  if (page == PG_SNAP && snap_req && !overlay() && !want_all && millis() - snap_at > 150) { /* waiting: it blinks */
    int i = (snap_req - 1) & 15;
    snap_at = millis();
    draw_snap_cell(i, (int)(snap_at / 150 & 1));
  }
  if (want_field && !want_all && millis() - scope_at > 30) {
    want_field = 0;
    if (page == PG_COND && !overlay()) {
      scope_at = millis();
      draw_field();
    }
    if (page == PG_VAR && !overlay()) {
      scope_at = millis();
      draw_xy();
    }
  }
  if (want_all) {
    want_all = want_scope = want_field = 0;
    draw_all();
    shown_w = ph_w;
  } else if ((page == PG_LFO2 || page == PG_LFO) && !overlay() && millis() - scope_at > 70 &&
             (want_scope || lfo_drawn_w != lfo_hist_w || lfo_drawn_shape != lfo_shape(patch.p[PG_LFO2][0]))) {
    want_scope = 0;
    scope_at = millis(); /* the LFO's place, ~14 times a second */
    draw_lfo();
  } else if (page == PG_ENV && !overlay() && millis() - scope_at > 70 && (want_scope || env_drawn != env_now)) {
    want_scope = 0;
    scope_at = millis(); /* the envelope's level, ~14 times a second while it moves */
    draw_env();
  } else if ((page == PG_MAIN || page == PG_GLO) && !overlay() && millis() - scope_at > 70 &&
             (want_scope || eff_a != scope_a || eff_b != scope_b || (patch.engine == E_DRUM && dr_lit[cur_trk] != kit_shown))) {
    /* the scope follows the modulation, ~14 times a second (a redraw takes ~25 ms to send) */
    want_scope = 0;
    scope_at = millis();
    draw_scope();
  }

  /* lights: the page, the octave, ARP, PLAY on the beat, REC, SAVE while unsaved, the keys sounding */
  for (int t = 0; t < TABS; t++) {
    int p = TAB_PAGE[t];
    led_button(PGBTN[p], tab_at(t, page) >= 0);
  }
  led_button(BTN_OCT_DOWN, key_notes(page) && key_up() < 0);
  led_button(BTN_OCT_UP, key_notes(page) && key_up() > 0);
  led_button(BTN_SAVE, modified && (millis() & 512));
  led_button(BTN_FX, page == PG_KEYS);
  led_button(BTN_SEL, shift || save_dlg); /* SHIFT held, or a dialog waiting for its answer */
  led_button(BTN_PLAY, seq_play ? beat_led : 0);
  led_button(BTN_REC, rec_on ? (millis() & 256) != 0 : millis() - rst_at < 120); /* REC, or a MIDI RST */
  uint32_t lit = 0;
  int poly = is_poly() || patch.engine == E_DRUM;
  for (int w = 0; w < VOICES; w++) {
    if (!snd_on[w]) {
      continue;
    }
    int nt[4], n = 1;
    nt[0] = snd_note[w];
    if (!poly) {
      n = chord_notes(snd_note[w], patch.chord, patch.p[PG_GLO][0] >> 5, nt);
    }
    for (int j = 0; j < n; j++) {
      for (int k = 0; k < KEY_COUNT; k++) { /* every key of that note */
        if ((KEY_FIRST_NOTE + k) % 12 == nt[j] % 12) {
          lit |= 1u << k;
        }
      }
    }
  }
  if (page == PG_SNAP) { /* the snapshots there are; the one waiting blinks */
    lit = 0;
    for (int i = 0; i < SNAPS; i++) {
      if (snap_req == i + 1 ? (millis() & 128) != 0 : snaps[i].x >> 7) {
        lit |= 1u << WHITE_KEY[i];
      }
    }
    for (int k = 0; k < KEY_COUNT; k++) { /* it rests */
      lit |= (uint32_t)(KEY_DO[k].what == KD_VAR && KEY_DO[k].n == 1 && EVERY[sa_every] && sa_pause) << k;
    }
  }
  if (live(page)) { /* what is on; what waits blinks */
    lit = 0;
    for (int k = 0; k < KEY_COUNT; k++) {
      int st = key_state(k);
      lit |= (uint32_t)(st == KS_WAITS ? (millis() & 128) != 0 : st == KS_ON) << k;
    }
  }
  if (page == PG_CYC) { /* the cycle's steps, the one picked blinks; which cycle */
    lit = 1u << CYC_KEY[cyc_sel];
    for (int i = 0; i < CYCN; i++) {
      lit |= (uint32_t)(i == cyc_col ? (millis() & 256) != 0 : i < cyc_len(cyc_sel)) << WHITE_KEY[i];
    }
  }
  if (page == PG_PAT && pat_pick) { /* where to */
    lit = 0;
    for (int c = 0; c < VCELLS; c++) {
      lit |= (uint32_t)(c != pat_cell()) << PAT_TO[c];
    }
  }
  if (page == PG_TOOLS) {
    lit = 0;
    for (int i = 0; i < TOOL_KEYS; i++) {
      lit |= (uint32_t)(i != cur_trk) << TOOL_KEY[i];
    }
  }
  if (page == PG_PAS && running && key_tr[cur_trk]) { /* where the keys have moved the part */
    int k = 60 + key_tr[cur_trk] - key_up() * 12 - KEY_FIRST_NOTE;
    lit |= k >= 0 && k < KEY_COUNT ? 1u << k : 0; /* (OCT since: none) */
  }
  if (page == PG_MKV) { /* the parts whose figure is on */
    lit = 0;
    for (int t = 0; t < TRACKS; t++) {
      lit |= (uint32_t)(tr[t].fig != 0) << MK_KEY[t];
    }
  }
  for (int k = 0; k < KEY_COUNT; k++) {
    led_key(k, lit >> k & 1);
  }
}
