// The factory memories, only PLAY pressed: each part's level alone and all together (dBFS), notes a second every 8 bars, how much of the
// time nothing begins for a quarter of a second, how the sounding notes stand to each other, how many bars are like none before.
//   tools/test.sh demo_report.js [SECONDS OUTDIR (a wav of each)]
const fs = require("fs"), { boot, B, MUTE } = require("./panel.js");
const F = process.argv[2], SECS = +process.argv[3] || 96, OUT = process.argv[4], SR = 44100, FULL = 32767 / 65536, IV = ["1", "b2", "2", "b3", "3", "4", "#4"];
function run(m, solo, secs, keep) {
  const z = boot(F), X = z.X; if (m) { X.web_midi_in(0xc0, m, 0); z.render(8820); }
  if (solo >= 0) { X.web_keys([0, 1, 2, 3].reduce((a, t) => t === solo ? a : a | 1 << MUTE[t], 0)); z.render(1600); X.web_keys(0); z.render(1600); }
  z.out.length = 0; X.web_buttons(1 << B.PLAY); z.render(1600); X.web_buttons(0);
  const n = SR * secs - SR * secs % 64, L = keep ? new Float32Array(n) : null, R = keep ? new Float32Array(n) : null, t0 = z.now() - 1600; let pk = 0, s = 0, hot = 0, d = 0;
  for (; d < n; d += 16) { z.render(16); const l = new Float32Array(X.memory.buffer, X.web_out_l(), 16), r = new Float32Array(X.memory.buffer, X.web_out_r(), 16);
    for (let i = 0; i < 16; i++) { const a = Math.max(Math.abs(l[i]), Math.abs(r[i])); pk = Math.max(pk, a); s += (l[i] ** 2 + r[i] ** 2) / 2; hot += a > FULL * 0.8; } if (keep) { L.set(l, d); R.set(r, d); } }
  return { pk: 20 * Math.log10(pk / FULL + 1e-9), rms: 10 * Math.log10(s / n / FULL ** 2 + 1e-9), hot: 100 * hot / n, L, R, t0, ev: z.out.map((o) => [o[0] - t0, o[1], o[2], o[3]]) };
}
for (let m = 0; m < 8; m++) {
  const st = [0, 1, 2, 3].map((t) => run(m, t, 24)), a = run(m, -1, SECS, !!OUT), on = a.ev.filter((e) => (e[1] & 0xf0) === 0x90 && e[3]);
  console.log(`\n${m + 1} level each ${st.map((x) => x.rms.toFixed(0)).join(" ")} together ${a.rms.toFixed(1)} peak ${a.pk.toFixed(1)} near clipping ${a.hot.toFixed(2)} %`);
  const w = []; for (let k = 0; k < SECS / 16; k++) w.push([0, 1, 2, 3].map((t) => (on.filter((e) => (e[1] & 15) === t && e[0] >= k * 16 * SR && e[0] < (k + 1) * 16 * SR).length / 16).toFixed(1)).join("/"));
  console.log("  notes/s in 8 bars each:", w.join("  "));
  const at = [...new Set(on.map((e) => Math.round(e[0] / 64)))].map((x) => x * 64 / SR); let gap = 0; at.push(SECS); for (let i = 1; i < at.length; i++) gap += Math.max(0, at[i] - at[i - 1] - 0.25);
  const h = [0, 0, 0, 0, 0, 0, 0], held = new Map(); let bad = 0;
  for (const e of a.ev) { const t = e[1] & 15, k = t + ":" + e[2]; if (t > 2) continue; if ((e[1] & 0xf0) === 0x90 && e[3]) { for (const [q, v] of held) { const [u, n] = q.split(":").map(Number); if (e[0] - v < SR * 0.6) { const i = Math.abs(n - e[2]) % 12; h[Math.min(i, 12 - i)]++; if (Math.abs(n - e[2]) === 1) bad++; } } held.set(k, e[0]); } else held.delete(k); }
  const sum = h.reduce((x, y) => x + y, 0) || 1; console.log("  gaps", (100 * gap / SECS).toFixed(0) + " %", " together:", h.map((v, i) => IV[i] + " " + (100 * v / sum).toFixed(0)).join("  "), " semitones side by side", bad);
  const bars = Array.from({ length: Math.floor(SECS / 2) }, () => []); for (const e of on) { const b = Math.floor((e[0] + 200) / 88200); if (b >= 0 && b < bars.length) bars[b].push((e[1] & 15) + ":" + e[2] + ":" + Math.round((e[0] % 88200) / 900)); } console.log("  bars unlike any before:", new Set(bars.map((b) => b.join())).size, "of", bars.length, " range", [0, 1, 2].map((t) => { const n = on.filter((e) => (e[1] & 15) === t).map((e) => e[2]); return Math.min(...n) + "-" + Math.max(...n); }).join(" "));
  if (OUT) { const n = a.L.length, b = Buffer.alloc(44 + n * 4); b.write("RIFF", 0); b.writeUInt32LE(36 + n * 4, 4); b.write("WAVEfmt ", 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(2, 22); b.writeUInt32LE(SR, 24); b.writeUInt32LE(SR * 4, 28); b.writeUInt16LE(4, 32); b.writeUInt16LE(16, 34); b.write("data", 36); b.writeUInt32LE(n * 4, 40); const q = (v) => Math.max(-32768, Math.min(32767, Math.round(v / FULL * 32767))); for (let i = 0; i < n; i++) { b.writeInt16LE(q(a.L[i]), 44 + i * 4); b.writeInt16LE(q(a.R[i]), 46 + i * 4); } fs.writeFileSync(`${OUT}/n14-${m + 1}.wav`, b); }
}
