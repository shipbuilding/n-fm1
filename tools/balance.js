// The drums against the other parts, each memory: loudness (BS.1770 K-weighted, gated), whole and as a small speaker
// has it (nothing under 200 Hz); the whole mix: peak before the soft clip shows as "bent" (over 80 % of full scale).
//   node balance.js firmware.wasm
const fs = require("fs"), SR = 44100, FULL = 32767 / 65536, mod = new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const bq = (x, [b0, b1, b2, a1, a2]) => { const y = new Float32Array(x.length); let p = 0, q = 0, u = 0, v = 0; for (let i = 0; i < x.length; i++) { const o = b0 * x[i] + b1 * p + b2 * q - a1 * u - a2 * v; q = p; p = x[i]; v = u; u = o; y[i] = o; } return y; };
const hp = (f, Q) => { const K = Math.tan(Math.PI * f / SR), n = 1 + K / Q + K * K; return [1 / n, -2 / n, 1 / n, 2 * (K * K - 1) / n, (1 - K / Q + K * K) / n]; };
const shelf = (() => { const K = Math.tan(Math.PI * 1681.97 / SR), Q = 0.70718, Vh = 10 ** (3.99984 / 20), Vb = Vh ** 0.49966677, n = 1 + K / Q + K * K; return [(Vh + Vb * K / Q + K * K) / n, 2 * (K * K - Vh) / n, (Vh - Vb * K / Q + K * K) / n, 2 * (K * K - 1) / n, (1 - K / Q + K * K) / n]; })();
function lufs(LR, small) { const ch = LR.map((x) => { let y = bq(bq(x, shelf), hp(38.135, 0.50033)); if (small) y = bq(bq(y, hp(200, 0.54)), hp(200, 1.31)); return y; });
  const N = 17640, e = []; for (let i = 0; i + N <= ch[0].length; i += N / 4) { let s = 0; for (const c of ch) for (let j = i; j < i + N; j++) s += c[j] * c[j]; e.push(s / N / FULL ** 2); }
  const l = (v) => -0.691 + 10 * Math.log10(v + 1e-12), m = (a) => a.reduce((x, y) => x + y, 0) / (a.length || 1), g = e.filter((v) => l(v) > -70), r = l(m(g)) - 10; return l(m(g.filter((v) => l(v) > r))); }
function run(p, solo, secs) {
  const X = new WebAssembly.Instance(mod, {}).exports, r = (n) => { for (let d = 0; d < n; d += 64) X.web_render(64); };
  X.web_master(1023); X.web_boot(); r(120000); if (p) { X.web_encoder(6, p); r(4416); }
  if (solo) for (let t = 0; t < 4; t++) { if (!solo.includes(t)) { X.web_encoder(3, -400); r(4416); } X.web_buttons(8); r(2240); X.web_buttons(10); r(2240); X.web_buttons(8); r(500); X.web_buttons(0); r(2240); }
  X.web_buttons(1 << 12); r(2240); X.web_buttons(0);
  const n = SR * secs - SR * secs % 64, L = new Float32Array(n), R = new Float32Array(n); let pk = 0, hot = 0;
  for (let d = 0; d < n; d += 64) { X.web_render(64); L.set(new Float32Array(X.memory.buffer, X.web_out_l(), 64), d); R.set(new Float32Array(X.memory.buffer, X.web_out_r(), 64), d); }
  for (let i = 0; i < n; i++) { const a = Math.max(Math.abs(L[i]), Math.abs(R[i])) / FULL; pk = Math.max(pk, a); hot += a > 0.8; }
  return { l: lufs([L, R]), s: lufs([L, R], 1), pk: 20 * Math.log10(pk), hot: 100 * hot / n };
}
const f = (v) => v.toFixed(1).padStart(6); let A = 0, S = 0;
for (let p = 0; p < 8; p++) { const d = run(p, [3], 12), o = run(p, [0, 1, 2], 12), e = [0, 1, 2].map((t) => run(p, [t], 12)), m = run(p, null, 20); A += d.l - o.l; S += d.s - o.s;
  console.log(`${p + 1} drums ${f(d.l)} peak ${f(d.pk)} | CH1-3 together ${f(o.l)}, each ${e.map((x) => f(x.l)).join("")} | drums - rest ${f(d.l - o.l)}, small speaker ${f(d.s - o.s)} | all ${f(m.l)} peak ${f(m.pk)} bent ${m.hot.toFixed(2)} %`); }
console.log(`mean drums - rest ${f(A / 8)} LU, small speaker ${f(S / 8)}`);
