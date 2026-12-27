#!/usr/bin/env python3
"""The factory memories of N 0.14 on: the songs' data, and their C table (../_to_delete/patch33.py puts it into main.c).
Memory 1 is C6, "HELL 6" (n-video/demos), the song of the video, from N 0.15 on; C2, 0.14's, is kept so that an untouched one is known.
From N 0.16 on a song can have AUTO (RANGE X, Y, which of EVERY, on), the middle of its box, and a TEMPO RANGE (LOW, HIGH from TEMPO, BY, EVERY);
was: the cycles it had up to 0.15, so that an untouched one is known.
2..8 are its family (fourths, Lydian, holes, tuplets), each with its own metre, tuplets, speed, sound and density, and easier to follow. All figures are our own.
  python3 tools/demos.py        checks the songs and prints how much of a memory each takes"""
SEQ, REV, PEND, RAND, URN, DRNK, SHUF = range(7)
R4, R8, R8T, R16, R16T, R32 = 10, 32, 53, 76, 96, 118  # TIME
T32, T31, T34, T43, T52, T54, T74, MIX = range(8)  # RATIO
ON = 31  # CHANCE / STAY 100 %
BEAT1, BEAT2, BAR1, BAR2, BAR4, BAR8 = range(6)  # EVERY, of AUTO and of WALK
BY_OFF, BY_X, BY_NX, BY_Y, BY_NY, WALK = range(6)  # TEMPO RANGE
BD, RS, SD, CP, MA, LT, CH, MT, CB, HT, OH, CY = range(36, 48)
LOT, REST = 5, 6  # a cycle's level by lot; ACC: a rest


def tu(r, c=ON):
  return r << 5 | c


def H(n, d):  # n steps, {step: note or chord}
  assert all(0 <= k < n for k in d), (n, d)
  return [d.get(i, 0) for i in range(n)]


def Z(n, at, notes):  # n steps, the notes at the places
  assert len(at) == len(notes), (at, notes)
  return H(n, dict(zip(at, notes)))


def cyc(dur=(0,), art=(4,), acc=(3,)):
  return [list(dur), list(art), list(acc)]


def rot(p, k):
  return p[k % len(p):] + p[:k % len(p)]


def up(p, n):
  return [tuple(x + n for x in s) if isinstance(s, tuple) else s + n if s else 0 for s in p]


def lyd(root):  # a Lydian scale by degrees: L(0) the root, L(7) an octave up
  s = (0, 2, 4, 6, 7, 9, 11)
  return lambda d: root + 12 * (d // 7) + s[d % 7]


def q(L, d, n=4):  # n notes in fourths of the scale from degree d
  return tuple(L(d + 3 * i) for i in range(n))


OFFS = "{S_OFF, 0, 64}"


def fm(index, ratio, decay, release, env, velo, attack=0, cut=118, width=70):
  return (f"{{E_FM, 0, {{{{{index}, {ratio}, {cut}, 0}}, {{{attack}, {decay}, 0, {release}}}, {{60, 0, 16, 0}}, {{16, {width}, 0, 0}}, "
          f"{{9, 16, 0, 0}}}}, {{{{S_ENV, D_TIMBRE, 64 + {env}}}, {{S_VELO, D_TIMBRE, 64 + {velo}}}, {OFFS}, {OFFS}}}}}")


PATCHES = dict(
  MARIMBA="{E_FM, 0, {{2, 75, 118, 0}, {0, 72, 0, 62}, {60, 0, 16, 0}, {16, 70, 0, 6}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 9}, {S_VELO, D_TIMBRE, 64 + 5}, %s, %s}}" % (OFFS, OFFS),
  RING="{E_FM, 0, {{2, 98, 112, 0}, {0, 98, 0, 94}, {60, 0, 16, 0}, {16, 110, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 8}, {S_VELO, D_TIMBRE, 64 + 4}, %s, %s}}" % (OFFS, OFFS),
  VIBES="{E_FM, 0, {{2, 98, 118, 0}, {0, 80, 0, 72}, {60, 0, 16, 0}, {16, 100, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 7}, {S_VELO, D_TIMBRE, 64 + 4}, %s, %s}}" % (OFFS, OFFS),
  WOOD=fm(3, 90, 62, 54, 12, 6),  # 5:1, very short: a block of wood
  METAL=fm(4, 70, 104, 104, 8, 6, width=110),  # 3.5:1, long: a gong's child
  GLOCK=fm(2, 60, 90, 88, 10, 6, width=90),  # 3:1
  PLUCK="{E_WAVE, 0, {{26, 10, 64, 34}, {0, 70, 0, 64}, {60, 0, 16, 44}, {16, 80, 0, 6}, {9, 16, 0, 0}}, {{S_VELO, D_CUTOFF, 64 + 22}, {S_ENV, D_TIMBRE, 64 + 24}, %s, %s}}" % (OFFS, OFFS),
  CLAV="{E_CHIP, 0, {{40, 26, 104, 0}, {0, 62, 0, 48}, {60, 0, 16, 20}, {16, 40, 0, 0}, {9, 16, 0, 0}}, {{S_VELO, D_CUTOFF, 64 + 20}, {S_ENV, D_COLOR, 64 + 20}, %s, %s}}" % (OFFS, OFFS),
  HARP="{E_ADD, 0, {{44, 24, 116, 0}, {0, 92, 0, 90}, {60, 0, 16, 0}, {16, 100, 0, 0}, {9, 16, 0, 0}}, {{S_ENV, D_TIMBRE, 64 + 22}, {S_VELO, D_TIMBRE, 64 + 14}, %s, %s}}" % (OFFS, OFFS),
  BRASS="{E_SUPER, 0, {{26, 60, 60, 16}, {6, 72, 30, 52}, {60, 0, 16, 46}, {16, 90, 0, 14}, {9, 16, 0, 0}}, {{S_VELO, D_CUTOFF, 64 + 26}, %s, %s, %s}}" % (OFFS, OFFS, OFFS))

# ---------------------------------------------------------------- HELL 2 (C2, as chosen; n-video/demos/demos.py): memory 1 of N 0.14
Q = {'a': (54, 59, 64, 69), 'b': (57, 62, 67, 72), 'c': (59, 64, 69, 74), 'd': (52, 57, 62, 67), 'e': (62, 67, 72, 78)}


def chords(n, d):
  return H(n, {k: Q[v] for k, v in d.items()})


TUT = [0, 3, 7, 8, 13]
C2 = dict(name="HELL 2", parts=[
    dict(snd="MARIMBA", level=114, order=SEQ, dens=112, rate=R16, cyc=cyc(acc=(4, 2, 3, 2, 6, 6, 4, 3, 6, 6, 6, 2, 4))),
    dict(snd="P_FMBASS", level=84, order=SEQ, dens=127, rate=R16, cyc=cyc(acc=(4, 3, 3))),
    dict(snd="RING", level=88, order=SEQ, dens=127, rate=R8T, cyc=cyc(acc=(4, 2, 3))),
    dict(snd="P_KIT", level=78, order=SEQ, dens=118, rate=R16, cyc=cyc(art=(2,), acc=(4, 2, 3, 2, 4)))],
  kit=(74, 48),
  ptrn=[
    [H(23, {0: 78, 1: 83, 2: 88, 6: 74, 7: 81, 13: 76, 14: 71, 15: 66, 20: 83}), H(19, {0: 36, 7: 43, 12: 42}),
     chords(13, {2: 'a', 9: 'b'}), H(17, {0: BD, 5: RS, 8: SD, 13: HT, 14: LT})],
    [Z(19, TUT, [78, 83, 76, 81, 90]), Z(19, TUT, [36, 42, 38, 43, 36]),
     chords(19, {0: 'a', 11: 'e'}), Z(19, TUT, [(BD, OH), SD, HT, MT, (BD, SD)])],
    [H(14, {0: 71, 2: 78, 4: 76, 11: 83}), H(14, {0: 36, 4: 43, 7: 36}), chords(21, {0: 'c', 12: 'a'}), H(14, {0: BD, 2: CH, 4: SD, 7: BD, 11: RS})],
    [H(31, {0: 66, 1: 71, 2: 76, 3: 81, 4: 86, 5: 90, 19: 88, 20: 83, 21: 78}), H(29, {6: 36, 17: 42, 18: 43}), chords(17, {4: 'e', 13: 'd'}),
     H(31, {6: (BD, OH), 14: RS, 19: HT, 20: MT, 21: LT, 22: SD})],
    [H(23, {4: 90, 11: 78, 18: 83}), H(17, {0: 36}), chords(23, {0: 'a', 14: 'b'}), H(21, {9: RS, 16: LT})],
    [H(15, {0: 81, 3: 76, 6: 83, 7: 78, 12: 88}), H(20, {0: 36, 5: 43, 10: 42, 18: 38}), chords(11, {0: 'c', 5: 'e'}), H(15, {0: BD, 3: HT, 5: SD, 9: LT, 10: SD, 12: CB})]],
  dens=[(112, 127, 127, 118), (127,) * 4, (76, 76, 127, 64), (127, 0, 90, 0), (0, 127, 0, 90), (44, 64, 64, 40)],
  order_=[(0,) * 4, (REV, 0, REV, 0), (PEND, REV, 0, 0), (SHUF, 0, SHUF, SHUF), (DRNK, DRNK, 0, 0), (RAND, 0, RAND, RAND)],
  trans=[(0, 0, 0, 0), (2, 2, 2, 0), (3, 3, 3, 0), (-4, -4, -4, 0), (6, 6, 6, 0), (7, 0, 7, 0)],
  mk=[(MIX, 12, 8), (T32, 0, 12), (T54, 0, 12), (T74, 0, 10)],
  tupl=[None, (0, 0, 0, 0), (tu(T54), tu(T32), 0, 0), (tu(T74), 0, tu(T54), 0), (tu(T43), tu(T52), 0, tu(T32, 12)), (tu(MIX), tu(MIX, 16), 0, tu(T54, 14))],
  cond=dict(X=[("DENS", 0, 63), ("DENS", 1, 40), ("DENS", 3, 63)], Y=[("ACC", 3, 20)], YT=[63, 40, 0, 30]),
  snaps=[dict(p=1), dict(p=5, tu=1), dict(p=2, d=1, tr=1, tu=1, flat=1), dict(p=4, tr=3, tu=2), dict(p=3, tr=2, tu=0), dict(p=6, tr=4, tu=5)],
  moves=[("PTRN", 2, "W_ROUTE", [0, 1, 3, 2, 4, 5]), ("TRANS", 2, "W_ROUTE", [0, 2, 0, 3, 1]), ("TUPL", 2, "W_ROUTE", [0, 1, 2, 0, 5])])

# ---------------------------------------------------------------- 1 HELL 6 (C6, as chosen 2026-12-24; n-video/demos/demos.py: the same data)
# x2: the memory goes at twice the TEMPO, so a bar is a second at 120: the tuplets of four beats (three, five, seven in a bar), always
# tune and drums together, and VAR's cells and SNAP each second. The video's script is made to it: patterns, cells, SNAP, X-Y stay as they are
QA, QC, QD = Q['a'], Q['c'], Q['d']
HOOK = {0: 76, 2: 81, 4: 83, 7: 78, 12: 76, 14: 81, 16: 78, 19: 74}
BEAT = {0: BD, 4: CH, 8: SD, 12: CH}
RUN = {0: 83, 3: 78, 5: 76, 8: 74, 10: 78, 11: 83, 13: 81, 14: 76, 16: 71, 17: 76, 18: 76, 20: 81, 21: 78, 22: 78, 23: 83,
       24: 90, 25: 90, 26: 83, 28: 86, 29: 78, 30: 81, 31: 74}
TOM = {71: LT, 74: MT, 76: MT, 78: LT, 81: HT, 83: SD, 86: MT, 90: SD}
H6 = dict(name="HELL 6", x2=1, auto=(48, 48, BEAT2, 0), range=(10, 10, BY_Y, BAR1), parts=[
    dict(snd="MARIMBA", level=114, order=SEQ, dens=127, rate=R8, cyc=cyc(acc=(4, 3, 4, 3))),
    dict(snd="P_FMBASS", level=84, order=SEQ, dens=127, rate=R8, cyc=cyc(acc=(4, 3))),
    dict(snd="RING", level=80, order=SEQ, dens=127, rate=R8, cyc=cyc(acc=(3, 2))),
    dict(snd="P_KIT", level=74, order=SEQ, dens=127, rate=R8, cyc=cyc(art=(2,), acc=(4, 2, 3, 2)))],
  kit=(74, 48),
  ptrn=[
    [H(24, HOOK), H(32, {0: 36, 6: 43, 16: 36, 22: 38}), H(20, {4: QA, 14: QD}), H(16, BEAT)],
    [H(32, {0: 76, 2: 81, 4: 83, 7: 78, 16: 76, 18: 81, 20: 78, 23: 74, 26: 71}), H(16, {0: 36, 7: 38}), H(32, {0: QA, 23: QD}), H(16, {0: (BD, OH), 4: CH, 7: BD, 12: SD})],
    [H(12, {0: 71, 2: 76, 4: 78, 7: 76}), H(16, {0: 36, 10: 43}), H(16, {4: QC, 14: QA}), H(16, BEAT)],
    [H(32, RUN), H(8, {0: 36, 4: 43}), H(16, {0: QA}), H(32, {k: TOM[n] if k else (BD, OH) for k, n in RUN.items()})],
    [H(24, {0: 76, 2: 81, 4: 83}), H(16, {0: 36}), H(16, {8: QA}), H(16, {0: CH, 8: CH})],
    [H(32, {0: 83, 2: 88, 4: 90, 7: 86, 10: 83, 12: 81, 14: 78, 16: 83, 19: 88, 21: 86, 22: 86, 24: 90, 27: 81, 30: 78}), H(16, {0: 36, 6: 43, 10: 38}),
     H(12, {0: QA, 6: QC}), H(16, {0: BD, 3: MT, 4: CH, 8: SD, 10: BD, 12: HT, 14: LT})]],
  dens=[(127,) * 4, (127, 127, 0, 127), (90, 90, 127, 90), (127, 127, 90, 0), (127, 0, 127, 0), (64, 80, 90, 80)],
  order_=[(0,) * 4, (REV, 0, REV, 0), (PEND, 0, 0, 0), (SHUF, 0, 0, 0), (DRNK, 0, DRNK, 0), (RAND, 0, RAND, 0)],
  trans=[(0, 0, 0, 0), (2, 2, 2, 0), (5, 5, 5, 0), (-2, -2, -2, 0), (3, 3, 3, 0), (7, 0, 7, 0)],
  mk=[(T32, 0, ON)] * 4,
  tupl=[None, (tu(T34), 0, 0, tu(T34)), (tu(T54), 0, 0, tu(T54)), (tu(T74), 0, 0, tu(T74)), (tu(T74), tu(T74), 0, tu(T74)), None],
  cond=dict(X=[("DENS", 1, 63), ("DENS", 2, 63), ("DENS", 3, 63)], Y=[("ACC", 0, 20), ("ACC", 3, 20)], YT=[0, 0, 0, 0]),
  snaps=[dict(p=1), dict(p=5), dict(p=2, tr=1), dict(p=4, tu=3), dict(p=3, tr=2), dict(p=6, tu=3)],
  moves=[("PTRN", 3, "W_ROUTE", [0, 1, 3, 5, 2, 4]), ("TRANS", 4, "W_ROUTE", [0, 2, 3]), ("TUPL", 1, "W_ROUTE", [0, 2, 3, 5, 1, 4])])

# ---------------------------------------------------------------- 2..8: "clearer" (2026-12-24): a steady beat, a short tune that stays through a..f, and
# ONE thing at a time that slides against it. Four bars a group; the key goes every eight
KEEP = dict(X=[("DENS", 0, 63), ("DENS", 1, 40), ("DENS", 2, 50), ("DENS", 3, 63)], Y=[("ACC", 3, 20)], YT=[63, 0, 0, 0])


def beat(n, d, hat=0, every=2):  # drums: d, and a hat on every so many steps
  o = dict(d)
  for k in range(0, n, every) if hat else ():
    o[k] = (*(o[k] if isinstance(o[k], tuple) else (o[k],)), hat) if k in o else hat
  return H(n, o)


# The big moment is small: TUNE AND DRUMS TOGETHER THROUGH THREE IN TWO BEATS, two bars and gone. TUPL's cell f (both parts 3:2 at 100 %, so they
# strike as one) comes for the last two bars of c and of f, as TUPL goes a cell every two bars and PTRN every four; 3 and 6, in triplets
# already, have it written out, in f alone. Y takes the tune into triplets, the drums stay
# ---- 2 TILES: a phase one can follow. Two instruments, one tune of a bar. a: together. b: the second's is a step short, so it slips a
# sixteenth every bar, over a beat that stays. c: together again, answering. A Lydian
A2, B2 = lyd(69), lyd(33)
AT2 = [0, 3, 6, 8, 11, 14]
TILE = Z(16, AT2, [A2(d) for d in (2, 5, 8, 7, 5, 4)])
# From 0.16 on cycles go over it: 1's rhythm stays, its ACC is three long and its ART four, so with the 16 steps it is round in 48; 2 has the
# phase in its DUR: five steps in the time of six, so it slides along under 1; its ART three long
M2 = dict(name="TILES", was=[cyc(acc=(4, 2, 2, 3, 2, 2, 3, 2) * 2), cyc(acc=(4, 2, 2, 3, 2, 2, 3, 2) * 2), None, None], parts=[
    dict(snd="PLUCK", level=118, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(4, 1, 2, 1), acc=(4, 1, 2))),
    dict(snd="WOOD", level=127, order=SEQ, dens=127, rate=R16, cyc=cyc(dur=(0, 0, 0, 0, 1), art=(4, 0, 1), acc=(3,))),
    dict(snd="P_FMBASS", level=98, order=SEQ, dens=127, rate=R16, cyc=cyc(acc=(4,))),
    dict(snd="P_KIT", level=74, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4, 1, 2, 1)))],
  kit=(70, 44),
  ptrn=[
    [TILE, TILE, H(16, {0: B2(0), 11: B2(4)}), beat(16, {0: BD, 8: BD, 12: RS})],
    [TILE, TILE[:15], H(16, {0: B2(0), 11: B2(4)}), beat(16, {0: BD, 4: RS, 8: BD, 12: RS})],
    [Z(16, [0, 3, 6], [A2(2), A2(5), A2(8)]), Z(16, [8, 11, 14], [A2(7), A2(5), A2(4)]), H(16, {0: B2(1), 11: B2(5)}), beat(16, {0: BD, 8: BD, 12: RS})],
    [TILE, TILE[:12], H(16, {0: B2(1), 6: B2(5), 11: B2(1)}), beat(16, {0: BD, 4: SD, 8: BD, 12: SD}, CH, 4)],
    [Z(16, [0, 6], [A2(9), A2(8)]), rot(TILE, 8), H(16, {0: B2(3)}), beat(16, {0: BD, 12: RS})],
    [TILE, up(TILE, -12), H(16, {0: B2(0), 4: B2(7), 8: B2(4), 12: B2(5)}), beat(16, {0: BD, 4: SD, 6: LT, 8: BD, 12: SD, 14: HT}, CH, 4)]],
  dens=[(127,) * 4, (127, 0, 127, 127), (70, 70, 127, 90), (0, 127, 127, 127), (127, 127, 0, 0), (40, 40, 80, 60)],
  order_=[(0,) * 4, (SEQ, REV, 0, 0), (REV, REV, 0, 0), (PEND, PEND, 0, 0), (SEQ, SHUF, 0, 0), (URN, URN, 0, 0)],
  trans=[(0, 0, 0, 0), (0, 12, 0, 0), (2, 2, 2, 0), (-3, -3, -3, 0), (5, 5, 5, 0), (12, 0, 0, 0)],
  mk=[(T32, 0, ON), (T32, 0, 8), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T32, 8), 0, 0, 0), (0, tu(T32, 8), 0, 0), (tu(T32, 14), 0, 0, 0), (0, tu(T32, 14), 0, 0), (tu(T32), 0, 0, tu(T32))],
  cond=KEEP,
  snaps=[dict(p=1), dict(p=2), dict(p=3, tr=2), dict(p=5), dict(p=4, tr=3, tu=3), dict(p=6, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TUPL", 2, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 2, 3])])

# ---- 3 LONG LIGHT: slow. A tune of two bars on bells, four chords in fourths a bar each, their roots under them. Slow triplets over a slow
# beat; in d the tune is three triplets shorter than its two bars. E flat Lydian
A3, C3, B3 = lyd(75), lyd(51), lyd(39)
TUNE3 = Z(24, [0, 3, 6, 12, 18], [A3(4), A3(7), A3(8), A3(6), A3(3)])
M3 = dict(name="LONG LIGHT", range=(24, 10, WALK, BAR2), parts=[
    dict(snd="METAL", level=100, order=SEQ, dens=127, rate=R8T, cyc=cyc(acc=(4, 2, 2, 3, 2, 2))),
    dict(snd="P_SUB", level=74, order=SEQ, dens=127, rate=R4, cyc=cyc(dur=(3,), acc=(3,))),
    dict(snd="P_PAD", level=84, order=SEQ, dens=127, rate=R4, cyc=cyc(dur=(3,), acc=(2,))),
    dict(snd="P_KIT", level=66, order=SEQ, dens=127, rate=R8T, cyc=cyc(art=(2,), acc=(3, 1, 2, 1)))],
  kit=(48, 96),
  ptrn=[
    [TUNE3, [B3(0), B3(4)], [q(C3, 1, 3), q(C3, 3)], H(24, {0: BD, 12: BD, 18: RS})],
    [TUNE3, [B3(0), B3(1), B3(5), B3(4)], [q(C3, 1, 3), q(C3, 2), q(C3, 3), q(C3, 5)], H(24, {0: BD, 6: RS, 12: BD, 18: RS})],
    [Z(24, [0, 3, 6, 12, 15, 18], [A3(4), A3(7), A3(8), A3(10), A3(9), A3(7)]), [B3(1), B3(5)], [q(C3, 2), q(C3, 3)], H(24, {0: BD, 6: RS, 12: BD, 18: RS, 21: LT})],
    [TUNE3[:21], [B3(0), B3(4)], [q(C3, 2), q(C3, 3)], H(24, {0: (BD, CY), 6: RS, 12: BD, 18: RS})],
    [Z(24, [0, 12], [A3(8), A3(7)]), [B3(3), 0], [q(C3, 6, 3), q(C3, 1, 3)], H(24, {0: CY, 12: BD})],
    [Z(24, [0, 3, 6, 12, 14, 16, 18], [A3(4), A3(7), A3(8), A3(11), A3(10), A3(8), A3(7)]), [B3(0), B3(1), B3(5), B3(4)], [q(C3, 1, 3), q(C3, 2), q(C3, 3), q(C3, 5)], H(24, {0: BD, 6: RS, 12: (BD, CY), 14: MT, 16: LT, 18: RS})]],
  dens=[(127,) * 4, (127, 127, 0, 0), (60, 127, 127, 0), (0, 127, 127, 127), (127, 0, 127, 0), (50, 127, 100, 70)],
  order_=[(0,) * 4, (REV, 0, 0, 0), (PEND, 0, 0, 0), (REV, REV, REV, 0), (SHUF, 0, 0, 0), (URN, 0, 0, 0)],
  trans=[(0, 0, 0, 0), (-3, -3, -3, 0), (2, 2, 2, 0), (5, 5, 5, 0), (-5, -5, -5, 0), (12, 0, 0, 0)],
  mk=[(T32, 0, ON), (T32, 0, 8), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T34), 0, 0, 0), (tu(T32, 14), 0, 0, 0), (tu(T32), 0, 0, 0), (tu(T54), 0, 0, 0), (tu(T32), 0, 0, tu(T32))],
  cond=dict(X=[("DENS", 0, 63), ("DENS", 3, 63), ("TIME", 0, 20)], Y=[("ACC", 0, 20)], YT=[63, 0, 0, 0]),
  snaps=[dict(p=1), dict(p=2), dict(p=3), dict(p=5, tr=1), dict(p=4, tr=2, tu=3), dict(p=6, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 1, 2])])

# ---- 4 FOUR CLOCKS: three against four, all the time. The kit keeps the four; the tune of six notes goes twice three to the bar and so comes
# round with it. Twice in 24 bars the kit goes with the tune. D flat Lydian
A4, C4, B4 = lyd(73), lyd(61), lyd(37)
TUNE4 = [A4(d) for d in (4, 7, 8, 6, 5, 3)]
# From 0.16 on each part has a cycle of its own length, 3 5 7 4: loud and long wander, the rhythm stays
M4 = dict(name="FOUR CLOCKS", was=[cyc(acc=(4, 3, 3)), cyc(art=(2,), acc=(4, 3)), cyc(acc=(3, 2)), None], parts=[
    dict(snd="GLOCK", level=104, order=SEQ, dens=127, rate=R4, cyc=cyc(acc=(4, 1, 2))),
    dict(snd="P_VABASS", level=90, order=SEQ, dens=127, rate=R8, cyc=cyc(art=(4, 0, 3, 1, 2), acc=(4, 1, 3, 2, 3))),
    dict(snd="PLUCK", level=127, order=SEQ, dens=127, rate=R8, cyc=cyc(acc=(4, 0, 3, 1, 4, 2, 0))),
    dict(snd="P_KIT", level=74, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4, 1, 2, 1)))],
  kit=(76, 42),
  ptrn=[
    [TUNE4, H(8, {0: B4(0), 5: B4(4)}), H(8, {2: q(C4, 1, 3), 6: q(C4, 2, 3)}), beat(16, {0: BD, 4: RS, 8: BD, 12: RS})],
    [TUNE4, H(8, {0: B4(1), 5: B4(5)}), H(8, {2: q(C4, 2, 3), 6: q(C4, 3, 3)}), beat(16, {0: BD, 4: SD, 8: BD, 12: SD}, CH, 4)],
    [TUNE4[:5], H(8, {0: B4(0), 5: B4(4)}), H(8, {2: q(C4, 1, 3), 6: q(C4, 2, 3)}), beat(16, {0: BD, 4: SD, 8: BD, 12: SD}, CH, 4)],
    [[A4(d) for d in (4, 7, 8, 11, 10, 8)], H(8, {0: B4(3), 4: B4(0)}), H(8, {0: q(C4, 5, 3), 4: q(C4, 6, 3)}), beat(16, {0: BD, 4: SD, 8: BD, 12: SD}, CH, 4)],
    [TUNE4[:3], H(8, {0: B4(0)}), H(8, {0: q(C4, 1, 3)}), beat(16, {0: BD, 12: RS})],
    [[A4(d) for d in (4, 7, 8, 11, 10, 7)], H(8, {0: B4(0), 2: B4(7), 4: B4(4), 6: B4(1)}), H(8, {0: q(C4, 1, 3), 3: q(C4, 2, 3), 6: q(C4, 3, 3)}), beat(16, {0: BD, 4: SD, 6: LT, 8: BD, 12: SD, 14: HT}, CH, 4)]],
  dens=[(127,) * 4, (127, 0, 0, 127), (127, 127, 0, 0), (0, 127, 127, 127), (70, 127, 70, 90), (40, 80, 40, 60)],
  order_=[(0,) * 4, (REV, 0, 0, 0), (PEND, 0, 0, 0), (SHUF, 0, 0, 0), (DRNK, 0, SHUF, 0), (URN, 0, URN, 0)],
  trans=[(0, 0, 0, 0), (-2, -2, -2, 0), (3, 3, 3, 0), (5, 5, 5, 0), (12, 0, 0, 0), (-12, 0, 0, 0)],
  mk=[(T32, ON, ON), (T32, 0, 0), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T32), 0, tu(T32, 8), 0), (tu(T34), 0, 0, 0), (tu(T32), 0, tu(T34), 0), (tu(T54), 0, 0, 0), (tu(T32), 0, 0, tu(T32))],
  cond=KEEP,
  snaps=[dict(p=1), dict(p=2), dict(p=5, tu=1), dict(p=3, tr=1), dict(p=4, tu=3), dict(p=6, tr=3, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TUPL", 2, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 1, 2])])

# ---- 5 SPARKS: call and answer in 1/32 runs, one bar round, over a plain beat. The rhythm is in the cycles (DUR, ACC), the pattern only the
# notes: as long as the rhythm in a, a note shorter in b, so the same rhythm says other notes. F sharp Lydian
A5, C5, B5 = lyd(66), lyd(54), lyd(30)
RUN5 = [A5(d) for d in (4, 5, 7, 8, 10, 8, 7, 5, 4, 4, 4, 4)]
ANS5 = [A5(d) for d in (4, 4, 4, 4, 8, 7, 5, 4, 3, 4, 4, 4)]
# From 0.16 on ART goes in five under the twelve: cut short, held, cut short
M5 = dict(name="SPARKS", was=[cyc(dur=(0, 0, 0, 0, 4, 0, 0, 4, 4, 4, 4, 0), art=(3,), acc=(3, 3, 3, 3, 4, 3, 3, 4, REST, REST, REST, REST)), None, None, None], parts=[
    dict(snd="CLAV", level=127, order=SEQ, dens=127, rate=R32, cyc=cyc(dur=(0, 0, 0, 0, 4, 0, 0, 4, 4, 4, 4, 0), art=(0, 4, 1, 4, 0), acc=(3, 3, 3, 3, 4, 3, 3, 4, REST, REST, REST, REST))),
    dict(snd="P_CHIPB", level=90, order=SEQ, dens=127, rate=R8, cyc=cyc(art=(2,), acc=(4,))),
    dict(snd="WOOD", level=127, order=SEQ, dens=127, rate=R32, cyc=cyc(dur=(4, 4, 4, 0, 0, 0, 0, 0, 0, 4, 4, 0), acc=(REST, REST, REST, REST, 4, 3, 3, 3, 4, REST, REST, REST))),
    dict(snd="P_KIT", level=80, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4, 1, 2, 1)))],
  kit=(86, 36),
  ptrn=[
    [RUN5, H(8, {0: B5(7), 3: B5(7), 6: B5(4)}), ANS5, beat(16, {0: BD, 4: RS, 6: BD, 12: RS})],
    [RUN5[:11], H(8, {0: B5(7), 3: B5(7), 6: B5(4)}), ANS5, beat(16, {0: BD, 4: SD, 6: BD, 12: SD}, CH, 4)],
    [up(RUN5, 12)[:4] + [A5(d) for d in (12, 10, 8, 7, 4, 4, 4, 4)], H(8, {0: B5(5), 3: B5(5), 6: B5(8)}), ANS5[:11], beat(16, {0: BD, 4: SD, 6: BD, 12: SD}, CH, 4)],
    [RUN5[:8], H(8, {0: B5(8), 3: B5(8), 6: B5(5)}), ANS5[4:9], beat(16, {0: BD, 4: SD, 6: BD, 10: BD, 12: SD}, CH, 4)],
    [[A5(11), 0, 0, 0, A5(8), 0, 0, 0, 0, 0, 0, 0], H(8, {0: B5(7)}), ANS5, beat(16, {0: BD, 12: RS})],
    [RUN5, H(8, {0: B5(7), 2: B5(4), 4: B5(7), 6: B5(8)}), RUN5, beat(16, {0: BD, 4: SD, 6: BD, 10: LT, 12: SD, 14: HT}, CH, 4)]],
  dens=[(127,) * 4, (127, 127, 0, 127), (0, 127, 127, 127), (127, 0, 127, 0), (80, 127, 80, 90), (40, 90, 40, 60)],
  order_=[(0,) * 4, (REV, 0, REV, 0), (PEND, 0, PEND, 0), (SHUF, 0, SHUF, 0), (0, 0, DRNK, 0), (URN, 0, URN, 0)],
  trans=[(0, 0, 0, 0), (0, 0, 12, 0), (2, 2, 2, 0), (-3, -3, -3, 0), (5, 5, 5, 0), (12, 0, 0, 0)],
  mk=[(T32, 0, ON), (T32, 0, 8), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T32, 8), 0, 0, 0), (0, 0, tu(T34), 0), (tu(T32, 14), 0, 0, 0), (0, 0, tu(T32, 12), 0), (tu(T32), 0, 0, tu(T32))],
  cond=dict(X=[("DENS", 0, 63), ("DENS", 1, 30), ("DENS", 2, 63), ("DENS", 3, 63)], Y=[("ACC", 3, 20)], YT=[63, 0, 63, 0]),
  snaps=[dict(p=1), dict(p=2), dict(p=5, d=1), dict(p=3, tr=2), dict(p=4, tr=3, tu=3), dict(p=6, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TUPL", 2, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 2, 3])])

# ---- 6 TWELVE EIGHT: it swings. The ride in 12, a walking bass, a tune of two bars on the vibes; in c the piano comes every 8 triplets
# over the 12 (three against two), in d the tune is two short. G Lydian
A6, C6, B6 = lyd(67), lyd(55), lyd(31)
RIDE = {0: CY, 3: CY, 5: CY, 6: CY, 9: CY, 11: CY}


def ride(d, n=12):  # the ride, and drums over it
  o = {k + b: v for b in range(0, n, 12) for k, v in RIDE.items()}
  for k, v in d.items():
    o[k] = (v, o[k]) if k in o else v
  return H(n, o)


TUNE6 = Z(24, [0, 2, 3, 8, 12, 15], [A6(4), A6(7), A6(8), A6(6), A6(5), A6(1)])
TUNE6F = Z(24, [0, 2, 3, 8, 12, 14, 16, 18], [A6(4), A6(7), A6(8), A6(6), A6(11), A6(10), A6(8), A6(7)])
WALK6 = Z(12, [0, 3, 6, 9], [B6(7), B6(8), B6(9), B6(11)])
M6 = dict(name="TWELVE EIGHT", auto=(36, 40, BAR1, 1), ctr=(-20, 14), parts=[
    dict(snd="VIBES", level=122, order=SEQ, dens=127, rate=R8T, cyc=cyc(acc=(4, 2, 3))),
    dict(snd="P_VABASS", level=94, order=SEQ, dens=127, rate=R8T, cyc=cyc(acc=(4, 2, 2))),
    dict(snd="P_EP", level=94, order=SEQ, dens=127, rate=R8T, cyc=cyc(art=(3,), acc=(2, 2, 3))),
    dict(snd="P_KIT", level=72, order=SEQ, dens=127, rate=R8T, cyc=cyc(art=(2,), acc=(3, 1, 1, 4, 1, 2)))],
  kit=(66, 52),
  ptrn=[
    [TUNE6, Z(12, [0, 6], [B6(7), B6(4)]), H(12, {5: q(C6, 1, 3)}), ride({0: BD})],
    [TUNE6, WALK6, H(12, {5: q(C6, 1, 3), 11: q(C6, 2)}), ride({0: BD, 8: RS})],
    [TUNE6, WALK6, H(8, {0: q(C6, 1, 3), 4: q(C6, 2, 3)}), ride({0: BD, 3: SD, 9: SD})],
    [TUNE6[:22], Z(12, [0, 3, 6, 9], [B6(8), B6(9), B6(11), B6(5)]), H(12, {5: q(C6, 2), 11: q(C6, 3)}), ride({0: BD, 8: LT, 9: SD})],
    [Z(24, [0, 12], [A6(8), A6(5)]), Z(12, [0], [B6(4)]), H(24, {5: q(C6, 3)}), H(12, {3: CH, 9: CH})],
    [TUNE6F, Z(12, [0, 3, 6, 9], [B6(7), B6(8), B6(9), B6(11)]), H(12, {0: q(C6, 1, 3), 6: q(C6, 2, 3)}), H(24, {0: (BD, CY), 3: CY, 5: CY, 6: CY, 9: (SD, CY), 11: CY, 12: (BD, CY), 14: HT, 16: MT, 18: (SD, CY), 21: CY, 23: CY})]],
  dens=[(127,) * 4, (0, 127, 127, 127), (127, 127, 0, 0), (127, 127, 0, 127), (127, 0, 127, 0), (50, 127, 50, 110)],
  order_=[(0,) * 4, (REV, 0, 0, 0), (PEND, 0, 0, 0), (SHUF, 0, SHUF, 0), (0, DRNK, 0, 0), (URN, PEND, URN, 0)],
  trans=[(0, 0, 0, 0), (3, 3, 3, 0), (-2, -2, -2, 0), (5, 5, 5, 0), (-5, -5, -5, 0), (12, 0, 0, 0)],
  mk=[(T32, 0, ON), (T32, 0, 8), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T43), 0, 0, 0), (0, 0, tu(T34), 0), (tu(T32), 0, 0, 0), (tu(T54), 0, 0, 0), (tu(T32), 0, 0, tu(T32))],
  cond=KEEP,
  snaps=[dict(p=1), dict(p=2), dict(p=5), dict(p=3, tr=1), dict(p=4, tr=2, tu=3), dict(p=6, tr=1, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 1, 2])])

# ---- 7 OPEN DOORS: all together and then nothing. One rhythm for the whole band in parallel fourths, the kit goes on under the holes; b hands the
# answer to the bass, and twice in 24 bars all go through 3:2 as one. F Lydian, brass
A7, C7, B7 = lyd(65), lyd(53), lyd(29)
D7 = [0, 3, 6]
F7 = [0, 3, 6, 8, 11, 14]


def stab(n, at, ds, k=4):  # the chords, their tops the tune
  return H(n, {a: q(C7, d, k) for a, d in zip(at, ds)})


def top(n, at, ds):
  return Z(n, at, [q(C7, d)[3] + 12 if q(C7, d)[3] < 74 else q(C7, d)[3] for d in ds])


M7 = dict(name="OPEN DOORS", auto=(44, 24, BAR1, 1), ctr=(-12, 0), range=(20, 20, BY_X, BAR1), parts=[
    dict(snd="BRASS", level=122, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4,))),
    dict(snd="P_FMBASS", level=88, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(3,), acc=(4,))),
    dict(snd="P_EP", level=88, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4,))),
    dict(snd="P_KIT", level=78, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4, 2, 3, 2)))],
  kit=(60, 56),
  ptrn=[
    [top(16, D7, (2, 3, 5)), Z(16, D7, [B7(7), B7(8), B7(4)]), stab(16, D7, (2, 3, 5)), beat(16, {0: BD, 3: BD, 6: (SD, OH), 12: RS})],
    [top(16, D7, (2, 3, 5)), Z(16, D7 + [10, 12, 14], [B7(7), B7(8), B7(4), B7(4), B7(5), B7(6)]), stab(16, D7, (2, 3, 5)), beat(16, {0: BD, 3: BD, 6: (SD, OH), 10: BD, 12: SD})],
    [top(32, D7 + [16, 19, 22, 24], (2, 3, 5, 2, 3, 6, 5)), Z(16, D7, [B7(8), B7(9), B7(5)]), stab(16, D7, (2, 3, 5), 3), beat(16, {0: BD, 4: SD, 6: BD, 12: SD}, CH, 2)],
    [top(16, D7, (2, 3, 5)), Z(16, D7, [B7(7), B7(8), B7(4)]), stab(16, D7, (2, 3, 5), 3), beat(16, {0: BD, 3: BD, 6: (SD, OH), 12: SD})],
    [top(16, [6], (5,)), H(16, {0: B7(7)}), stab(16, [0], (2,)), beat(16, {0: BD, 12: RS})],
    [top(16, F7, (2, 3, 5, 6, 5, 3)), Z(16, F7, [B7(7), B7(8), B7(4), B7(5), B7(4), B7(6)]), stab(16, F7, (2, 3, 5, 6, 5, 3), 3), beat(16, {0: BD, 4: SD, 8: BD, 11: LT, 12: SD, 14: HT}, CH, 2)]],
  dens=[(127,) * 4, (0, 127, 0, 127), (127, 0, 127, 0), (0, 127, 127, 127), (127, 127, 0, 127), (70, 90, 70, 100)],
  order_=[(0,) * 4, (REV, REV, REV, 0), (REV, 0, 0, 0), (0, 0, REV, 0), (PEND, 0, PEND, 0), (SHUF, 0, SHUF, 0)],
  trans=[(0, 0, 0, 0), (2, 2, 2, 0), (-3, -3, -3, 0), (4, 4, 4, 0), (5, 5, 5, 0), (12, 0, 0, 0)],
  mk=[(T32, 0, ON), (T32, 0, 8), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T32, 8), 0, 0, 0), (0, 0, tu(T34), 0), (tu(T32, 14), 0, 0, 0), (0, 0, tu(T32, 12), 0), (tu(T32), 0, tu(T32), tu(T32))],
  cond=KEEP,
  snaps=[dict(p=1), dict(p=2), dict(p=5), dict(p=3, tr=1), dict(p=4, tr=2, tu=3), dict(p=6, tr=3, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TUPL", 2, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 1, 3])])

# ---- 8 WALKER: the band holds, one walks. Two chords, a bass of a bar and a plain beat; over them the harp goes a step up or down its ladder by
# lot, longer or shorter by lot: a solo that is never the same, on ground that is. B flat Lydian
A8, C8, B8 = lyd(70), lyd(58), lyd(34)
LAD = (0, 1, 2, 4, 5, 7, 8, 9, 11)
M8 = dict(name="WALKER", auto=(36, 28, BEAT2, 1), ctr=(-16, 0), range=(14, 14, WALK, BAR1), parts=[
    dict(snd="HARP", level=114, order=DRNK, dens=127, rate=R8, cyc=cyc(dur=(0, 0, 1, 0, 0, 2), acc=(4, 2, 3, 3, LOT))),
    dict(snd="P_SUB", level=84, order=SEQ, dens=127, rate=R8, cyc=cyc(art=(3,), acc=(4, 3))),
    dict(snd="P_ORGAN", level=88, order=SEQ, dens=127, rate=R4, cyc=cyc(dur=(3,), art=(4,), acc=(2,))),
    dict(snd="P_KIT", level=70, order=SEQ, dens=127, rate=R16, cyc=cyc(art=(2,), acc=(4, 1, 2, 1)))],
  kit=(72, 58),
  ptrn=[
    [[A8(d) for d in LAD[:7]], H(8, {0: B8(7), 5: B8(4)}), [q(C8, 1, 3), q(C8, 2, 3)], beat(16, {0: BD, 4: RS, 8: BD, 12: RS})],
    [[A8(d) for d in LAD], H(8, {0: B8(7), 3: B8(7), 5: B8(4)}), [q(C8, 1, 3), q(C8, 2, 3)], beat(16, {0: BD, 4: SD, 8: BD, 12: SD}, CH, 4)],
    [[A8(d) for d in LAD[:5]], H(8, {0: B8(5), 5: B8(8)}), [q(C8, 3, 3), q(C8, 2, 3)], beat(16, {0: BD, 4: SD, 7: BD, 8: BD, 12: SD}, CH, 4)],
    [[A8(d) for d in LAD[2:]], H(8, {0: B8(8), 4: B8(5)}), [q(C8, 2, 3), q(C8, 3, 3), q(C8, 5, 3), q(C8, 3, 3)], beat(16, {0: BD, 4: SD, 10: BD, 12: SD, 15: LT}, CH, 4)],
    [[A8(8), A8(11), A8(7)], H(8, {0: B8(7)}), [q(C8, 1, 3)], beat(16, {0: BD, 12: RS})],
    [[A8(d) for d in LAD + (12,)], H(8, {0: B8(7), 2: B8(8), 4: B8(11), 6: B8(4)}), [q(C8, 1, 3), q(C8, 2, 3), q(C8, 3, 3), q(C8, 5, 3)], beat(16, {0: BD, 4: SD, 8: BD, 10: LT, 12: SD, 14: HT}, CH, 4)]],
  dens=[(127, 127, 127, 127), (127, 127, 0, 0), (60, 127, 127, 90), (127, 0, 127, 0), (0, 127, 127, 127), (127, 127, 60, 127)],
  order_=[(DRNK, 0, 0, 0), (SEQ, 0, 0, 0), (PEND, 0, 0, 0), (URN, 0, 0, 0), (RAND, 0, 0, 0), (SHUF, 0, SHUF, 0)],
  trans=[(0, 0, 0, 0), (-2, -2, -2, 0), (3, 3, 3, 0), (5, 5, 5, 0), (-5, -5, -5, 0), (12, 0, 0, 0)],
  mk=[(T32, 0, ON), (T32, 0, 8), (T32, 0, ON), (T32, 0, ON)],
  tupl=[None, (tu(T32, 8), 0, 0, 0), (0, 0, tu(T34), 0), (tu(T32, 14), 0, 0, 0), (0, 0, tu(T32, 12), 0), (tu(T32), 0, 0, tu(T32))],
  cond=dict(X=[("DENS", 0, 63), ("DENS", 1, 30), ("DENS", 3, 63)], Y=[("ACC", 0, 20), ("ACC", 3, 20)], YT=[63, 0, 0, 0]),
  snaps=[dict(p=1), dict(p=2), dict(p=5, d=1), dict(p=3, tr=1), dict(p=4, tr=2, tu=3), dict(p=6, tr=2, tu=5)],
  moves=[("PTRN", 3, "W_SEQ", []), ("TUPL", 2, "W_SEQ", []), ("TRANS", 4, "W_ROUTE", [0, 1, 2])])

SONGS = [H6, M2, M3, M4, M5, M6, M7, M8, C2]  # memories 1..8, and N 0.14's 1
VN = dict(DENS=0, TRANS=1, ACC=2, ART=3, TIME=4)
RN = dict(DENS="R_DENS", ORDER="R_ORDER", TRANS="R_TRANS", TUPL="R_TUPL", PTRN="R_PTRN")


def oval(o):
  return 127 if o == SHUF else o * 22 + 10


def ca(v):
  return "{" + ", ".join(ca(x) if isinstance(x, (list, tuple)) else str(x) for x in v) + "}"


def packed(D):  # as pats_pack() has them: a byte a note, bit 7: another of the same step follows; a rest 0
  o = []
  for g in D["ptrn"]:
    for p in g:
      for s in p:
        s = s if isinstance(s, tuple) else (s,)
        o += [x | 128 for x in s[:-1]] + [s[-1]]
  return o


def check(D):
  n = packed(D)
  name = D["name"]
  assert len(n) <= 516, (name, len(n))
  assert len(D["ptrn"]) == 6 and all(len(g) == 4 for g in D["ptrn"]), name
  for g in D["ptrn"]:
    for t, p in enumerate(g):
      assert 1 <= len(p) <= 32 and any(p), (name, t, p)
      for s in p:
        for x in s if isinstance(s, tuple) else (s,):
          assert not x or (36 <= x < 48 if t == 3 else 24 <= x < 108), (name, t, x)
        assert not isinstance(s, tuple) or 2 <= len(s) <= 4
  for p in D["parts"]:
    assert all(1 <= len(c) <= 16 for c in p["cyc"]) and all(0 <= x <= (6 if k == 2 else 5) for k, c in enumerate(p["cyc"]) for x in c), name
  for r, e, w, c in D["moves"]:
    assert 0 <= e <= 4, (name, r, "EVERY is OFF 1 2 4 8 bars: 0..4")
    assert len(c) == len(set(c)) or D is C2, (name, r, "a cell twice on a route: it would never get past the first")
  assert all(-24 <= x <= 24 for c in D["trans"] for x in c)
  (rx, ry, _, _), (cx, cy) = D.get("auto", (32, 32, 0, 0)), D.get("ctr", (0, 0))
  assert abs(cx) + rx <= 63 and abs(cy) + ry <= 63, (name, "the box is off the field")
  assert len(D["snaps"]) == 6
  pcs = {x % 12 for g in D["ptrn"] for p in g[:3] for s in p for x in (s if isinstance(s, tuple) else (s,)) if x}
  assert D in (C2, H6) or any((r + 6) % 12 in pcs and pcs <= {(r + x) % 12 for x in (0, 2, 4, 6, 7, 9, 11)} for r in pcs), (name, sorted(pcs), "one Lydian scale, with its fourth")
  return len(n)


def table():
  o = []
  for i, D in enumerate(SONGS):
    check(D)
    P = D["parts"]
    n = packed(D)
    base = [r << 5 | c for r, c, _ in D["mk"]]
    cells = [D["dens"], D["order_"], [tuple(x + 64 for x in c) for c in D["trans"]], [base if c is None else c for c in D["tupl"]]]
    cond = [[[64, 64] for _ in range(5)] for _ in range(4)]
    for ax, k in ((0, "X"), (1, "Y")):
      for nme, t, a in D["cond"][k]:
        cond[t][VN[nme]][ax] = 64 + a
    snd = [f"P_MORE + {list(PATCHES).index(p['snd'])}" if p["snd"] in PATCHES else p["snd"] for p in P]
    o.append(f"    /* {i + 1} {D['name']} */\n    {{" + ",\n     ".join([
        ca(n), ca([[len(p) for p in g] for g in D["ptrn"]]), ca([p["cyc"] for p in P]), ca([[len(c) for c in p["cyc"]] for p in P]),
        ca(snd), ca([oval(p["order"]) for p in P]), ca([p["dens"] for p in P]), ca([p["rate"] for p in P]), ca([p["level"] for p in P]), ca(D["kit"]),
        ca(D["mk"]), ca(cells), ca(cond), ca([64 + y for y in D["cond"]["YT"]]),
        ca([[s["p"], s.get("d", 0), s.get("tr", 0), s.get("tu", 0), s.get("flat", 0)] for s in D["snaps"]]),
        ca([[RN[r], e, w, len(c)] + (c + [0] * 6)[:6] for r, e, w, c in D["moves"]]), str(len(D["moves"])), str(D.get("x2", 0)),
        ca(D.get("auto", (32, 32, BAR1, 0))), ca(D.get("ctr", (0, 0))), ca(D.get("range", (10, 10, BY_OFF, BAR1)))]) + "}")
  return ",\n".join(o)


def was():  # {memory, part, the cycles, their lengths}: where they are others now
  o = []
  for i, D in enumerate(SONGS):
    for t, c in enumerate(D.get("was") or ()):
      if c:
        assert c != D["parts"][t]["cyc"]
        o.append(f"    {{{i}, {t}, {ca(c)}, {ca([len(x) for x in c])}}}")
  return o


if __name__ == "__main__":
  for D in SONGS:
    print(D["name"], check(D), "of 516")
