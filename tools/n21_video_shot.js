// VAR, VAR MOVES, COND, CYC: 0.20 above, 0.21 below:  tools/test.sh n21_video_shot.js build/shots/n-0.21-video.png
const { boot, sheet, B, E } = require("./panel.js"), OLD = __dirname + "/../build/old/n-0.20.wasm", L = [];
for (const F of [OLD, process.argv[2]]) for (const [p, m] of [["VAR", 1], ["MOVE", 1], ["COND", 7], ["CYC", 7]]) { const z = boot(F); z.X.web_midi_in(0xc0, m, 0); z.render(8820); if (p === "MOVE" && F !== OLD) { z.go(p); z.turn(E.K1, 3); z.turn(E.K4, -8); z.turn(E.K1, -3); } z.tap(B.PLAY); z.render(44100 * 7); z.go(p); z.render(44100); L.push(z.fb()); }
sheet(process.argv[3], L, 4, 2);
