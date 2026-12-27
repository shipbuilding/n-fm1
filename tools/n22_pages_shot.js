// Every page, 0.21 above, 0.22 below:  tools/test.sh n22_pages_shot.js build/shots/n-0.22-screens.png [build/shots/n-0.22-more.png]
const { boot, sheet, B, E, PAGES } = require("./panel.js"), mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); }, OLD = __dirname + "/../build/old/n-0.21.wasm", N = process.argv[2];
const run = (F, pages, m, f) => { const z = boot(F); mem(z, m); if (f) f(z); z.tap(B.PLAY); z.render(44100 * 6); return pages.map((p) => { z.go(p); if (p === "OSC" || p === "ENV" || p === "LFO") z.render(20000); z.render(44100); return z.fb(); }); };
const moves = (z) => { z.go("MOVE"); };
const rows = [[["VAR", "MOVE", "CH", "OSC", "VOICE"], 1, moves], [["MTX", "ENV", "LFO", "LFO2", "GLO"], 1], [["RANGE", "COND", "MAP", "SNAP"], 7], [["CYC", "PAT", "TOOLS", "TUPL", "KEYS"], 1]], L = [];
for (const [p, m, f] of rows) for (const F of [OLD, N]) { const k = p.filter((x) => x !== "KEYS"), r = run(F, k, m, f); if (k.length < p.length) { const z = boot(F); mem(z, m); z.X.web_buttons(1 << B.FX); z.render(8820); r.push(z.fb()); } L.push(...r); }
sheet(process.argv[3], L, 5, 2);
if (process.argv[4]) { const M = [], sh = (z) => { z.render(4410); M.push(z.fb()); };
  { const z = boot(N); mem(z, 1); z.go("MOVE"); z.turn(E.K1, 3); z.turn(E.K4, -8); sh(z); z.keys(15); z.X.web_buttons(8); z.render(3200); sh(z); z.X.web_buttons(0); z.render(88200); z.go("VAR"); z.keys(3); z.keys(9); sh(z); z.keys(10); z.shift(() => z.turn(E.PRESETS, 3)); sh(z); z.go("TUPL"); z.keys(0); sh(z); z.go("OSC"); z.tap(B.OCTUP); sh(z); }
  { const z = boot(N); mem(z, 2); z.go("OSC"); z.shift(() => z.turn(E.PRESETS, -5)); sh(z); z.render(88200 * 2); z.part(3); sh(z); z.go("PAT"); sh(z); z.go("TOOLS"); sh(z); z.go("CH"); z.keys(3); sh(z); z.tap(B.REC); sh(z); }
  { const z = boot(N); mem(z, 0); z.go("PAT"); z.shift(() => z.turn(E.SELECT, 1)); z.tap(B.OCTUP); sh(z); z.sbtn(B.REC); sh(z); z.tap(B.SEL); z.go("MAP"); z.turn(E.K2, 5); z.turn(E.K3, 9); z.turn(E.K4, -30); sh(z); for (let i = 0; i < 5; i++) { z.turn(E.K2, -1); z.turn(E.K3, 9 - i * 7); z.turn(E.K4, 20); } z.go("COND"); sh(z); z.go("SNAP"); z.tap(B.PLAY); z.keys(4); sh(z); z.go("SHOW"); z.turn(E.K1, 5); z.keys(1); z.render(88200); sh(z); }
  { const z = boot(N); mem(z, 1); z.go("GLO"); z.turn(E.K4, 40); z.turn(E.K2, 1); sh(z); z.go("VAR"); sh(z); z.go("CYC"); z.X.web_buttons(8); z.render(3200); sh(z); z.X.web_buttons(0); z.render(1600); z.go("RANGE"); sh(z); z.go("COND"); z.tap(B.SAVE); sh(z); z.tap(B.SEL); z.go("PAT"); sh(z); }
  sheet(process.argv[4], M, 6, 2); }
