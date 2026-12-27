// Every page of N on one sheet, and the dialogs: tools/test.sh ui_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const z = boot(process.argv[2]), out = process.argv[3], a = [];
const snap = (n = 4410) => { z.render(n); a.push(z.fb()); };
z.tap(B.PLAY); z.render(60000); snap(); z.tap(B.HOME); snap();          // HOME VAR
z.tap(B.EDIT); snap(); z.tap(B.EDIT); snap(); z.tap(B.ENV); snap();     // OSC MTX ENV
z.tap(B.LFO); z.render(88200); snap(); z.tap(B.LFO); snap(); z.tap(B.GLO); snap(); z.tap(B.EDIT); z.tap(B.EDIT); snap(); // LFO LFO2 GLOBAL VOICE
z.tap(B.ARP); snap(); z.tap(B.ARP); snap(); z.tap(B.SEQ); snap(); z.tap(B.SEQ); snap(); z.tap(B.SEQ); z.keys(0); snap(30000); // COND SNAP CYC PAT TUPLET
sheet(out + "/ui_pages.png", a); a.length = 0;
z.part(3); z.tap(B.HOME); snap(); z.tap(B.EDIT); snap(); // part 4
z.part(2); z.tap(B.PLAY); z.turn(E.SELECT, 5); z.turn(E.ALGO, 15); z.tap(B.EDIT); z.tap(B.EDIT); z.turn(E.K1, 127); snap(); // the longest second line
z.tap(B.SAVE); snap(); z.tap(B.SEL); z.sbtn(B.SAVE); snap(); z.tap(B.SEL); z.sbtn(B.REC); snap(); z.tap(B.SEL);
z.turn(E.PRESETS, 1); snap(); z.render(44100 * 3.5); z.tap(B.REC); snap(); z.tap(B.REC); z.sbtn(B.REC); z.tap(B.SAVE); snap(); z.render(66150); snap();
sheet(out + "/ui_more.png", a);
