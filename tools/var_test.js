// VAR: the rows and their cells (here by one number each: D + 0..5 DENS a..f, O ORDER, T TRANS, U TUPL), the routes, moves by themselves, TAKE, a snapshot over it, the memory.
//   node var_test.js firmware.wasm
const { bootCH: boot, ons, B, E, ROW, CELL, K: DO } = require("./panel.js");
const F = process.argv[2], BAR = 88200; // 120 BPM
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const L = "abcdef", D = 0, O = 6, T = 12, U = 18, NEXT = 24, PAUSE = 25, LOT = 26;
const RK = ["DENS", "ORDER", "TRANS", "TUPL"].map((r) => ROW[r]), LIST = [ROW.PTRN, ...RK], C = (k) => CELL[k % 6];
// a panel on VAR: keys() takes the numbers above (the row's key, then the cell's; on, pause, by lot of all rows); KNOB1-4 are VAR MOVES' (ROW WAY EVERY; KNOB4 with SEL: TAKE)
const open = (s) => { const z = boot(F, s), keys = z.keys, turn = z.turn; z.raw = keys; z.r = 1; z.tap(B.HOME);
  z.keys = (...ks) => { for (const k of ks) if (!z.isVar()) keys(k); else if (k < 24) { keys(RK[Math.floor(k / 6)]); keys(C(k)); } else z.shift(() => keys([DO.ON, DO.PAUSE, DO.LOT][k - 24])); };
  z.moves = (f) => { keys(LIST[z.r]); z.rawtap(B.HOME); f(); z.sbtn(B.HOME); };
  z.turn = (e, n) => { if (e < 2 || !z.isVar()) return turn(e, n); if (e === E.K1) return void (z.r = Math.max(0, Math.min(4, z.r + n))); z.moves(() => (e === E.K4 ? z.shift(() => turn(e, n)) : turn(e, n))); };
  return z; };
const leds = (z) => { let A = 0, Y = 0; for (let r = 0; r < 4; r++) { z.raw(RK[r]); let all = ~0, any = 0; for (let i = 0; i < 7; i++) { z.render(1000); const l = z.leds(); all &= l; any |= l; } for (let c = 0; c < 6; c++) { A |= (all >>> CELL[c] & 1) << (r * 6 + c); Y |= (any >>> CELL[c] & 1) << (r * 6 + c); } if (r === 0) A |= (all >>> DO.PAUSE & 1) << PAUSE; } return [A >>> 0, Y >>> 0]; };
const one = (z, r) => { z.raw(RK[r]); let a = ~0, y = 0; for (let i = 0; i < 7; i++) { z.render(1000); a &= z.leds(); y |= z.leds(); } const s = (m) => L[CELL.findIndex((k) => m >>> k & 1)] || "-"; return s(a) + s(y & ~a); }; // a row alone (quicker): the cell on, the one waiting
const row = (m, r) => { let s = ""; for (let c = 0; c < 6; c++) if (m >>> (r * 6 + c) & 1) s += L[c]; return s || "-"; };
const tupl = (z, k) => z.keys(U + k);
const four = (z, f) => { const [a, y] = leds(z); return [0, 1, 2, 3].map((r) => row(f(a, y), r)).join(" "); };
const cur3 = (z) => { const [a] = leds(z); return [0, 1, 2].map((r) => row(a, r)).join(" "); }, wait3 = (z) => { const [a, y] = leds(z); return [0, 1, 2].map((r) => row(y & ~a, r)).join(" "); }; // (without TUPL)
const cur = (z) => four(z, (a) => a), wait = (z) => four(z, (a, y) => y & ~a);
const hold = (z, first, ms, ...more) => { z.raw(RK[Math.floor(first / 6)]); first = C(first); more = more.map(C); z.X.web_keys(1 << first); z.render(ms * 44.1); for (const k of more) { z.X.web_keys(1 << first | 1 << k); z.render(1600); z.X.web_keys(1 << first); z.render(1600); } z.X.web_keys(0); z.render(1600); };
const steps = (z, n, k = NEXT) => { let s = ""; for (let i = 0; i < n; i++) { z.keys(k); s += cur(z).replace(/ /g, "") + " "; } return s.trim(); };
const val = (z) => { let v; const f = () => (v = z.px(0, 178, 240, 54).join()); if (z.isVar && z.isVar()) z.moves(f); else f(); return v; }; // the knobs' area
{ // stopped: at once; what the parts have
  const z = open(); check(cur(z) === "a a a a", "a memory opens on its a cells: " + cur(z));
  z.keys(D + 1); check(cur(z) === "b a a a", "a key: that cell, at once when stopped");
  z.keys(O + 2, T + 5); check(cur(z) === "b c f a", "two rows' keys together: both");
  check(steps(z, 2) === "cdab debc", "on: every row its next (and round after f)");
  z.keys(LOT); const c = cur(z).replace(/ /g, ""); check([..."debc"].every((x, i) => x !== c[i]) && !c.includes("-"), `by lot: every row another cell (${c})`);
  z.keys(D); z.keys(O); z.keys(T); tupl(z, 0);
  z.tap(B.HOME); const h = val(z); z.tap(B.HOME); z.keys(D + 1); z.tap(B.HOME); check(val(z) !== h, "HOME's DENSITY is the cell's");
  z.tap(B.HOME); z.keys(D); z.tap(B.HOME); check(val(z) === h, "a again: as it was");
  check((z.leds() >>> 0) === 0, "HOME's lights are HOME's");
}
{ // SEL + key keeps what is on; saved with the memory; no "modified" for a move
  const z = open(), star = () => z.px(216, 9, 24, 14).join(), s0 = star();
  z.keys(D + 2); z.keys(D); check(star() === s0, "a move is not an edit");
  z.tap(B.HOME); z.turn(E.K2, -9); z.turn(E.K3, 40); z.tap(B.HOME); check(cur(z) === "a a a a", "HOME's knobs turned: still a's cell");
  const off = z.px(51, 52, 24, 28).filter((v) => v >> 11 === 31 && (v & 31) === 0 && (v >> 5 & 63) === 47).length; check(off > 100, "with the mark that it is off it");
  z.shift(() => { z.keys(D + 4); z.keys(T + 4); }); check(cur(z) === "e a e a" && star() !== s0, "SEL + key: kept there, and on it");
  z.tap(B.HOME); const h = val(z); z.tap(B.HOME); z.keys(D, T); z.keys(D + 4, T + 4); z.tap(B.HOME); check(val(z) === h, "called back: the same numbers");
  z.tap(B.HOME); z.turn(E.K2, 2); z.turn(E.K3, 3); z.turn(E.K4, -1); hold(z, O, 400, O + 3, O + 1); const k = val(z);
  const s = z.save(), y = open(s); check(cur(y) === "e a e a", "saved: the cells"); y.keys(O); check(steps(y, 3).split(" ").map((x) => x[1]).join("") === "dba", "saved: the route");
  check(s.length <= 12276, `the store ${s.length} of 12276 bytes`);
  y.turn(E.K1, 1); y.turn(E.K1, -1); y.tap(B.HOME); y.tap(B.HOME); y.keys(O); check(val(y) === k, "saved: WAY, EVERY, TAKE");
  const w = z.X.web_midi_in(0xc0, 1, 0); z.render(8820); check(cur(z) === "a a a a", "another memory: its own cells");
}
{ // routes and ways
  const z = open(); hold(z, D + 1, 400, D + 2, D + 4); z.keys(D + 1);
  check(steps(z, 4).split(" ").map((x) => x[0]).join("") === "cebc", "b held, c, e: the route b c e");
  z.keys(D + 5); check(steps(z, 2).split(" ").map((x) => x[0]).join("") === "bc", "a cell off the route: then its head");
  hold(z, D, 100, D + 3); check(cur(z)[0] === "d", "a quick second key: only a call"); check(steps(z, 1)[0] === "b", "and the route is still there");
  z.turn(E.K2, -3); z.keys(D + 1); check(steps(z, 1)[0] === "c" && (z.keys(D + 5), steps(z, 1)[0]) === "a", "WAY SEQ: in order again");
  z.turn(E.K2, 1); z.keys(D + 3); check(steps(z, 5).split(" ").map((x) => x[0]).join("") === "efedc", "WAY PEND: there and back");
  z.turn(E.K2, 1); hold(z, D, 400, D, D + 2, D + 2, D + 3); z.keys(D); check(steps(z, 3).split(" ").map((x) => x[0]).join("") === "cda", "a cell once in a route");
  z.turn(E.K1, 1); z.turn(E.K2, 2); z.keys(O); check(steps(z, 1)[1] === "b", "ROUTE where there is none: in order");
}
const play = (z, f) => { z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(16); const t0 = z.now(); z.X.web_buttons(0); f(t0); };
const till = (z, t) => z.render(t - z.now());
{ // TAKE: BAR BEAT NOW. The notes of CH1 against those of a run left alone: an octave up from then on
  const run = (turn, at) => { const z = open(); z.turn(E.K4, -2); z.turn(E.K4, turn); let r; play(z, (t0) => { till(z, t0 + at); z.keys(T + 1); till(z, t0 + 3 * BAR); r = [t0, ons(z.out, 0)]; }); return r; };
  const z = open(); let base; play(z, (t0) => { z.render(3 * BAR); base = ons(z.out, 0).map((m) => [m[0] - t0, m[2]]); });
  for (const [turn, name, want] of [[2, "BAR", BAR], [1, "BEAT", BAR / 2], [0, "NOW", 0.4 * BAR]]) {
    const [t0, o] = run(turn, 0.4 * BAR), first = o.findIndex((m, i) => base[i] && m[2] === base[i][1] + 12), after = o.slice(first).every((m, i) => !base[first + i] || m[2] === base[first + i][1] + 12);
    const t = o[first][0] - t0, prev = o[first - 1][0] - t0; check(after && t >= want - 200 && prev < want + 5000, `TAKE ${name}: from ${(t / BAR).toFixed(3)} bars, the note before at ${(prev / BAR).toFixed(3)}`);
  }
}
{ // waiting: another, and not after all
  const z = open(); play(z, (t0) => { till(z, t0 + 4000); z.keys(D + 1); check(one(z, 0) === "ab", "a key while playing: it waits for the bar");
    z.keys(D + 3); check(one(z, 0) === "ad", "another of the row instead"); z.keys(D + 3); check(one(z, 0) === "a-", "the same again: not after all");
    tupl(z, 1); z.keys(NEXT); till(z, t0 + BAR + 6000); check(cur(z) === "b b b c", `on, from where it waits: ${cur(z)}`); });
}
{ // by themselves
  const z = open(); z.turn(E.K3, 1); z.turn(E.K1, 2); z.turn(E.K3, 2); // DENS each bar, TRANS each 2
  const at = [], z2 = z; play(z, (t0) => { for (let b = 0; b < 5; b++) { till(z, t0 + b * BAR + 9000); at.push(cur3(z).replace(/ /g, "")); }
    check(at.join(" ") === "aaa baa cab dab eac", `DENS each bar, TRANS each 2: ${at.join(" ")}`);
    z.keys(PAUSE); till(z, t0 + 7 * BAR + 9000); const m7 = leds(z)[0]; check([0, 1, 2].map((r) => row(m7, r)).join(" ") === "e a c" && (m7 >>> PAUSE & 1), "paused: they stay, its light on");
    z.keys(D + 1); till(z, t0 + 8 * BAR + 9000); check(cur3(z) === "b a c", "paused: a key still moves"); till(z, t0 + 9 * BAR + 9000); check(cur3(z) === "b a c", "and it is still paused");
    z.keys(PAUSE); till(z, t0 + 10 * BAR + 9000); check(cur3(z)[0] === "c", "on again");
    // a move by hand counts anew: TRANS moves two bars after it
    z.keys(T); till(z, t0 + 11 * BAR + 9000); const c0 = cur3(z)[4]; till(z, t0 + 12 * BAR + 9000); const c1 = cur3(z)[4]; till(z, t0 + 13 * BAR + 9000); check(c0 === "a" && c1 === "a" && cur3(z)[4] === "b", "a move by hand: the time counts anew");
  });
}
{ // a snapshot wins
  const z = open(); z.turn(E.K3, 1); z.go("SNAP"); let c;
  play(z, (t0) => { till(z, t0 + 3000); z.keys(2); z.tap(B.HOME); z.tap(B.HOME); z.keys(D + 4); tupl(z, 5); till(z, t0 + BAR + 9000); c = cur(z); // snapshot 2, VAR e and f, the same bar
    z.tap(B.HOME); const got = val(z); const y = boot(F); y.go("SNAP"); y.keys(2); y.tap(B.HOME); check(got === val(y), "the same bar: the snapshot's numbers");
    z.tap(B.HOME); check((leds(z)[0] >>> PAUSE & 1) === 1, "and VAR is paused"); const s = cur(z); till(z, t0 + 4 * BAR); check(cur(z) === s && wait(z) === "- - - -", "nothing more comes in"); });
}
{ // a figure, and TUPL: b (none) is as TUPLET's CHANCE 0
  const log = (z) => { z.out.length = 0; z.tap(B.PLAY); z.render(6 * BAR); z.tap(B.PLAY); const o = ons(z.out, 0); return o.map((m) => [Math.round((m[0] - o[0][0]) / 64), m[2], m[3]].join()).join(" "); }; // (from its first note)
  const a = open(); tupl(a, 1); const b = boot(F); b.go("TUPL"); b.turn(E.K3, -40); const x = log(a);
  check(x === log(b), "TUPL b: CH1 as with CHANCE 0"); tupl(a, 5); check(log(a) !== x, "TUPL f: figures"); tupl(a, 0); const c = open(); check(log(a) === log(c), "TUPL a: as it began");
}
{ // no keys as notes, no REC; a dialog; the factory again; the lot is the same after each start
  const z = open(); z.out.length = 0; z.keys(D + 3); z.keys(O + 2); check(!z.out.length, "the keys play no notes here");
  z.tap(B.SAVE); z.keys(D + 5); check((z.tap(B.SEL), cur(z)) === "d c a a", "under a dialog they do nothing");
  z.shift(() => z.keys(D)); z.turn(E.K2, 3); z.turn(E.K3, 1); z.sbtn(B.SAVE); z.tap(B.SAVE); z.render(66150); check(cur(z) === "a a a a", "the factory's memory: its cells");
  z.turn(E.K2, 3); z.turn(E.K3, -9); z.turn(E.K3, 1); const go = () => { let s = ""; play(z, (t0) => { for (let b = 1; b < 6; b++) { till(z, t0 + b * BAR / 2 + 9000); s += cur3(z)[0]; } }); z.tap(B.PLAY); z.keys(D); return s; }; // (the factory's memory 1 is x2: a bar a second)
  const s = go(); check(s === go() && new Set(s).size > 2 && !/(.)\1/.test(s), `WAY RAND: ${s}, the same after each start`);
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
