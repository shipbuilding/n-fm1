// N 0.12's screens: tools/test.sh main_shot.js build/shots
const { boot, sheet, B, E } = require("./panel.js");
const D = process.argv[3], z = boot(process.argv[2]), a = [], snap = () => { z.render(4410); a.push(z.fb()); };
const CELL = [7, 9, 11, 12, 14, 16], ROW = { PTRN: 1, DENS: 3, ORDER: 5, TRANS: 8, TUPL: 10 };
snap(); // the start: PTRN
z.tap(B.PLAY); z.render(44100 * 3); z.keys(ROW.TRANS); z.keys(CELL[2]); z.keys(4); snap(); // TRANS c waits, CH3 off
z.keys(ROW.DENS); z.turn(E.K2, -4); z.turn(E.SELECT, 5); z.render(70000); snap(); // DENS, CH2 turned
z.keys(ROW.TUPL); z.keys(4); z.render(70000); snap();
z.sbtn(B.EDIT); snap(); // VAR MOVES
z.tap(B.HOME); z.tap(B.FX); z.keys(ROW.ORDER); z.render(80000); snap(); z.tap(B.FX); // KEYS
z.tap(B.HOME); snap(); // CH
z.tap(B.ENV); snap();
sheet(D + "/n-0.12-screens.png", a, 4, 2);
sheet(D + "/n-0.12-var.png", [a[2]], 1, 4);
