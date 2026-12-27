// how much each factory memory keeps changing: of 64 bars, how many differ from every one before, a part each and together
//   tools/test.sh demo_change.js [OLD.wasm]
const { boot, B } = require("./panel.js");
for (const f of [process.argv[3], process.argv[2]].filter(Boolean)) for (const m of [0, 1, 4]) {
  const z = boot(f); if (m) z.X.web_midi_in(0xc0, m, 0); z.render(8820); z.out.length = 0; const t0 = z.now(); z.tap(B.PLAY); z.render(88200 * 64);
  const bars = Array.from({ length: 64 }, () => [[], [], [], []]);
  for (const o of z.out) if ((o[1] & 0xf0) === 0x90 && o[3]) { const b = Math.floor((o[0] - t0 - 60) / 88200); if (b >= 0 && b < 64) bars[b][o[1] & 15].push(Math.round((o[0] - t0) % 88200 / 1837) + ":" + o[2]); }
  const uniq = (g) => new Set(bars.map(g)).size;
  console.log(f.split("/").pop(), "memory", m + 1, "parts", [0, 1, 2, 3].map((t) => uniq((b) => b[t].join())).join(" "), "together", uniq((b) => b.join("|")), " notes a bar, 8 bars each:", [0, 1, 2, 3, 4, 5, 6, 7].map((k) => [0, 1, 2, 3].map((t) => bars.slice(k * 8, k * 8 + 8).reduce((n, b) => n + b[t].length, 0) / 8 | 0).join("/")).join(" "));
}
