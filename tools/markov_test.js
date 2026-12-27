// N's MKV: each part a Markov chain of its own steps and a figure of n even hits in m beats; the others keep the beat.
//   node markov_test.js firmware.wasm [the wasm of N 0.2: CHANCE 0 plays as it did, and its store comes over]
const P = require("./panel.js"), NEW = process.argv[2], OLD = process.argv[3];
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const BEAT = 22050, BAR = BEAT * 4; // 120 BPM
const B = { SEL: 3, OCTUP: 1, GLO: 7, HOME: 8, SAVE: 9, ARP: 10, SEQ: 11, PLAY: 12 }, E = { K1: 2, K2: 3, K3: 4, K4: 5, PRESETS: 6 };
const RATIO = [[3, 2], [3, 1], [3, 4], [4, 3], [5, 2], [5, 4], [7, 4]];
function boot(mod = NEW, saved) {
  const z = mod === NEW ? P.bootCH(mod, saved) : P.boot(mod, saved), { X, render, tap, turn, out, now } = z;
  const mkv = () => z.go("TUPL");
  // on MKV: part p (1..4), RATIO index, CHANCE and STAY 0..31
  const set = (p, r, c, s) => { turn(E.K1, -9); turn(E.K1, p - 1); turn(E.K2, -9); turn(E.K2, r); turn(E.K3, -40); turn(E.K3, c); turn(E.K4, -40); turn(E.K4, s); };
  const off = () => { for (let p = 1; p < 5; p++) set(p, 0, 0, 0); };
  const play = (n) => { out.length = 0; tap(B.PLAY); render(n); tap(B.PLAY); render(4800); return out.slice(); };
  const store = () => { tap(B.SAVE); tap(B.SAVE); render(44100 * 3); return new Uint8Array(X.memory.buffer, X.web_store(), X.web_store_len()).slice(); };
  return { X, render, tap, turn, mkv, set, off, play, store, out, now, isCH: z.isCH };
}
const ons = (o, ch) => o.filter((m) => m[1] === (0x90 | ch) && m[3] > 0);
const times = (o, ch, t0) => [...new Set(ons(o, ch).map((m) => m[0]))].map((x) => (x - t0) / BEAT);
const key = (m) => m.join();
const near = (x, y) => Math.abs(x - y) < 0.02;
// a part's onsets in the span [a, a + m) beats: exactly n even ones?
const even = (ts, a, m, n) => { const w = ts.filter((x) => x > a - 0.02 && x < a + m - 0.02); return w.length === n && w.every((x, i) => near(x, a + i * m / n)); };
// the clock's first tick is a little late: a time line from part 4 or 2's later steps
const zero = (o, ch) => { const a = ons(o, ch).map((m) => m[0]); let best = 0, bn = -1; for (const c of a.slice(1, 12)) { const n = a.filter((x) => { const r = (x - c) / (BEAT / 4); return Math.abs(r - Math.round(r)) < 0.02; }).length; if (n > bn) bn = n, best = c; } const first = a[0]; return best - Math.round((best - first) / (BEAT / 4)) * (BEAT / 4); };

{ // the factory's first memory: part 1 goes to 3:2 and back, the rest exactly as without
  const A = boot(), C = boot(); C.mkv(); C.off(); A.mkv(); A.off(); A.set(1, 0, 9, 12);
  const a = A.play(BAR * 32), c = C.play(BAR * 32), t0a = zero(a, 3), t0c = zero(c, 3);
  const rel = (o, ch, t0) => ons(o, ch).map((m) => Math.round((m[0] - t0) / 64) + ":" + m[2] + ":" + m[3]);
  for (const ch of [1, 2, 3]) {
    const x = ons(a, ch), y = ons(c, ch);
    check(x.length === y.length && x.every((m, i) => m[2] === y[i][2] && m[3] === y[i][3] && Math.abs(m[0] - t0a - y[i][0] + t0c) < 64), `part ${ch + 1}: every note as with CHANCE 0 (${x.length})`);
  }
  const ta = times(a, 0, t0a); let figs = [], own = 0, bad = [];
  for (let h = 1; h < 63; h++) { // each half bar: its own eight sixteenths, note for note, or three even hits
    const span = (o, t0) => ons(o, 0).filter((m) => (m[0] - t0) / BEAT > h * 2 - 0.02 && (m[0] - t0) / BEAT < h * 2 + 1.98);
    const x = span(a, t0a), y = span(c, t0c);
    if (x.length === y.length && x.every((m, i) => m[2] === y[i][2])) own++;
    else if (even(ta, h * 2, 2, 3) && x[0][2] === y[0][2]) figs.push(h);
    else bad.push(h);
  }
  check(!bad.length && figs.length > 4 && own > 20, `part 1: ${own} half bars its own steps, back in place each time, ${figs.length} are 3 hits in 2 beats (half bars ${figs.join(" ")})${bad.length ? " BAD " + bad : ""}`);
}
for (let r = 0; r < 7; r++) { // each RATIO, all the time: n even hits in m beats, inside the bar
  const [n, m] = RATIO[r], z = boot(); z.mkv(); z.off(); z.set(1, r, 31, 31);
  const o = z.play(BAR * 5), ts = times(o, 0, zero(o, 3)), at = []; for (let b = 0; b + m <= 4; b += m) at.push(b);
  check([1, 2, 3].every((bar) => at.every((b) => even(ts, bar * 4 + b, m, n))), `${n}:${m}: ${n} even hits in ${m} beat${m > 1 ? "s" : ""}, ${at.length} a bar`);
}
{ // CHANCE and STAY are the chain's two numbers; the drums as the part
  const z = boot(); z.mkv(); z.off(); z.tap(B.GLO); z.turn(E.K1, 127); // GLOBAL: 240 BPM; MKV again
  z.mkv(); z.set(1, 0, 8, 22);
  const o = z.play(BAR / 2 * 330).map((m) => [m[0] * 2, m[1], m[2], m[3]]), ts = times(o, 0, zero(o, 3)), st = [];
  for (let h = 1; h < 655; h++) st.push(even(ts, h * 2, 2, 3) ? 1 : 0);
  let n0 = 0, up = 0, n1 = 0, stay = 0;
  for (let i = 1; i < st.length; i++) if (st[i - 1]) n1++, stay += st[i]; else n0++, up += st[i];
  check(Math.abs(up / n0 - 0.25) < 0.08 && Math.abs(stay / n1 - 0.70) < 0.11, `CHANCE 25 % and STAY 70 %: in ${st.length} half bars ${(100 * up / n0).toFixed(0)} % go, ${(100 * stay / n1).toFixed(0)} % stay`);
}
{ // MIX: more than one ratio
  const z = boot(); z.mkv(); z.off(); z.set(1, 7, 31, 31);
  const o = z.play(BAR * 33), ts = times(o, 0, zero(o, 3)), seen = new Set();
  for (let bar = 1; bar < 32; bar++) for (const [n, m] of RATIO) for (let b = 0; b + m <= 4; b += m) if (even(ts, bar * 4 + b, m, n)) seen.add(n + ":" + m);
  check(seen.size >= 5, `MIX: ${[...seen].join(" ")}`);
}
{ // the keys F G A B: a figure once in part 1..4 at the next place, on and on while held; CC 23..26 as well
  const run = (f, ch) => { const z = boot(); z.mkv(); z.off(); z.out.length = 0; z.tap(B.PLAY); z.render(BAR * 1.1); f(z); z.render(BAR * 3); return times(z.out, ch, zero(z.out, 3)); };
  const count = (ts) => { let n = []; for (let h = 1; h < 9; h++) if (even(ts, h * 2, 2, 3)) n.push(h); return n; };
  const once = count(run((z) => { z.X.web_keys(1 << 0); z.render(3200); z.X.web_keys(0); }, 0));
  check(once.join() === "3", `key F: one figure in part 1, from the next half bar (${once})`);
  const held = count(run((z) => { z.X.web_keys(1 << 0); z.render(BAR * 1.2); z.X.web_keys(0); }, 0));
  check(held.join() === "3,4", `held: on and on until let go (${held})`);
  const cc = count(run((z) => { z.X.web_midi_in(0xb0, 23, 127); z.render(3200); z.X.web_midi_in(0xb0, 23, 0); }, 0));
  check(cc.join() === "3", "CC 23: the same");
  const b = boot(); b.mkv(); b.off(); b.out.length = 0; b.tap(B.PLAY); b.render(BAR * 1.1); b.X.web_keys(1 << 6); b.render(3200); b.X.web_keys(0); b.render(BAR * 2);
  const td = times(b.out, 3, zero(b.out, 1)); check(even(td, 6, 2, 3), "key B: the drums too, three hits without the pattern's rests");
}
{ // SYNC EXT: figures from another clock's ticks, at 100 BPM
  const z = boot(); z.mkv(); z.off(); z.set(1, 0, 31, 31); z.tap(B.HOME); z.tap(B.GLO); z.turn(E.K2, 1);
  z.out.length = 0; z.X.web_midi_in(0xfa, 0, 0); const f = z.now();
  for (let i = 0; i < 24 * 24; i++) { z.X.web_midi_in(0xf8, 0, 0); z.render(f + (i + 1) * 1102.5 - z.now()); }
  const ts = times(z.out.map((m) => [m[0] / 1.2, m[1], m[2], m[3]]), 0, f / 1.2), g = ts.slice(4).map((x, i) => x - ts[i + 3]);
  check(g.length > 20 && g.every((x) => Math.abs(x - 2 / 3) < 0.03), `SYNC EXT at 100 BPM: 3 hits in 2 beats of the clock coming in (${g.length} steps of ${(g.reduce((x, y) => x + y, 0) / g.length).toFixed(3)} beat)`);
}
for (let p = 1; p < 8; p++) { // the other factory memories: figures soon, and the drums on the grid
  const z = boot(); z.turn(E.PRESETS, p); const o = z.play(BAR * 12), t0 = zero(o, 3), d = times(o, 3, t0).slice(1);
  const off = [0, 1, 2].map((c) => times(o, c, t0).slice(1).filter((x) => Math.abs(x * 8 - Math.round(x * 8)) >= 0.12)), first = Math.min(...off.flat());
  check(d.every((x) => Math.abs(x * 8 - Math.round(x * 8)) < 0.12) && first < 24, `memory ${p + 1}: the first figure in bar ${Math.floor(first / 4) + 1}, the drums straight on (part 1 ${off[0].length}, 2 ${off[1].length}, 3 ${off[2].length} hits off the grid in 12 bars)`);
}
{ // a figure in the middle when it is stopped: every note let go; started again: from the beat
  const z = boot(); z.mkv(); z.off(); z.set(1, 0, 31, 31); z.set(3, 3, 31, 31);
  const o = z.play(BAR * 1.3), on = [0, 1, 2, 3].map((c) => ons(o, c).length - o.filter((m) => m[1] === (0x80 | c)).length);
  check(on.every((x) => x === 0), "stopped in a figure: every note let go");
}
{ // X-Y, the snapshots, SAVE
  const figs = (z) => { const o = z.play(BAR * 12), ts = times(o, 0, zero(o, 3)); let n = 0; for (let h = 1; h < 23; h++) n += even(ts, h * 2, 2, 3); return n; };
  const y = (v) => { const z = boot(); z.X.web_midi_in(0xb0, 17, v); z.render(441); return figs(z); };
  const lo = y(0), mid = y(64), hi = y(127);
  check(lo === 0 && mid > 0 && hi > mid && hi >= 10, `Y moves part 1's CHANCE: ${lo} / ${mid} / ${hi} of 22 half bars`);
  const s = (i) => { const z = boot(); z.tap(B.ARP); z.tap(B.ARP); z.tap(B.ARP); z.X.web_midi_in(0xc0, 15 + i, 0); z.render(4410); return figs(z); };
  const s2 = s(2), s4 = s(4); check(s2 === 0 && s4 > mid, `snapshot 2 has none, 4 many (${s2} / ${s4})`);
  const z = boot(); z.mkv(); z.off(); z.set(1, 0, 31, 31); z.set(2, 6, 17, 29);
  z.X.web_buttons(8); z.render(1600); z.tap(B.HOME); z.X.web_buttons(0); z.render(1600);
  const oct = () => Buffer.from(new Uint8Array(z.X.memory.buffer, z.X.web_fb(), 240 * 2 * 62)).toString("hex");
  const px = (q) => Buffer.from(new Uint8Array(q.X.memory.buffer, q.X.web_fb() + 240 * 2 * 178, 240 * 2 * 54)).toString("hex");
  z.mkv(); z.turn(E.K1, -9); z.turn(E.K1, 1); const was = px(z), st = z.store();
  const w = boot(NEW, st); w.mkv(); w.turn(E.K1, 1);
  check(px(w) === was, `SAVE, power off and on: part 2's 7:4, 54 %, 93 % again (${st.length} of 12276 bytes)`);
  check(figs(w) === 22, "and part 1's 3:2 all the time");
}
if (OLD) {
  const notes = (mod, p) => { const z = boot(mod); if (p) z.turn(E.PRESETS, p); if (mod === NEW) { z.mkv(); z.off(); } const o = z.play(BAR * 8).filter((m) => (m[1] & 0xf0) === 0x90 && m[3]); return o.map((m) => [m[0] - o[0][0], m[1], m[2], m[3]]); };
  const same = [0, 1, 2, 3, 4, 5, 6, 7].map((p) => { const a = notes(OLD, p), b = notes(NEW, p); return a.length === b.length && a.every((m, i) => m[1] === b[i][1] && m[2] === b[i][2] && m[3] === b[i][3] && Math.abs(m[0] - b[i][0]) <= 256); });
  check(same.every(Boolean), `CHANCE 0: all eight memories note for note as N 0.2 (${same.map(Number).join(" ")})`);
  const z = boot(OLD); z.turn(E.K2, -30); const st = z.store(), dens = ons(z.play(BAR * 8), 0).length;
  const w = boot(NEW, st), v = w.play(BAR * 8), n = times(v, 0, zero(v, 3));
  check(ons(v, 0).length === dens && !n.some((x) => Math.abs(x * 4 - Math.round(x * 4)) > 0.1), `a store of 0.2 (${st.length} bytes): the edited memory as it was, no figures`);
  w.turn(E.PRESETS, 1); const o = w.play(BAR * 16), t2 = times(o, 0, zero(o, 3)); let f = 0; for (let h = 1; h < 31; h++) f += even(t2, h * 2, 2, 3);
  check(f > 0, `an untouched one: the new factory memory, with figures (${f})`);
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
