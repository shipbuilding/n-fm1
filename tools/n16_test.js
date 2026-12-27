// N 0.16: CYC's keys and the comparison; COND's box; TOOLS' CLEAR; the cycles on VAR; AUTO and TEMPO RANGE in the songs; 0.15's store.
//   node n16_test.js firmware.wasm
const fs = require("fs"), { boot, ons, B, E, K } = require("./panel.js"), { played } = require("./played.js");
const F = process.argv[2], O15 = __dirname + "/../build/old/n-0.15.wasm", J = JSON.stringify, BAR = 88200, S16 = 5512.5;
let fails = 0; const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); }, W = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26], KN = (z, k) => z.px(k * 60, 178, 60, 54).join();
const PAS = 1096, P = 27, CLEN = 0, AUTO = 12040, MR = 12208, MC = 12232, LEN = 11584;
const start = (z) => { z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(16); const t = z.now(); z.X.web_buttons(0); return t; }, till = (z, t) => { if (t > z.now()) z.render(t - z.now()); };
const diff = (a, b) => { const d = []; a.forEach((v, i) => { if (v !== b[i]) d.push(i); }); return d; };
const auto = (s, m) => { const v = s[AUTO + 2 * m] | s[AUTO + 2 * m + 1] << 8; return [v & 63, v >> 6 & 63, v >> 12 & 7, v >> 15]; };
{ // CYC's keys do what its knobs do, and play nothing
  const A = boot(F), C = boot(F); for (const z of [A, C]) { mem(z, 1); z.go("CYC"); z.part(); z.out.length = 0; } const same = (msg) => { A.render(88200); C.render(88200); check(A.px(0, 20).join() === C.px(0, 20).join(), msg); };
  for (const i of [0, 6, 15]) { A.keys(W[i]); C.turn(E.K2, -16); C.turn(E.K2, i); same(`white key ${i + 1}: step ${i + 1}`); }
  A.keys(3); C.turn(E.K1, 1); same("G#: ART"); A.keys(5); C.turn(E.K1, 1); same("A#: ACC"); A.keys(1); C.turn(E.K1, -2); same("F#: DUR");
  A.shift(() => A.keys(W[6])); C.turn(E.K4, 2); C.turn(E.K2, -16); C.turn(E.K2, 6); same("SEL + white key 7: length 7, step 7");
  A.keys(W[2]); C.turn(E.K2, -16); C.turn(E.K2, 2); A.keys(10); A.keys(10); A.keys(8); C.turn(E.K3, 1); same("D# D# C#: the level one up"); A.shift(() => A.keys(W[0])); C.turn(E.K4, -16); C.turn(E.K2, -16); same("SEL + key 1: length 1, no cycle");
  check(!A.out.length, "none of them plays a note"); const a = A.save(), c = C.save(); check(!diff(a, c).length, "the stores are the same"); const s0 = (() => { const z = boot(F); mem(z, 1); return z.save(); })(); check(diff(a, s0).every((i) => i >= PAS + 5 * P && i < PAS + 6 * P) && diff(a, s0).length > 0, "only memory 2's CH2 is another");
  const z = boot(F); z.go("CYC"); z.X.web_buttons(1 << B.FX); z.render(1600); z.keys(2); z.X.web_buttons(0); z.render(1600); z.tap(B.PLAY); z.render(BAR); check(ons(z.out, 1).length === 0 && ons(z.out, 0).length > 0, "with FX held they are VAR's: G mutes CH2");
}
{ // the last black key held: without the cycles; let go, they are where they would have been; nothing saved
  const mk = () => { const z = boot(F); mem(z, 1); z.keys(K.PAUSE); z.go("CYC"); z.part(); return z; }, A = mk(), C = mk(), a0 = start(A), c0 = start(C), l = (z, t, a, b, ch = 1) => ons(z.out, ch, t + a, t + b).map((m) => [Math.round((m[0] - t) / 300), m[2], m[3]]);
  till(A, a0 + 2 * BAR); till(C, c0 + 2 * BAR); const p = C.px(0, 37, 240, 110).join(); C.X.web_keys(1 << 25); C.render(4410); const said = C.px(0, 22, 170, 15).join() !== A.px(0, 22, 170, 15).join(); till(A, a0 + 4 * BAR); till(C, c0 + 4 * BAR); C.X.web_keys(0); till(A, a0 + 9 * BAR); till(C, c0 + 9 * BAR);
  check(said, "held: it says so"); const h = l(C, c0, 2 * BAR + 9000, 4 * BAR), hg = new Set(h.slice(1).map((x, i) => x[0] - h[i][0])); check(J(h) !== J(l(A, a0, 2 * BAR + 9000, 4 * BAR)) && h.length > 8, `CH2 is another while held (${h.length} notes)`);
  check([0, 2, 3].every((ch) => J(l(C, c0, 0, 9 * BAR, ch)) === J(l(A, a0, 0, 9 * BAR, ch))), "the other three do not change"); check(J(l(C, c0, 0, 2 * BAR)) === J(l(A, a0, 0, 2 * BAR)), "before: the same"); C.tap(B.PLAY); A.tap(B.PLAY); C.render(88200 * 2); A.render(88200 * 2); check(!diff(A.save(), C.save()).length, "nothing of it in the store");
}
{ // the lengths on VAR
  const z = boot(F); mem(z, 1); const t = () => z.px(190, 135, 50, 60).join(), a = t(); z.go("CYC"); z.turn(E.K1, 2); z.turn(E.K4, 5); z.go("VAR"); check(t() === a, "VAR: no cycle lengths there (N 0.26: they are on CYC)");
}
{ // COND: SELECT and ALGORITHM: the point; with AUTO on the box and the point, never over the edge; the point stays inside; saved
  const z = boot(F); mem(z, 5); z.go("COND"); const s0 = z.save(), [rx, ry, , on] = auto(s0, 5); check(on === 1 && rx === 36 && ry === 40, "memory 6: AUTO on, 36 40"); const mid = (s, m) => [(s[MC + 2 * m] ^ 64), (s[MC + 2 * m + 1] ^ 64)]; check(mid(s0, 5).join() === "44,78", `its box's middle: ${mid(s0, 5)}`);
  z.shift(() => { z.turn(0, 10); z.turn(1, -7); }); const s1 = z.save(); check(mid(s1, 5).join() === "54,71", `SEL + SELECT 10, ALGORITHM -7: ${mid(s1, 5)}`); z.turn(0, 127); z.turn(1, 127); const s2 = z.save(); check(mid(s2, 5).join() === `${127 - rx},${127 - ry}`, `as far as it goes: ${mid(s2, 5)}`); z.turn(E.K1, 63); const s3 = z.save(), r3 = auto(s3, 5)[0]; check(mid(s3, 5)[0] + r3 <= 127 && mid(s3, 5)[0] - r3 >= 1, `RANGE X wider at the edge: the box stays on the field (${mid(s3, 5)[0]} -+ ${r3})`);
  const y = boot(F, s1); mem(y, 5); y.go("COND"); y.shift(() => y.turn(0, 1)); y.shift(() => y.turn(0, -1)); check(mid(y.save(), 5).join() === "54,71", "there again after power-off");
  const xy = (q) => { const f = q.px(6, 37, 131, 138); for (let i = 0; i < 131 * 134; i++) { if (f[i] === 0xffff && [0, 1, 2, 3, 4].every((k) => f[i + k] === 0xffff && f[i + 131 * 4 + k] === 0xffff)) return [Math.round((i % 131 + 6 + 2 - 8)) + 1, Math.round((171 - (Math.floor(i / 131) + 37 + 2)) * 126 / 130) + 1]; } return null; };
  const seen = []; for (let i = 0; i < 4; i++) y.X.web_midi_in(0xb0, 16, 54), y.X.web_midi_in(0xb0, 17, 71), y.render(441); start(y); for (let i = 0; i < 60; i++) { y.render(BAR); const p = xy(y); if (p) seen.push(p); } check(seen.length > 50 && seen.every(([a, b]) => a >= 54 - 36 - 3 && a <= 54 + 36 + 3 && b >= 71 - 40 - 3 && b <= 71 + 40 + 3) && new Set(seen.map(String)).size > 25, `60 bars: the point goes about inside the box (x ${Math.min(...seen.map((p) => p[0]))} .. ${Math.max(...seen.map((p) => p[0]))}, y ${Math.min(...seen.map((p) => p[1]))} .. ${Math.max(...seen.map((p) => p[1]))})`);
  const o = boot(F); mem(o, 1); o.go("COND"); const b0 = o.save(); o.turn(0, 20); const b1 = o.save(); check(mid(b0, 1).join() === mid(b1, 1).join(), "AUTO off: SELECT leaves the box");
}
{ // TOOLS' CLEAR: asks; the CH's, or all four; the cell on show alone
  const cells = (s, m) => { const l = s.slice(LEN + m * 24, LEN + m * 24 + 24); return [0, 1, 2, 3, 4, 5].map((c) => [...l.slice(c * 4, c * 4 + 4)]); }, z = boot(F); mem(z, 3); const c0 = cells(z.save(), 3); z.go("TOOLS"); z.part(2); z.keys(11); z.tap(B.SEL); check(J(cells(z.save(), 3)) === J(c0), "E, SEL: no, all there");
  z.keys(11); z.tap(B.SAVE); z.render(66150); const c1 = cells(z.save(), 3); check(c1.every((c, i) => c.every((n, t) => (i === 0 && t === 2 ? n === 0 : n === c0[i][t]))), `E, SAVE: CH3's pattern in a, nothing else (${c1[0]})`); z.go("PAT"); z.keys(4); check(cells(z.save(), 3)[0][2] === 1, "and a note goes in as the first");
  const y = boot(F); mem(y, 3); y.keys(1); y.keys(9); y.go("TOOLS"); y.shift(() => y.keys(11)); y.tap(B.SAVE); y.render(66150); const c2 = cells(y.save(), 3); check(c2.every((c, i) => (i === 1 ? c.every((n) => !n) : J(c) === J(c0[i]))), `SEL + E in b: its four, a and c .. f as they were (${c2[1]})`);
}
{ // the songs: AUTO and TEMPO RANGE as they are to be; memory 1's AUTO turned on goes 220 .. 260 by Y, and nothing of another's stays
  const s = boot(F).save(), R = (m) => [s[MR + 3 * m] ^ 10, s[MR + 3 * m + 1] ^ 10, s[MR + 3 * m + 2] & 15]; check(J([0, 1, 2, 3, 4, 5, 6, 7].map((m) => auto(s, m)[3])) === J([0, 0, 0, 0, 0, 1, 1, 1]), "AUTO on in 6 7 8, off in 1 .. 5"); check(J(auto(s, 0)) === J([48, 48, auto(s, 0)[2], 0]) && s[MC] + s[MC + 1] === 0, "memory 1: 48 48, its middle X-Y's");
  check([0, 2, 6, 7].every((m) => R(m)[2]) && [1, 3, 4, 5].every((m) => !R(m)[2]) && J(R(0).slice(0, 2)) === "[10,10]", `TEMPO RANGE in 1 3 7 8 (${[0, 2, 6, 7].map((m) => R(m).join("/"))})`);
  const bpm = (z, secs) => { const t0 = start(z), a = []; for (let i = 0; i < secs * 2; i++) { z.render(22050); } const o = z.out.filter((m) => m[1] === 0xf8 && m[0] >= t0).map((m) => m[0]); for (let i = 48; i < o.length; i += 24) a.push(60 * 44100 / (o[i] - o[i - 24])); return a; };
  const head = (z) => z.px(138, 0, 45, 21).join(), z = boot(F); const h0 = head(z), t0 = start(z), hs = new Set(); for (let i = 0; i < 20; i++) { z.render(22050); hs.add(head(z)); } check(hs.size === 1, "memory 1 as it comes: 240, still"); z.go("COND"); z.turn(E.K4, 1); z.go("VAR"); for (let i = 0; i < 60; i++) { z.render(22050); hs.add(head(z)); } check(hs.size > 8, `KNOB4 on COND: AUTO goes, and the tempo with it (${hs.size} numbers)`);
  const y = boot(F); mem(y, 2); start(y); y.render(BAR * 6); mem(y, 0); y.render(BAR); check(head(y) === h0, "from memory 3 (WALK) to 1 while it plays: 240 again"); mem(y, 1); y.render(BAR); const w = boot(F); mem(w, 1); check(head(y) === head(w), "and 2: 120, no range");
}
{ // N 0.17: the table of lengths ends before the screen does; TEMPO RANGE's numbers follow the tempo
  const z = boot(F); z.go("CYC"); for (let t = 0; t < 4; t++) { for (let c = 0; c < 3; c++) { z.turn(E.K4, 15); z.turn(E.K1, 1); } z.part(); } z.go("VAR"); const at = (x) => z.px(x, 80, 1, 116).some((v) => v); check(!at(238) && !at(239) && at(237), "SNAP ends where X-Y does: two dots free at the right edge");
  for (const m of [2, 0]) for (const [how, f] of [["SEL + PRESETS", (y) => y.shift(() => { for (let i = 0; i < 10; i++) { y.render(11025); y.turn(E.PRESETS, 1); } })], ["TAP", (y) => { for (let i = 0; i < 5; i++) { y.X.web_keys(1 << K.TAP); y.render(1600); y.X.web_keys(0); y.render(16000); } }]]) { const y = boot(F); mem(y, m); y.go("RANGE"); const k = () => [0, 1, 2, 3].map((i) => KN(y, i)), a = k(); f(y); y.render(88200); const b = k(); y.go("RANGE"); y.render(8820); check(J(b) === J(k()) && b[0] !== a[0] && b[1] !== a[1], `TEMPO RANGE open, memory ${m + 1}, ${how}: LOW and HIGH at once as when opened anew`); }
}
if (fs.existsSync(O15)) { // 0.15's store, with a TEMPO RANGE that was one for all: a memory kept keeps it, a new one has its own
  const z = boot(O15); z.tap(B.GLO); z.sbtn(B.EDIT); z.turn(E.K3, 5); z.turn(E.K1, -4); z.tap(B.HOME); z.tap(B.HOME); mem(z, 1); z.keys(1); z.turn(E.K1, -3); const s = z.save(); const o = boot(F, s), n = o.save(), f = boot(F).save(), at = 6088 + 4; check(s.length === MR && n.length === MR + 40, `${s.length} bytes read, ${n.length} written`);
  check([0, 1, 2].every((b) => n[MR + 3 + b] === s[at + b]) && s[at + 2] !== 0, `memory 2, changed there: its RANGE is what was for all (${[...s.slice(at, at + 3)]})`); check([0, 2, 3, 4, 5, 6, 7].every((m) => [0, 1, 2].every((b) => n[MR + 3 * m + b] === f[MR + 3 * m + b])), "the others are the new songs, with theirs");
  const w = boot(O15); w.keys(1); mem(w, 4); w.keys(1); w.turn(E.K2, 5); const q = w.save(); check(J(played(F, q)[4]) === J(played(O15, q)[4]), "a memory changed in 0.15 plays here as there");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
