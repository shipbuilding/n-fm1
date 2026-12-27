// N's DRUMS: the kit on part 4 (the keys), its knobs, its choke, and the factory beats.
//   node drum_test.js firmware.wasm [OUTDIR for a wav of each drum and each beat]
const fs = require("fs");
const mod = new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const OUT = process.argv[3], SR = 44100, FULL = 32767 / 65536;
let fails = 0;
const check = (ok, msg) => { console.log(ok ? "ok  " : "FAIL", msg); if (!ok) fails++; };
const B = { OCTDN: 0, SEL: 3, EDIT: 6, SAVE: 9, PLAY: 12 }, ENC = { SELECT: 0, K1: 2, K2: 3, K3: 4, PRESETS: 6 };
const KIT = ["BD", "RS", "SD", "CP", "MA", "LT", "CH", "MT", "CB", "HT", "OH", "CY"];
const keyOf = (d) => (KIT.indexOf(d) - 53 + 120) % 12; // the lowest key of that drum
function boot(store) {
  const X = new WebAssembly.Instance(mod, {}).exports;
  const out = [];
  let t = 0;
  if (store) { new Uint8Array(X.memory.buffer, X.web_store(), store.length).set(store); X.web_store_set_len(store.length); }
  X.web_master(1023);
  const render = (n) => {
    n = Math.round(n);
    const L = new Float32Array(n), R = new Float32Array(n);
    for (let d = 0; d < n;) {
      const m = Math.min(64, n - d);
      X.web_render(m); t += m;
      L.set(new Float32Array(X.memory.buffer, X.web_out_l(), m), d); R.set(new Float32Array(X.memory.buffer, X.web_out_r(), m), d);
      d += m;
      for (let v; (v = X.web_midi_out()) >= 0;) out.push([t, v & 255, (v >> 8) & 127, (v >> 16) & 127]);
    }
    return [L, R];
  };
  const tap = (b) => { X.web_buttons(1 << b); render(2205); X.web_buttons(0); render(2205); };
  const shift = (b) => { X.web_buttons(1 << B.SEL); render(2205); X.web_buttons((1 << B.SEL) | (1 << b)); render(2205); X.web_buttons(0); render(4410); };
  const turn = (e, n) => { X.web_encoder(e, n); render(4410); };
  const hit = (ds, secs) => { X.web_keys([].concat(ds).reduce((m, d) => m | (1 << keyOf(d)), 0)); const a = render(2205); X.web_keys(0); const b = render(secs * SR - 2205); return a.map((v, i) => { const o = new Float32Array(v.length + b[i].length); o.set(v); o.set(b[i], v.length); return o; }); };
  X.web_boot(); render(SR * 2.7);
  return { X, render, tap, shift, turn, hit, out };
}
const { old1, old13 } = require("./panel.js"); // (this N's own memories: demo_test.js)
const kit = () => { const F = boot(old1()); F.shift(B.OCTDN); F.tap(B.EDIT); return F; }; // part 4, the SND page
const peak = (x) => x.reduce((m, v) => Math.max(m, Math.abs(v)), 0);
const rms = (x, a = 0, b = x.length) => { let s = 0; for (let i = a | 0; i < (b | 0); i++) s += x[i] * x[i]; return Math.sqrt(s / Math.max(1, (b | 0) - (a | 0))); };
const db = (v) => 20 * Math.log10(v / FULL + 1e-9);
const len = (x) => { const w = 441; let m = 0, e = []; for (let i = 0; i + w <= x.length; i += w) { e.push(rms(x, i, i + w)); m = Math.max(m, e[e.length - 1]); } let l = 0; e.forEach((v, i) => { if (v > m / 100) l = i; }); return (l + 1) * 10; }; // ms to -40 dB
function mag(x, f, a, n) { let c = 0, s = 0; for (let i = 0; i < n; i++) { const w = 0.5 - 0.5 * Math.cos(2 * Math.PI * i / n), v = (x[a + i] || 0) * w, p = 2 * Math.PI * f * i / SR; c += v * Math.cos(p); s += v * Math.sin(p); } return Math.hypot(c, s) / n; }
const pitch = (x, lo, hi, a, n) => { let bf = 0, bm = 0; for (let f = lo; f <= hi; f *= 1.01) { const m = mag(x, f, a, n); if (m > bm) bm = m, bf = f; } return bf; };
const centroid = (x) => { let a = 0, b = 0; for (let f = 40; f < 20000; f *= 1.06) { const m = mag(x, f, 0, 4096) ** 2 * f; a += m * f; b += m; } return a / b; };
function wav(name, [L, R]) {
  if (!OUT) return;
  const b = Buffer.alloc(44 + L.length * 4);
  b.write("RIFF", 0); b.writeUInt32LE(36 + L.length * 4, 4); b.write("WAVEfmt ", 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(2, 22); b.writeUInt32LE(SR, 24); b.writeUInt32LE(SR * 4, 28); b.writeUInt16LE(4, 32); b.writeUInt16LE(16, 34); b.write("data", 36); b.writeUInt32LE(L.length * 4, 40);
  const q = (v) => Math.max(-32768, Math.min(32767, Math.round(v / FULL * 32767)));
  for (let i = 0; i < L.length; i++) { b.writeInt16LE(q(L[i]), 44 + i * 4); b.writeInt16LE(q(R[i]), 46 + i * 4); }
  fs.writeFileSync(OUT + "/" + name, b);
}
// ---- each drum by itself
const F = kit(), D = {};
for (const d of KIT) {
  const [L, R] = F.hit(d, 4), m = L.map((v, i) => (v + R[i]) / 2);
  D[d] = { L, R, m, pk: Math.max(peak(L), peak(R)), len: len(m), c: centroid(m) };
  console.log(`     ${d}  peak ${db(D[d].pk).toFixed(1)} dB  rms(100 ms) ${db(rms(m, 0, 4410)).toFixed(1)}  to -40 dB ${D[d].len} ms  centroid ${D[d].c.toFixed(0)} Hz`);
  wav(`drum-${d}.wav`, [L, R]);
}
check(KIT.every((d) => D[d].m.every(Number.isFinite) && db(D[d].pk) > -24 && db(D[d].pk) < -1), "all twelve sound, between -24 and -1 dBFS");
check(KIT.every((d) => rms(D[d].m, 3.9 * SR) < 1e-5), "and all fall silent by themselves");
const bd = pitch(D.BD.m, 30, 200, 6000, 16384), lt = pitch(D.LT.m, 50, 400, 3000, 8192), mt = pitch(D.MT.m, 50, 400, 3000, 8192), ht = pitch(D.HT.m, 50, 400, 3000, 8192);
check(Math.abs(bd - 49) < 3, `BD settles near 49 Hz (${bd.toFixed(1)})`);
check(lt < mt && mt < ht, `toms: LT ${lt.toFixed(0)} < MT ${mt.toFixed(0)} < HT ${ht.toFixed(0)} Hz`);
check(["CH", "OH", "CY", "MA"].every((d) => D[d].c > 5000) && D.BD.c < 300, "hats, cymbal and maracas are high, the kick low");
check(D.CH.len * 2 < D.OH.len && D.OH.len < D.CY.len, `CH ${D.CH.len} < OH ${D.OH.len} < CY ${D.CY.len} ms`);
{ // together, and the choke
  const [L] = F.hit(["BD", "SD", "CH"], 2);
  check(mag(L, 49, 6000, 8192) > mag(D.SD.L, 49, 6000, 8192) * 5 && rms(L, 0, 2205) > rms(D.BD.L, 0, 2205), "three keys at once: three drums");
  F.X.web_keys(1 << keyOf("OH")); F.render(1764); F.X.web_keys(0); F.render(441);
  F.X.web_keys(1 << keyOf("CH")); const [c] = F.render(SR); F.X.web_keys(0); F.render(SR);
  check(rms(c, 0.15 * SR, 0.25 * SR) < rms(D.OH.L, 0.2 * SR, 0.3 * SR) / 4, "CH stops OH");
}
{ // TUNE and DECAY
  F.turn(ENC.K1, 127); const [hi] = F.hit("BD", 3); F.turn(ENC.K1, -63); F.turn(ENC.K1, -400);
  const [lo] = F.hit("BD", 3); const a = pitch(hi, 30, 200, 6000, 16384), b = pitch(lo, 15, 200, 6000, 16384);
  check(a > 90 && a < 102 && b > 22 && b < 28, `TUNE: BD ${b.toFixed(1)} .. ${a.toFixed(1)} Hz, an octave each way`);
  F.turn(ENC.K1, 64); F.turn(ENC.K2, 400); const lg = len(F.hit("BD", 6)[0]); F.turn(ENC.K2, -400); const sh = len(F.hit("BD", 3)[0]);
  check(lg > D.BD.len * 2 && sh < D.BD.len / 2, `DECAY: BD to -40 dB in ${sh} .. ${lg} ms`);
}
{ // SELECT away from DRUMS and back: the kit's settings, and each other part's own sound
  const G = boot(); G.tap(B.EDIT);
  const px = () => Buffer.from(new Uint8Array(G.X.memory.buffer, G.X.web_fb() + 240 * 2 * 178, 240 * 2 * 54)).toString("hex");
  const was = px(); G.turn(ENC.SELECT, -1); const dr = px(); G.turn(ENC.SELECT, 1);
  check(was !== dr && px() === was, "SELECT to DRUMS and back: the sound's knobs are as they were");
}
// ---- the factory beats
let old = 0;
for (let p = 0; p < 8; p++) {
  const G = boot(old13()); if (p) G.turn(ENC.PRESETS, p); G.out.length = 0;
  G.tap(B.PLAY); const [L, R] = G.render(SR * 8); G.tap(B.PLAY);
  wav(`beat-${p + 1}.wav`, [L, R]);
  const on = G.out.filter((m) => m[1] === 0x93 && m[3] > 0), pk = Math.max(peak(L), peak(R));
  check(on.length > 15 && on.every((m) => m[2] >= 36 && m[2] < 48), `memory ${p + 1}: part 4 a beat (${on.length} hits in 8 s: ${[...new Set(on.map((m) => KIT[m[2] - 36]))].join(" ")}), peak ${db(pk).toFixed(1)} dBFS`);
  if (pk > FULL * 1.0001 || ![0, 1, 2].every((c) => G.out.some((m) => m[1] === (0x90 | c)))) check(false, "  within full scale, the other parts too");
}
// ---- a store of N 0.1 (argv[4]: its wasm): untouched memories get the drums, an edited one stays
if (process.argv[4]) {
  const O = new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(process.argv[4])), {}).exports;
  const r = (n) => { for (let d = 0; d < n; d += 64) O.web_render(64); }, tap = (b) => { O.web_buttons(1 << b); r(2205); O.web_buttons(0); r(4410); };
  O.web_boot(); r(SR * 2.7); O.web_encoder(ENC.K2, -5); r(4410); tap(B.SAVE); tap(B.SAVE); r(SR * 6);
  const G = boot(new Uint8Array(O.memory.buffer, O.web_store(), O.web_store_len()).slice());
  const play = () => { G.out.length = 0; G.tap(B.PLAY); G.render(SR * 3); G.tap(B.PLAY); return G.out.filter((m) => m[1] === 0x93 && m[3] > 0).map((m) => m[2]); };
  const a = play(); G.turn(ENC.PRESETS, 1); const b = play();
  check(a.length && a.every((n) => n >= 60), "a 0.1 store, memory 1 edited: still its chip figure");
  check(b.length && b.every((n) => n >= 36 && n < 48), "memory 2 untouched: drums");
}
console.log(fails ? fails + " FAILED" : "ALL PASSED");
