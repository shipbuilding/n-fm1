// N 0.18's CYC and VAR:  tools/test.sh n18_shot.js build/shots/n-0.18-screens.png
const { boot, sheet, B, E } = require("./panel.js"), F = process.argv[2], L = [];
const mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); }, dest = (z, k, n) => z.shift(() => { for (let i = 0; i < n; i++) z.keys(k); });
const z = boot(F); mem(z, 1); z.go("CYC"); z.render(4410); L.push(z.fb());
dest(z, 1, 1); dest(z, 3, 3); z.turn(E.K4, 2); z.keys(3); z.keys(11); z.turn(E.K3, 5); z.keys(1); z.tap(B.PLAY); z.render(88200 * 2 + 3000); L.push(z.fb());
z.X.web_buttons(1 << B.SEL); z.render(3200); L.push(z.fb()); z.X.web_buttons(0); z.render(1600); z.part(); z.render(40000); L.push(z.fb());
dest(z, 5, 1); z.shift(() => z.keys(26)); z.render(1600); z.X.web_buttons(1 << B.SEL); z.render(3200); L.push(z.fb()); z.X.web_buttons(0); z.render(1600); z.go("VAR"); z.render(4410); L.push(z.fb());
sheet(process.argv[3], L, 3, 2);
