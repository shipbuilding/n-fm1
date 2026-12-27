// SEQ's pages, then ARP's, each 0.19 above, 0.20 below:  tools/test.sh n20_shot.js build/shots/n-0.20-screens.png [build/shots/n-0.20-more.png]
const { boot, sheet, B, E } = require("./panel.js"), mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); }, OLD = __dirname + "/../build/old/n-0.19.wasm";
const four = (F, pages, m) => { const z = boot(F); mem(z, m); z.tap(B.PLAY); z.render(44100); if (m) { z.go("COND"); z.turn(E.K4, 1); z.render(44100 * 6); } return pages.map((p) => { z.go(p); z.render(44100); return z.fb(); }); };
const S = ["CYC", "PAT", "TOOLS", "TUPL"], A = ["COND", "MAP", "SNAP"];
sheet(process.argv[3], [...four(OLD, S, 0), ...four(process.argv[2], S, 0), ...four(OLD, A, 4), ...four(process.argv[2], A, 4)], 4, 2);
const L = [], dest = (z, k, n) => z.shift(() => { for (let i = 0; i < n; i++) z.keys(k); }), sh = (z) => { z.render(4410); L.push(z.fb()); };
{ const z = boot(process.argv[2]); mem(z, 1); z.go("CYC"); dest(z, 1, 1); dest(z, 3, 3); z.turn(E.K4, 2); z.keys(3); z.keys(11); z.turn(E.K3, 5); z.keys(1); z.tap(B.PLAY); z.render(88200 * 2 + 3000); sh(z); z.X.web_buttons(1 << B.SEL); z.render(3200); sh(z); z.X.web_buttons(0); z.render(1600); z.part(); dest(z, 5, 1); z.shift(() => z.keys(26)); sh(z); }
{ const z = boot(process.argv[2]); mem(z, 2); z.go("PAT"); z.part(2); z.shift(() => z.turn(E.SELECT, 1)); z.tap(B.OCTUP); sh(z); z.part(); sh(z); z.go("TOOLS"); sh(z); z.part(2); z.turn(E.K1, 3); sh(z); z.sbtn(B.REC); sh(z); z.tap(B.SAVE); z.render(8820); sh(z); z.go("TUPL"); z.keys(0); sh(z); z.go("OSC"); sh(z); z.go("CYC"); z.tap(B.SAVE); sh(z); }
{ const z = boot(process.argv[2]); mem(z, 0); z.go("COND"); sh(z); z.go("MAP"); z.turn(E.K2, 5); sh(z); z.go("SNAP"); z.keys(4); sh(z); z.go("SHOW"); z.turn(E.K1, 5); z.tap(B.PLAY); z.keys(1); z.render(88200); sh(z); }
if (process.argv[4]) sheet(process.argv[4], L, 4, 2);
