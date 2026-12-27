// the fixture of N 0.13's factory memories, untouched:  tools/test.sh store_make13.js build/old/n-0.13.wasm
const fs = require("fs"), { boot } = require("./panel.js");
fs.writeFileSync(__dirname + "/fixtures/n-0.13.store", boot(process.argv[3]).save());
