// the fixture of memory 1 as N 0.9 .. 0.11 had it, one byte (mem_auto: RANGE X, off) not the factory's
//   tools/test.sh store_make11.js build/old/n-0.11.wasm
const fs = require("fs"), { boot, B, E } = require("./panel.js"), { played } = require("./played.js");
const z = boot(process.argv[3]), s = z.save();
fs.writeFileSync(__dirname + "/fixtures/n-0.11.store", s);
fs.writeFileSync(__dirname + "/fixtures/n-0.11.json", JSON.stringify(played(process.argv[3], s)));
const y = boot(process.argv[3]); y.tap(B.ARP); y.sbtn(B.EDIT); y.turn(E.K1, 1); const t = y.save();
const d = [...t].map((v, i) => (v !== s[i] ? i : -1)).filter((i) => i >= 0);
console.log(s.length, "bytes; changed at", d.join(" "));
fs.writeFileSync(__dirname + "/fixtures/n-0.11-m1.store", t);
