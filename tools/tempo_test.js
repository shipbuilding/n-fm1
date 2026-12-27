// N 0.10: TEMPO RANGE, by X, Y and WALK; the parts together under SWING and TUPLET; SYNC; the store.
//   node tempo_test.js firmware.wasm
const fs = require("fs"), { bootCH: boot, ons, old1, oneGroup, B, E } = require("./panel.js"), { played } = require("./played.js");
const F = process.argv[2], OLD = __dirname + "/../build/old/n-0.9.wasm", ONE = oneGroup(F), J = JSON.stringify, RG = 1096 + 864 + 8 * 516 + 4, MR = 12208, LEN = 12248; // (MR: N 0.16's, a memory's own)
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const home = (z) => { z.tap(B.EDIT); z.tap(B.HOME); }, range = (z) => z.go("RANGE");
ONE.fill(64, RG + 4, RG + 44), ONE.fill(64, RG + 340 + 8 * 16 * 34, RG + 348 + 8 * 16 * 34); // memory 1: X and Y move no part
const start = (z) => { z.out.length = 0; z.X.web_buttons(1 << B.PLAY); const t = z.now(); z.render(1600); z.X.web_buttons(0); return t; };
const by = (z, n, every = 0) => { range(z); z.turn(E.K3, -9); z.turn(E.K3, n); if (every) z.turn(E.K4, every); };
const wide = (z, n) => { range(z); z.X.web_buttons(1 << B.SEL); z.render(1600); z.turn(E.K1, -n); z.turn(E.K2, n); z.X.web_buttons(0); z.render(1600); };
const nofig = (s) => { const z = boot(F, s || ONE); z.go("TUPL"); for (let t = 0; t < 4; t++) { z.turn(E.K3, -40); z.part(); } home(z); return z; };
const knob = (z, k) => z.px(k * 60, 178, 60, 54).join();
// BPM at each of CH1's steps (even sixteenths), over n of them (a note is placed to 256 frames)
const bpms = (z, t0, secs, n = 16) => { z.render(Math.round(44100 * Math.max(secs, n * 0.4))); const a = ons(z.out, 0, t0).map((m) => m[0]); if (a.length <= n) throw new Error(`${a.length} notes, page?`); return a.slice(n).map((t, i) => n * 15 * 44100 / (t - a[i])); };
const near = (a, b, tol = 0.8) => Math.abs(a - b) < tol, last = (a) => a[a.length - 1], f1 = (x) => x.toFixed(1);
{ // OFF
  const z = boot(F); range(z); z.turn(E.K1, -9); z.turn(E.K2, 9); z.turn(E.K4, 2); const s = z.save();
  if (fs.existsSync(OLD)) { check(J(played(F, old1(), 5).slice(1)) === J(played(OLD, null, 5).slice(1)), "BY OFF: memories 2 .. 8 as in 0.9, to the frame"); check(J(played(F, s, 5)) === J(played(OLD, null, 5)), "LOW, HIGH, EVERY set: the same still"); check(J(played(OLD, s.slice(0, MR), 5)) === J(played(OLD, null, 5)), "0.9 reads what 0.10 has saved"); }
  check(s[0] === 0x36 && s.length === LEN && s[MR] !== 0 && s[MR + 1] !== 0 && s[MR + 2] !== 0 && s[RG] + s[RG + 1] + s[RG + 2] === 0 && s[RG + 3] === 3, `LOW HIGH EVERY kept with the memory: CYC6, ${s.length} bytes`);
}
{ // X, Y
  const go = (n, cc) => { const z = nofig(); by(z, n); const t = start(z), a = bpms(z, t, 2); const r = [last(a)]; for (const v of [127, 1, 64]) { z.cc(cc, v); const from = z.now(); z.render(44100); r.push(last(bpms(z, from, 2))); } return r; };
  const want = { X: [120, 130, 110, 120], "-X": [120, 110, 130, 120], Y: [120, 130, 110, 120], "-Y": [120, 110, 130, 120] };
  ["X", "-X", "Y", "-Y"].forEach((k, i) => { const r = go(i + 1, i < 2 ? 16 : 17); check(r.every((v, j) => near(v, want[k][j])), `BY ${k}: middle, 127, 1, middle: ${r.map(f1)}`); });
  const other = go(1, 17); check(other.every((v) => near(v, 120)), "BY X: Y does nothing");
  const z = nofig(); wide(z, 30); by(z, 1); const t = start(z); z.render(88200); z.cc(16, 127); const at = z.now(); z.render(66150); const a = ons(z.out, 0, at - 6000).map((m) => m[0]), g = a.slice(1).map((x, i) => 15 * 44100 / (x - a[i])); 
  check(g.slice(0, 7).every((v, i) => !i || v > g[i - 1] - 1.5) && g.some((v) => v > 128 && v < 150) && near(last(g), 160, 2), `it glides there in a beat: ${g.slice(0, 7).map(f1)}`);
  const y = nofig(); by(y, 1); y.cc(16, 127); y.render(44100); range(y); y.X.web_buttons(1 << B.SEL); y.render(1600); y.turn(E.K2, 20); y.X.web_buttons(0); y.render(1600); check(near(last(bpms(y, start(y), 2)), 150), "HIGH turned: at once");
  home(y); y.tap(B.GLO); y.X.web_buttons(1 << B.SEL); y.render(1600); y.turn(E.K1, 20); y.X.web_buttons(0); y.render(1600); const q = last(bpms(y, y.now(), 2)); check(near(q, 170, 1.2), `TEMPO turned up 20: the range with it (${f1(q)})`);
  const w = nofig(); wide(w, 200); by(w, 1); w.cc(16, 127); w.render(44100); const hi = last(bpms(w, start(w), 2)); w.cc(16, 1); w.render(66150); const lo = last(bpms(w, w.now(), 4)); check(near(hi, 240, 2) && near(lo, 40, 0.5), `as wide as it goes: ${f1(lo)} .. ${f1(hi)}`);
  const n = nofig(); range(n); n.turn(E.K1, 99); n.turn(E.K2, -99); by(n, 1); n.cc(16, 127); n.render(44100); check(near(last(bpms(n, start(n), 2)), 120), "LOW = HIGH = TEMPO: it stays");
}
{ // WALK
  const run = (every, secs, s) => { const z = nofig(s); by(z, 9, every); const a = bpms(z, start(z), secs); return [z, a]; }, [z, a] = run(-9, 20), mn = Math.min(...a), mx = Math.max(...a);
  check(mn > 109.4 && mx < 130.6 && mx - mn > 8, `WALK, 1BEAT: inside LOW and HIGH (${f1(mn)} .. ${f1(mx)})`); check(Math.max(...a.slice(1).map((v, i) => Math.abs(v - a[i]))) < 4, "no jump"); check(near(a[0], 120, 6), "from TEMPO");
  z.tap(B.PLAY); z.render(4410); const again = bpms(z, start(z), 20); check(near(again[0], a[0], 0.3) && again.slice(0, 60).every((v, i) => near(v, a[i], 1)), "from the start: the same way again");
  const [, b] = run(3, 40); let turns = 0; for (let i = 24; i < b.length - 24; i += 8) if ((b[i] - b[i - 8]) * (b[i + 8] - b[i]) < 0) turns++; check(turns <= 6 && Math.max(...b) - Math.min(...b) > 3, `8BAR: slowly (${f1(Math.min(...b))} .. ${f1(Math.max(...b))})`);
  z.tap(B.PLAY); z.render(88200); const s = z.save(), y = boot(F, s); check((s[MR + 2] & 15) === 5, `saved (${s.length} bytes, ${[...s.slice(MR, MR + 3)]})`); range(z); range(y); check([0, 1, 2, 3].every((k) => knob(z, k) === knob(y, k)), "LOW HIGH BY EVERY there again");
  const k = nofig(); by(k, 9, -9); start(k); k.render(88200 * 3); range(k); k.turn(E.K3, -9); const o = last(bpms(k, k.now(), 2)); check(near(o, 120), "OFF again: TEMPO");
  by(k, 9); k.turn(E.K1, -5); const kn = () => [0, 1, 2, 3].map((i) => knob(k, i)).join(), was = kn(); k.X.web_midi_in(0xc0, 18, 0); k.render(8820); check(kn() === was, "a snapshot: the range is the same"); k.save(); k.render(8820); k.X.web_midi_in(0xc0, 4, 0); k.render(8820); range(k); const o4 = kn(); check(o4 !== was, "another memory: its own (OFF)"); k.tap(B.PLAY); k.render(8820); const times = (q) => { const t = start(q); q.render(441000); q.tap(B.PLAY); q.render(8820); return ons(q.out, 3, t).map((m) => m[0] - t); }, u = boot(F, k.save()); u.X.web_midi_in(0xc0, 4, 0); u.render(8820); const p1 = times(k), p2 = times(u); check(p1.length > 10 && p1.every((v, i) => Math.abs(v - p2[i]) < 300), "and it plays at TEMPO, nothing of the one before"); k.X.web_midi_in(0xc0, 0, 0); k.render(8820); range(k); check(kn() === was, "back: as it was saved");
}
{ // COND's AUTO moves it too, RANGE 32 about half
  const z = nofig(); wide(z, 10); by(z, 1); z.go("COND"); z.turn(E.K3, -9); z.turn(E.K4, 1); const a = bpms(z, start(z), 30), mn = Math.min(...a), mx = Math.max(...a); check(mn > 109 && mx < 131 && mx - mn > 5, `COND's AUTO, RANGE 32, in 100..140: ${f1(mn)} .. ${f1(mx)}`);
}
{ // the parts together: each hit's place in beats, OFF and WALK
  const mk = (walk) => { const z = boot(F, ONE); z.go("TUPL"); z.turn(E.K2, -9); z.turn(E.K3, 40); z.turn(E.K4, 40); for (let t = 1; t < 4; t++) { z.part(); z.turn(E.K3, -40); } home(z); z.tap(B.GLO); z.turn(E.K3, 16);
    if (walk) { wide(z, 40); by(z, 9, -9); } home(z); const t0 = start(z); z.render(44100 * 24); return [0, 1, 2, 3].map((c) => ons(z.out, c).map((m) => [m[0] - t0, m[2], m[3]])); };
  const off = mk(0), on = mk(1);
  const N = Math.floor(Math.min(...[0, 1, 2, 3].map((c) => Math.min(off[c].length, on[c].length))) * 0.9); check([0, 1, 2, 3].every((c) => J(off[c].slice(0, N).map((m) => m[1])) === J(on[c].slice(0, N).map((m) => m[1]))), `TUPLET on 1, SWING and WALK 80..160: each part's notes as without (${N} each)`);
  // the ruler: every hit of all the parts, OFF's time -> WALK's: one rising curve for all four, no part off it
  const pairs = []; for (let c = 0; c < 4; c++) for (let i = 0; i < N; i++) pairs.push([off[c][i][0], on[c][i][0], c]); pairs.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
  let worst = 0, same = 0; for (let i = 0; i < pairs.length; i++) for (let j = i + 1; j < pairs.length && pairs[j][0] - pairs[i][0] < 40; j++) if (pairs[j][2] !== pairs[i][2]) { same++; worst = Math.max(worst, Math.abs(pairs[j][1] - pairs[i][1])); }
  check(same > 20 && worst <= 256, `hits that fall together still do (${same} pairs, ${worst} frames at most)`); let back = 0; for (let i = 0; i < pairs.length; i++) for (let j = i + 1; j < pairs.length && j < i + 12; j++) if (pairs[j][0] - pairs[i][0] > 700 && pairs[j][1] <= pairs[i][1]) back++; check(back === 0, "and none overtakes another"); check(Math.max(...pairs.map((p) => Math.abs(p[0] - p[1]))) > 5000, "(the tempo did move)");
}
{ // SYNC EXT, NOTE
  const ext = (n) => { const z = nofig(); by(z, n, n ? -9 : 0); home(z); z.tap(B.GLO); z.turn(E.K2, 1); z.cc(16, 127); z.out.length = 0; z.X.web_midi_in(0xfa, 0, 0); const t0 = z.now(); for (let i = 0; i < 24 * 12; i++) { z.X.web_midi_in(0xf8, 0, 0); z.render(1104); } return ons(z.out, 0).map((m) => [m[0] - t0, m[2]]); };
  const a = ext(0), b = ext(9), c = ext(1); check(a.length > 20 && a.length === b.length && b.every((m, i) => near(m[0], a[i][0], 300) && m[1] === a[i][1]) && J(c.map((m) => m[1])) === J(a.map((m) => m[1])) && c.every((m, i) => near(m[0], a[i][0], 300)), `EXT: WALK and X do nothing (${a.length} notes)`);
  const nt = (n) => { const z = nofig(); by(z, n); home(z); z.tap(B.GLO); z.turn(E.K2, 2); z.out.length = 0; const t0 = z.now(); for (let i = 0; i < 20; i++) { z.X.web_midi_in(0x90, 60, 100); z.render(4000); z.X.web_midi_in(0x80, 60, 0); z.render(4000); } return ons(z.out, 0).map((m) => [m[0] - t0, m[2]]); }; const p = nt(0), q = nt(9); check(p.length > 10 && J(p.map((m) => m[1])) === J(q.map((m) => m[1])) && p.every((m, i) => near(m[0], q[i][0], 300)), `NOTE: neither (${p.length} notes)`);
  const z = nofig(); by(z, 1); z.cc(16, 127); home(z); z.tap(B.GLO); z.turn(E.K2, 2); z.render(8820); z.turn(E.K2, -9); z.render(66150); check(near(last(bpms(z, start(z), 2)), 130), "INT again: the range is back");
}
{ // stores of before: OFF
  for (const v of ["0.9", "0.8", "0.7", "0.4", "0.3", "0.2", "0.1"]) { const f = __dirname + `/fixtures/n-${v}.store`; if (!fs.existsSync(f)) continue; const s = boot(F, new Uint8Array(fs.readFileSync(f))).save(); check([0, 1, 2].every((i) => s[RG + i] === 0) && [1, 3, 4, 5].every((m) => (s[MR + m * 3 + 2] & 15) === 0), `${v}: BY OFF, but in the songs that have it`); }
  const s = boot(F).save(); s[MR + 2] = 0xff; s[MR] = 0xff; const z = boot(F, s); z.X.web_buttons(0); start(z); z.render(88200); const n = ons(z.out, 0).length; z.tap(B.PLAY); z.render(88200); check(n > 3 && z.save()[MR + 2] === 0, "nonsense there: it starts");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
