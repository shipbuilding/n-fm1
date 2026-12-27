// The README's screens and the hub's card, from the firmware itself:  tools/test.sh docs_shot.js docs
const { boot, sheet, B } = require("./panel.js"), out = process.argv[3], L = [];
for (const [p, m] of [["VAR", 1], ["MOVE", 1], ["PAT", 1], ["CYC", 1], ["COND", 6], ["SNAP", 1]]) {
  const z = boot(process.argv[2]);
  z.X.web_midi_in(0xc0, m, 0); z.render(8820); z.tap(B.PLAY); z.render(44100 * 7); z.go(p); z.render(44100); L.push(z.fb());
}
sheet(out + "/screens.png", L, 3, 2);
sheet(out + "/card.png", [L[0]], 1, 2); // VAR, 480 x 480
