// N 0.24: MAP's two rows of OSC's knobs: which (SEL + KNOB2), how far by X and Y, what sounds, the store; without them all as in 0.22
const fs = require("fs"), { boot, sheet, B, E, CELL, ROW } = require("./panel.js"), F = process.argv[2], O = __dirname + "/../build/old/n-0.22.wasm";
let fails = 0; const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; }, mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
const SN = 6432, rows = (s, m) => Array.from({ length: 8 }, (_, r) => { let v = 0; for (let b = 0; b < 16; b++) v |= (s[SN + (m * 16 + b) * 34 + (r >> 1) * 8 + 2 + (r & 1)] >> 7) << b; const n = (x) => (x > 63 ? x - 128 : x); return [(v >> 14) ^ (r & 1 ? 0 : 2), n(v & 127), n((v >> 7) & 127)].join(","); }); // [part * 2 + row]: which, X, Y
const plain = (s) => { s = s.slice(); for (let i = 0; i < 128; i++) for (let t = 0; t < 4; t++) s[SN + i * 34 + t * 8 + 2] &= 127, s[SN + i * 34 + t * 8 + 3] &= 127; return s.join(); };
const sound = (z, n) => { const L = z.X.web_out_l(), a = new Int32Array(n); for (let i = 0; i < n; i += 16) { z.X.web_render(16); a.set(new Int32Array(z.X.memory.buffer, L, 16), i); } return a; };
const row = (z, r) => { z.turn(E.K2, -20); z.turn(E.K2, 6 + r); }, dest = (z, n) => z.shift(() => z.turn(E.K2, n)), amt = (z, x, y) => { z.shift(() => { z.turn(E.K3, -127); z.turn(E.K3, 63 + x); z.turn(E.K4, -127); z.turn(E.K4, 63 + y); }); };
const xy = (z, x, y) => { z.cc(16, x); z.cc(17, y); };
if (fs.existsSync(O)) {
  const run = (f, m, s) => { const z = boot(f); mem(z, m); let h = 0; z.X.web_buttons(1 << B.PLAY); const L = z.X.web_out_l(), R = z.X.web_out_r(); for (let i = 0; i < s * 44100; i += 16) { if (i === 1600) z.X.web_buttons(0); z.X.web_render(16); const a = new Int32Array(z.X.memory.buffer, L, 16), b = new Int32Array(z.X.memory.buffer, R, 16); for (let j = 0; j < 16; j++) h = Math.imul(h ^ a[j], 16777619) ^ b[j]; } return h; };
  const d = []; for (let m = 0; m < 8; m++) if (run(F, m, m ? 12 : 40) !== run(O, m, m ? 12 : 40)) d.push(m + 1); check(!d.length, "the eight songs sound as in 0.22 " + d);
  const st = (f) => { const z = boot(f); mem(z, 1); for (const p of ["VAR", "COND", "MAP", "CYC"]) { z.go(p); for (let k = 0; k < 4; k++) z.turn(E.K1 + k, 3 - k); } return z.save(); }; const a = st(F), b = st(O); check(a.join() === b.join(), "the same turns: the same store, as long");
  const y = boot(F, b); mem(y, 1); check(y.save().join() === b.join(), "0.22's store read and kept: the same");
  // and back: 0.22 reads 0.24's, without the rows
  const z = boot(F); mem(z, 1); z.go("MAP"); row(z, 0); amt(z, 50, -20); row(z, 1); dest(z, 1); amt(z, -30, 63); const s = z.save(); check(rows(s, 1)[0] === "2,50,-20" && rows(s, 1)[1] === "1,-30,63", "in the store: " + rows(s, 1).slice(0, 2).join(" | "));
  const w = boot(O, s); mem(w, 1); check(w.save().join() === plain(s), "0.22 reads it, but for the rows");
}
{ // which: never the other row's
  const z = boot(F); mem(z, 1); z.go("MAP"); row(z, 0); const got = []; dest(z, -9); for (let i = 0; i < 4; i++) { const r = rows(z.save(), 1); got.push(r[0][0]); check(r[0][0] !== r[1][0], "two different ones: " + r[0][0] + " " + r[1][0]); dest(z, 1); } check(got.join("") === "1233", "SEL + KNOB2 passes the other's by: " + got.join(""));
  z.turn(E.K2, -20); dest(z, 1); amt(z, 5, 0); check(rows(z.save(), 1)[0] === "3,5,0", "from DENS SEL + KNOB2 goes to the first of them"); }
{ // every part, every memory its own; saved, there again
  const z = boot(F), want = {}; for (const m of [0, 2, 7]) { mem(z, m); z.go("MAP"); z.turn(E.K1, -4); want[m] = []; for (let t = 0; t < 4; t++) { row(z, 0); amt(z, 63 - t * 9 - m, -t - m); row(z, 1); dest(z, t % 2 ? 1 : 0); amt(z, -63 + t, 10 * t + m); want[m].push(`2,${63 - t * 9 - m},${t + m ? -t - m : 0}`, `${t % 2 ? 1 : 0},${-63 + t},${10 * t + m}`); z.turn(E.K1, 1); } z.save(); }
  const s = z.save(); check([0, 2, 7].every((m) => rows(s, m).join("|") === want[m].join("|")) && [1, 3, 4, 5, 6].every((m) => rows(s, m).join("|") === Array(4).fill("2,0,0|0,0,0").join("|")), "three memories, four parts each: all kept, the others none");
  const y = boot(F, s); const p = []; for (const m of [7, 1, 2, 0]) { mem(y, m); p.push(y.save().join() === (() => { const e = s.slice(); e[4] = m; return e.join(); })()); } check(p.every(Boolean), "loaded one after another and saved: the same " + p);
  y.go("SNAP"); y.shift(() => y.keys(26)); const e = y.save(); check(rows(e, 0).join() === rows(s, 0).join(), "a snapshot stored: the rows stay");
  y.sbtn(B.SAVE); y.tap(B.SAVE); y.render(88200); const f = y.save(); check(rows(f, 0).every((r, i) => r === (i & 1 ? "0,0,0" : "2,0,0")), "the factory's memory again: none"); }
{ // what sounds: a key held, X to its ends
  const make = (d, x, y) => { const z = boot(F); mem(z, 2); z.go("OSC"); z.turn(E.SELECT, -3); z.turn(E.K3, -200); z.turn(E.K3, 30); z.go("ENV"); z.turn(E.K3, 127); z.go("MAP"); row(z, 0); if (d) dest(z, d); amt(z, x, y); xy(z, 64, 64); z.go("OSC"); return z; };
  const hf = (a) => { let e = 0, d = 0; for (let i = 1; i < a.length; i++) e += (a[i] / 65536) ** 2, d += ((a[i] - a[i - 1]) / 65536) ** 2; return Math.sqrt(d / (e || 1)); };
  const go = (z, c, to) => { z.X.web_keys(1 << 12); z.render(44100); const a = sound(z, 22064); z.X.web_midi_in(0xb0, c, to); const mid = sound(z, 4416); const b = sound(z, 22064); z.X.web_keys(0); return [hf(a), hf(b), mid, a]; };
  const none = go(make(0, 0, 0), 16, 127), up = go(make(0, 63, 0), 16, 127), dn = go(make(0, -20, 0), 16, 127), yy = go(make(0, 0, 63), 17, 127);
  check(up[3].join() === none[3].join(), "X in the middle: the sound as without"); check(Math.abs(none[0] - none[1]) < none[0] * 0.05, "no amount: X does nothing"); check(up[1] > up[0] * 1.5, `CUTOFF +63, X to the right: the note held gets brighter (${up[0].toFixed(3)} > ${up[1].toFixed(3)})`); check(dn[1] < dn[0] * 0.95, "-20: darker"); check(Math.abs(yy[1] - up[1]) < 0.02, "by Y the same");
  const step = (a) => { let m = 0; for (let i = 2; i < a.length; i++) m = Math.max(m, Math.abs(a[i] - 2 * a[i - 1] + a[i - 2])); return m; }; const z = make(0, 63, 0); z.cc(16, 127); z.X.web_keys(1 << 12); z.render(88200); const top = step(sound(z, 22064)); check(step(up[2]) < top * 1.3, `on the way there no edge that the bright sound does not have (${step(up[2])}, ${top})`);
  for (const [d, n] of [[1, "RESO"], [-1, "KNOB2"]]) { const r = go(make(d, 63, 0), 16, 127), q = go(make(d, 0, 0), 16, 127); check(r[1] !== q[1] && r[0] === q[0], n + " moves too"); } }
{ // it plays: DRUMS' TUNE at the next hit, no notes other than before
  const play = (x) => { const z = boot(F); mem(z, 1); z.go("MAP"); z.turn(E.K1, 3); row(z, 1); amt(z, x, 0); xy(z, 127, 64); z.out.length = 0; z.X.web_buttons(1 << B.PLAY); z.render(1600); z.X.web_buttons(0); const a = sound(z, 44100 * 4); z.render(16); return [a.join(), z.out.map((m) => m.slice(1).join()).join("|")]; };
  const a = play(0), b = play(40); check(a[0] !== b[0] && a[1] === b[1], "DRUMS: TUNE by X: another sound, the same notes"); }
console.log(fails ? fails + " FAILED" : "ALL PASSED"); process.exit(fails ? 1 : 0);
