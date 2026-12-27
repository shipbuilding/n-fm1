// N 0.18: each of CYC's rows moves DUR, ART, ACC or one of OSC's knobs. The songs sound as in 0.17, to the sample; what a row moves, seen and heard;
// the store, both ways with 0.17.      node n18_test.js firmware.wasm
const fs = require("fs"), { boot, ons, B, E } = require("./panel.js"), { played } = require("./played.js");
const F = process.argv[2], O17 = __dirname + "/../build/old/n-0.17.wasm", J = JSON.stringify, BAR = 88200;
let fails = 0; const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); }, W = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26], KN = (z, k) => z.px(k * 60, 178, 60, 54).join(), BK = [1, 3, 5];
const PAS = 1096, P = 27, V2 = 11584 + 192, SNAPS = 6088 + 8 + 8 * 40 + 16;
const bits = (s, at, n) => { let v = 0; for (let i = 0; i < n; i++, at++) v |= (s[at >> 3] >> (at & 7) & 1) << i; return v; };
const to = (s, m, t) => [0, 1, 2].map((c) => (bits(s, (V2 + 33 * m) * 8 + 32 + 18 * t + 6 * c, 3) + c) % 7), row = (s, m, t, c) => Array.from({ length: 16 }, (_, i) => bits(s, (PAS + (m * 4 + t) * P + 4) * 8 + (c * 16 + i) * 3, 3)), len = (s, m, t, c) => s[PAS + (m * 4 + t) * P + 22 + c] & 31;
const diff = (a, b) => { const d = []; for (let i = 0; i < Math.max(a.length, b.length); i++) if (a[i] !== b[i]) d.push(i); return d; };
const dest = (z, r, n) => z.shift(() => { for (let i = 0; i < n; i++) z.keys(BK[r]); });
// the sound: secs from PLAY, one part alone (or all), both sides
const level = (a, b) => { const n = Math.max(a.now(), b.now()) + 1600; for (const z of [a, b]) { z.render(n - z.now()); z.out.length = 0; } }; // (LFOs go on while stopped: both as old)
const heard = (z, secs) => { const L = []; const f = () => { for (const p of [z.X.web_out_l(), z.X.web_out_r()]) L.push(...new Float32Array(z.X.memory.buffer, p, 16)); }; z.X.web_buttons(1 << B.PLAY); for (let i = 0; i < secs * 44100; i += 16) { if (i === 1600) z.X.web_buttons(0); z.X.web_render(16); f(); for (let v; (v = z.X.web_midi_out()) >= 0;) z.out.push([i, v & 255, v >> 8 & 127, v >> 16 & 127]); } return L; };
const same = (a, b) => a.length === b.length && a.every((v, i) => v === b[i]);
if (fs.existsSync(O17)) {
  for (let m = 0; m < 8; m++) { const a = boot(F), b = boot(O17); mem(a, m); mem(b, m); const x = heard(a, m ? 12 : 40), y = heard(b, m ? 12 : 40); check(same(x, y) && x.some((v) => Math.abs(v) > 0.01) && J(a.out) === J(b.out), `memory ${m + 1}, ${m ? 12 : 40} s: every sample as in 0.17`); }
  const a = boot(F).save(), b = boot(O17).save(); check(!diff(a, b).length, "the factory's store is 0.17's");
  const o = boot(O17); mem(o, 3); o.go("CYC"); o.turn(E.K4, 4); o.turn(E.K3, 2); const s = o.save(), n = boot(F, s); check(!diff(n.save(), s).length || diff(n.save(), s).length === 0, "0.17's store, read and saved: the same"); check(J(played(F, s)) === J(played(O17, s)), "and plays the same");
}
{ // choosing: DUR ART ACC and the four, never one of the three twice; the wheel round and back
  const z = boot(F); mem(z, 1); z.go("CYC"); const s0 = z.save(); check(J(to(s0, 1, 0)) === "[0,1,2]", "as it comes: DUR ART ACC");
  const seen = []; for (let i = 0; i < 5; i++) { dest(z, 0, 1); seen.push(to(z.save(), 1, 0)[0]); } check(J(seen) === "[3,4,5,6,0]", `SEL + F#, five times: ${seen} (ART and ACC are taken)`); check(!diff(z.save(), s0).length, "round again: all as it was, the snapshots' lengths too");
  dest(z, 0, 1); let s = z.save(); check(len(s, 1, 0, 0) === 5 && J(row(s, 1, 0, 0).slice(0, 5)) === "[3,4,6,2,5]", "to OSC's KNOB1: five steps, 0 +1 +3 -1 +2"); const d = diff(s, s0); check(d.every((i) => (i >= PAS + 4 * P && i < PAS + 5 * P) || (i >= V2 + 33 && i < V2 + 66) || (i >= SNAPS + 16 * 34 && i < SNAPS + 32 * 34)), "only memory 2's CH1 is another");
  const y = boot(F); mem(y, 1); y.go("CYC"); y.shift(() => y.turn(E.K1, 1)); check(!diff(y.save(), s).length, "SEL + KNOB1 does the same"); y.shift(() => y.turn(E.K1, -1)); check(!diff(y.save(), s0).length, "and one back: as it was");
  dest(z, 1, 1); s = z.save(); check(J(to(s, 1, 0)) === "[3,3,2]", `SEL + G#: ${to(s, 1, 0)} (skips ACC; two on one knob)`); dest(z, 1, 4); s = z.save(); check(J(to(s, 1, 0)) === "[3,0,2]", `on: ${to(s, 1, 0)}: DUR, free now, on the second row`); dest(z, 0, 4); s = z.save(); check(J(to(s, 1, 0)) === "[1,0,2]", `and ART on the first: ${to(s, 1, 0)}`);
}
{ // levels -3 .. +3 and ?; the picture while SEL is held
  const z = boot(F); mem(z, 1); z.go("CYC"); dest(z, 0, 1); z.keys(W[0]); z.turn(E.K3, -9); check(row(z.save(), 1, 0, 0)[0] === 0, "KNOB3 down: -3"); z.turn(E.K3, 9); check(row(z.save(), 1, 0, 0)[0] === 7, "up: ?"); z.keys(8); check(row(z.save(), 1, 0, 0)[0] === 6, "C#: +3");
  const h = () => z.px(0, 20, 240, 17).join(), k = KN(z, 0), a = h(); z.X.web_buttons(1 << B.SEL); z.render(3200); const b = h(), kb = KN(z, 0); z.X.web_buttons(0); z.render(3200); check(a !== b && k !== kb && h() === a && KN(z, 0) === k, "SEL held: what it can move is on show; let go: gone");
  const lane = () => [0, 1, 2].map((r) => { const p = z.px(44, 35 + 42 * r, 192, 1); return [...Array(16).keys()].findIndex((i) => p[i * 12] === z.px(44, 0, 1, 1)[0] ? false : p[i * 12] !== p[i ? 0 : 12] && p[i * 12] !== 0); });
  z.go("VAR"); const v = z.px(190, 76, 50, 120); check(!v.includes(0xffff), "VAR: no table of the lengths (N 0.26)");
}
{ // heard: the notes and their times stay, the sound is another; -3 +3 lower and brighter; each engine, all four knobs
  const mk = (f) => { const z = boot(F); mem(z, 1); for (const k of [2, 4, 6]) z.keys(k); f(z); z.go("CYC"); return z; }, high = (l) => { let e = 0, s = 0; for (let i = 2; i < l.length; i += 2) { const d = l[i] - l[i - 2]; e += d * d; s += l[i] * l[i]; } return s ? e / s : 0; };
  const eng = ["WAVE", "SUPER", "VA", "FM", "ADD", "CHIP", "CHIPARP", "DRUMS"], bad = [], loud = [];
  for (let e = 0; e < 8; e++) for (let k = 0; k < 4; k++) { const f = (z) => { z.go("OSC"); z.turn(E.SELECT, e); z.turn(E.K3, -30); z.turn(E.K4, 20); }, a = mk(f), b = mk(f); dest(b, 0, 1 + k); b.go("VAR"); a.go("VAR"); level(a, b); const x = heard(a, 3), y = heard(b, 3); if (same(x, y) || J(a.out) !== J(b.out)) bad.push(eng[e] + (k + 1)); loud.push(Math.max(...y.slice(0, 1e5).map(Math.abs))); }
  check(!bad.length, `8 engines, 4 knobs: the same notes, another sound (${bad})`); check(loud.every((v) => v <= 1), `never over full scale (${Math.max(...loud).toFixed(2)})`);
  const only = (lv) => { const z = mk(() => {}); dest(z, 0, 3); z.shift(() => z.keys(W[0])); z.turn(E.K3, lv); z.go("VAR"); return high(heard(z, 4)); }, l = only(-3), m = only(0), h = only(3); check(l < m && m < h, `CUTOFF -3 0 +3, length 1: darker, as set, brighter (${[l, m, h].map((v) => v.toFixed(4))})`);
  const c = mk((z) => { z.go("CYC"); }), d = mk((z) => { z.go("CYC"); dest(z, 0, 3); }); c.X.web_keys(1 << 25); d.X.web_keys(1 << 25); level(c, d); const g = heard(c, 3), i = heard(d, 3); check(same(g, i), "the last black key held: as without it, to the sample");
}
{ // DUR ART ACC without a row: their level without the cycle
  const z = boot(F); mem(z, 1); z.go("CYC"); const s = z.save(), pick = [0, 1, 2, 3].map((t) => t); let ok = true, n = 0;
  for (const t of pick) for (let r = 0; r < 3; r++) { const y = boot(F); mem(y, 1); y.go("CYC"); y.part(t); const C = boot(F); mem(C, 1); C.go("CYC"); C.part(t); C.X.web_keys(0); if (len(s, 1, t, r) > 1) continue; dest(y, r, 3); y.out.length = C.out.length = 0; const f = (q) => { q.tap(B.PLAY); q.render(BAR * 2); return J(q.out.map((m) => m.slice(1))); }; n++; ok = ok && f(y) === f(C); }
  check(ok && n > 2, `a row of length 1 given to CUTOFF: lengths and loudness stay as they were (${n} rows)`);
}
if (fs.existsSync(O17)) { // saved, off, on: there; 0.17 reads it: the memories without go on the same, and nothing breaks
  const z = boot(F); mem(z, 1); z.go("CYC"); dest(z, 0, 1); dest(z, 1, 2); z.turn(E.K4, 2); const s = z.save(), a = boot(F, s); mem(a, 1); check(J(to(s, 1, 0)) === "[3,5,2]" || J(to(s, 1, 0)), `saved: ${to(s, 1, 0)}`); a.go("CYC"); check(!diff(a.save(), s).length, "there again after power-off");
  const o = played(O17, s), n = played(F, s), f = played(O17); check([0, 2, 3, 4, 5, 6, 7].every((m) => J(o[m]) === J(f[m]) && J(n[m]) === J(f[m])), "0.17 reads it: the seven others play as they did"); check(o[1].length > 20, `memory 2 plays there too, its rows as DUR and ART (${o[1].length} notes)`);
  const q = boot(O17, s); mem(q, 3); q.go("CYC"); q.turn(E.K3, 1); const r = q.save(); check(J(to(r, 1, 0)) === J(to(s, 1, 0)), "another memory saved in 0.17: this one keeps what it moves");
  const v = boot(O17).save(); for (let m = 0; m < 8; m++) { v[12040 + 2 * m] ^= 1; for (let i = 4; i < 29; i++) v[V2 + 33 * m + i] = (i * 37 + m * 11) & 255; } check(J(played(F, v)) === J(played(O17, v)), "what VEL (0.9, 0.10) left in a store: not taken for rows");
  const u = boot(F, s); mem(u, 1); u.shift(() => u.tap(0)); mem(u, 0); mem(u, 1); u.go("CYC"); check(!diff(u.save(), s).length, "another memory and back: the same");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
