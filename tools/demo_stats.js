// The factory memories, each part by itself and all together: levels, how much is soft-clipped, notes a second.
//   node demo_stats.js firmware.wasm [OUTDIR for a wav of each]
const fs = require("fs");
const mod = new WebAssembly.Module(fs.readFileSync(process.argv[2])), OUT = process.argv[3], SR = 44100, FULL = 32767 / 65536;
function run(p, solo, secs = 16) {
  const X = new WebAssembly.Instance(mod, {}).exports, r = (n, L, R) => { for (let d = 0; d < n; d += 64) { X.web_render(64); if (L) { L.set(new Float32Array(X.memory.buffer, X.web_out_l(), 64), d); R.set(new Float32Array(X.memory.buffer, X.web_out_r(), 64), d); } } };
  X.web_master(1023); X.web_boot(); r(120000); if (p) { X.web_encoder(6, p); r(4416); }
  if (solo >= 0) { X.web_keys([0, 2, 4, 6].reduce((m, k, t) => t === solo ? m : m | 1 << k, 0)); r(2240); X.web_keys(0); r(2240); } // the others muted
  while (X.web_midi_out() >= 0);
  X.web_buttons(1 << 12); r(2240); X.web_buttons(0);
  const n = SR * secs - SR * secs % 64, L = new Float32Array(n), R = new Float32Array(n), c = [0, 0, 0, 0];
  for (let d = 0; d < n; d += 64) { X.web_render(64); L.set(new Float32Array(X.memory.buffer, X.web_out_l(), 64), d); R.set(new Float32Array(X.memory.buffer, X.web_out_r(), 64), d); for (let v; (v = X.web_midi_out()) >= 0;) if ((v & 0xf0) === 0x90 && v >> 16) c[v & 15]++; }
  let pk = 0, s = 0, hot = 0; for (let i = 0; i < n; i++) { const a = Math.max(Math.abs(L[i]), Math.abs(R[i])); pk = Math.max(pk, a); s += (L[i] ** 2 + R[i] ** 2) / 2; hot += a > FULL * 0.8; }
  return { pk: 20 * Math.log10(pk / FULL + 1e-9), rms: 10 * Math.log10(s / n / FULL ** 2 + 1e-9), hot: 100 * hot / n, c: c.map((v) => (v / secs).toFixed(1)), L, R };
}
for (let p = 0; p < 8; p++) {
  const st = [0, 1, 2, 3].map((t) => run(p, t, 12)), m = run(p, -1, 24);
  console.log(`${p + 1}  parts rms ${st.map((x) => x.rms.toFixed(0)).join(" ")}  peak ${st.map((x) => x.pk.toFixed(0)).join(" ")}  | all rms ${m.rms.toFixed(1)} peak ${m.pk.toFixed(1)} clipped ${m.hot.toFixed(2)} %  notes/s ${m.c.join(" ")}`);
  if (OUT) { const b = Buffer.alloc(44 + m.L.length * 4); b.write("RIFF", 0); b.writeUInt32LE(36 + m.L.length * 4, 4); b.write("WAVEfmt ", 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(2, 22); b.writeUInt32LE(SR, 24); b.writeUInt32LE(SR * 4, 28); b.writeUInt16LE(4, 32); b.writeUInt16LE(16, 34); b.write("data", 36); b.writeUInt32LE(m.L.length * 4, 40); const q = (v) => Math.max(-32768, Math.min(32767, Math.round(v / FULL * 32767))); for (let i = 0; i < m.L.length; i++) { b.writeInt16LE(q(m.L[i]), 44 + i * 4); b.writeInt16LE(q(m.R[i]), 46 + i * 4); } fs.writeFileSync(`${OUT}/demo-${p + 1}.wav`, b); }
}
