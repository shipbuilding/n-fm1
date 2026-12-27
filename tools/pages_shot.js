// N 0.16's pages, as pictures:  tools/test.sh pages_shot.js build/shots/pages.png
const { boot, sheet, B, E, K } = require("./panel.js");
const F = process.argv[2], mem = (z, m) => { z.X.web_midi_in(0xc0, m, 0); z.render(8820); };
const L = [], shot = (z) => { z.render(88200); L.push(z.fb()); };
let z = boot(F); shot(z); z.keys(10); shot(z); z.keys(5); shot(z); mem(z, 1); z.tap(B.PLAY); z.render(44100 * 7); z.keys(8); shot(z);
z.tap(B.HOME); shot(z); z.tap(B.HOME); shot(z); z.tap(B.PLAY);
z.tap(B.SEQ); shot(z); z.tap(B.PLAY); shot(z); z.tap(B.PLAY); z.part(); shot(z); z.part(); shot(z); mem(z, 4); z.part(2); shot(z);
z.tap(B.SEQ); shot(z); z.tap(B.SEQ); shot(z); z.shift(() => z.keys(11)); L.push(z.fb()); z.tap(B.SEL); z.tap(B.SEQ); shot(z);
mem(z, 5); z.tap(B.ARP); shot(z); z.tap(B.PLAY); z.render(44100 * 10); shot(z); mem(z, 6); z.tap(B.ARP); shot(z); z.tap(B.ARP); shot(z); z.tap(B.ARP); shot(z);
z.tap(B.GLO); shot(z); z.tap(B.GLO); z.render(44100 * 8); shot(z); z.tap(B.HOME); shot(z); mem(z, 0); shot(z);
sheet(process.argv[3], L, 6, 1);
