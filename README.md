# N

![N](docs/card.png)

**An algorithmic composer to play live, for the M-VAVE FM-1.** Four parts each loop a short pattern. You change how
densely it plays, in which order, how high and in which tuplets, by hand or by letting it move by itself, and the piece
grows as you go. The sounds are inside: seven synth engines and a drum kit.

**Inspired by M from [Cycling '74](https://cycling74.com/).** M first came out in 1987, from Intelligent Music, and Cycling '74
released it later. N's author used it on a Macintosh Plus. N is not an official version of M, and has no connection with M's makers.

By **oasi instruments**. Made with [foma](https://github.com/konsumer/foma) on Felucca's platform. GPL-3.0-only.

- **Try it in your browser**: <https://shipbuilding.github.io/n-fm1/> (the same firmware, compiled to WebAssembly)
- **Cheat sheet** (one A4 page): [PDF](docs/cheatsheet.pdf) · [PNG](docs/cheatsheet.png) · Japanese: [PDF](docs/cheatsheet_ja.pdf) · [PNG](docs/cheatsheet_ja.png)
- **Japanese manual**: [README_ja.md](README_ja.md)

Version **1.0**. Installing firmware is at your own risk.

![VAR, VAR MOVES, PAT, CYC, COND and SNAP](docs/screens.png)

## First sounds

1. Press `PLAY`. Memory 1 plays, and its cells A–F move on by themselves.
2. The four white keys on the left (F G A B) mute parts 1–4.
3. Press the black key G# for the DENS row, then the six white keys in the middle (C–A) for its cells A–F.
4. Turn `KNOB1`–`KNOB4`: the row's value for parts 1–4.
5. The six white keys on the right (B–G) recall snapshots 1–6.
6. `PRESETS` picks memory 1–8. `HOME`, pressed until VAR shows, takes you back to the main screen.

## The words

- **Part (CH)**: four play at once, each with its pattern and sound. 1 is blue, 2 orange, 3 violet, 4 pink.
- **Pattern**: up to 32 steps of a note, a chord or a rest.
- **Cell (A–F)**: six in each of VAR's five rows; a cell holds the row's value for all four parts.
- **Snapshot (SNAP)**: 16 in a memory, each a whole scene.
- **Memory (P1–P8)**: a piece: patterns, sounds, cells, snapshots.

## The pages

The same button again is the next page, `SEL` + the button the one before.

| Button | Once   | Twice       | 3 times | 4 times |
| ------ | ------ | ----------- | ------- | ------- |
| HOME   | VAR    | VAR MOVES   | CH      |         |
| EDIT   | OSC    | VOICE       | MTX     |         |
| ENV    | ENV    |             |         |         |
| LFO    | LFO    | LFO2        |         |         |
| GLO    | GLOBAL | TEMPO RANGE |         |         |
| ARP    | COND   | MAP         | SNAP    |         |
| SEQ    | CYC    | PAT         | TOOLS   | TUPLET  |

## Playing: VAR

| Key | Row   | What its cells change | KNOB1–4 (parts 1–4)                  |
| --- | ----- | --------------------- | ------------------------------------ |
| F#  | PTRN  | the four patterns     | level                                |
| G#  | DENS  | how often a note plays | 0–100                               |
| A#  | ORDER | the way through the pattern | SEQ REV PEND RAND URN DRNK SHUF |
| C#  | TRANS | transposition         | −24..+24 semitones                   |
| D#  | TUPL  | tuplets               | their chance; with `SEL` their ratio |

- A turned value goes into the cell that is on. `SEL` + a cell's key puts what is on now into that cell.
- The other black keys, from the left: **→** the next cell, **||** stop and go, **?** a cell by lot (with `SEL`: all five
  rows), **TAP** the tempo, **TOP** all parts from their first step at the next bar, **UNDO** back to before the last
  snapshot.
- **A route**: hold a cell's key for 0.3 s, then press the others in the order you want.
- **VAR MOVES**: how a row goes by itself. WAY (SEQ PEND ROUTE RAND), EVERY (OFF, 1, 2, 4 or 8 bars), CHANCE (that it
  moves on rather than stays). A route's order is written here. `SEL` + `KNOB4`, TAKE: a cell changes NOW, on the BEAT or
  at the BAR.
- **FX** held, or tapped to stay, gives you these keys on any page.

## Making patterns

`SEL` + `OCT−` / `OCT+` picks the part.

- **REC**: press `REC`, play the notes one by one (together: a chord), `SEL` alone for a rest, `REC` to end. The number of
  steps is the pattern's length.
- **PAT**: the pattern as a piano roll. SCROLL, STEP, NOTE, LENGTH; the keys write. `SEL` + `SELECT` edits another cell's
  pattern without hearing it; `SEL` + the middle white keys copies the part's pattern to cell A–F (it replaces what is there,
  without asking or undo).
- **TOOLS**: ROTATE, PITCH, SPREAD, REVERSE. The keys F G A B copy to part 1–4, C puts a step in, D takes one out, E empties
  the pattern (it asks).
- **CH**: ORDER, DENSITY, TRANS and TIME (1/4 to 1/32, with triplets) of one part. While it plays, the keys transpose the
  part, from C4.
- `OCT−` / `OCT+` move the keyboard by octaves, not the pattern.
- `SEL` + `REC` empties the pattern (it asks).

A memory holds 516 notes in all its patterns; a rest counts as one.

## Letting it change

- **CYC**: three cycles a part, 1–16 steps each, that drift against the pattern and each other. Each moves DUR (time to the
  next note), ART (how long it sounds), ACC (how loud) or one of OSC's four knobs; `SEL` + `KNOB1` picks which. The level
  `?` is by lot.
- **TUPLET**: a part goes into 3:2, 3:1, 3:4, 4:3, 5:2, 5:4, 7:4 or a MIX, with a CHANCE to go in and one to STAY, and comes
  back on the beat. The keys F G A B: one tuplet in part 1–4, now.
- **COND and MAP**: one point, X and Y, moves many values. `SELECT` is X and `ALGORITHM` Y (on the sound pages: the engine
  and the chord). MAP says how far X and Y move each part's DENS, TRANS, ACC, ART, TIME, TUPL and two of its sound's knobs.
  AUTO moves the point by itself inside RANGE X and RANGE Y.
- **SNAP**: `SEL` + a key stores, a key recalls. A snapshot has each part's order, density, transposition, time, cycle
  lengths and tuplets, X and Y, and the patterns' cell; not the sounds or the tempo. WAY, EVERY and LAST play them one after another.
- **TEMPO RANGE**: the tempo moves between LOW and HIGH, with X or Y, or by itself (WALK).

## Sounds

`SELECT` picks the engine and `ALGORITHM` the chord on the sound pages (OSC, VOICE, MTX, ENV, LFO, LFO2).

| Engine  | KNOB1  | KNOB2                | What it is                              |
| ------- | ------ | -------------------- | --------------------------------------- |
| WAVE    | MORPH  | WARP                 | waveforms morphed in a row              |
| SUPER   | DETUNE | MIX                  | 7 detuned saws                          |
| VA      | PWM    | DETUNE               | a saw and a pulse                       |
| FM      | INDEX  | RATIO                | 2 operators                             |
| ADD     | BRIGHT | ODD                  | added harmonics                         |
| CHIP    | WAVE   | CRUSH, WIDTH or RATIO | an 8-bit chip voice                    |
| CHIPARP | WAVE   | as CHIP              | the same, its chord as a fast arpeggio  |
| DRUMS   | TUNE   | DECAY                | 12 drums in the manner of the 808, on the keys C–B |

The seven synth engines (all but DRUMS) are those of [PRISM](https://github.com/shipbuilding/prism-fm1) 1.0. What PRISM has added since,
its effects for one, is not in N.

`KNOB3` is CUTOFF, `KNOB4` RESO. The chords are UNISON, OCTAVE, FIFTH, POWER, MAJOR, MINOR, SUS2, SUS4, MAJ7, MIN7, DOM7,
MIN9, ADD9, DIM, AUG, QUARTAL and POLY. VOICE has INVERT, WIDTH, GLIDE and DRIVE; MTX is a matrix of four routes.

## Tempo, sync, output, MIDI

- `SEL` + `PRESETS` is the tempo on every page. `SEL` + `KNOB3` on GLOBAL plays the memory at twice the tempo.
- **SYNC** (GLOBAL): INT; EXT, the MIDI clock with its start and stop; NOTE, a step for each MIDI note (C1 goes to the top).
- **OUTPUT** (GLOBAL): LINE for audio gear, MOD (+12 dB, limited) for a modular rig.
- **MIDI out**: parts 1–4 on channels 1–4.
- **MIDI in**: notes play the chosen part. CC 16 / 17 X and Y, CC 23–26 a tuplet in part 1–4, CC 74 cutoff, CC 71 resonance,
  CC 1 and aftertouch for the matrix, pitch bend ±2. Program changes 0–7 are the memories (unsaved changes are lost), 16–31 the
  snapshots.

## Saving

`SAVE` asks where to: `PRESETS` picks the memory, `SAVE` again is yes, `SEL` no. A `*` by the memory's number says something is
not saved yet. The tempo is kept by itself; the mutes and the keyboard's octave are not kept. `SEL` + `SAVE` loads the
memory's factory piece (it asks).

## Installing, leaving, rescue

- **Install**: from the page above (Chrome or Edge, USB), or `./fm1 flash` from a computer.
- **Leave it**: install any other firmware, or M-VAVE's V15 (the page's Rescue tab).
- **Rescue**: hold `OCT−` while switching on (the USB rescue), then install from the page.
- **Saved data**: N keeps its memories in the settings area of Felucca's flash layout. Other firmwares that use the same area,
  PRISM and PASCAL among them, may overwrite them, and N theirs: back up what you want to keep before you switch.

## Building

Only Docker is needed (on Apple Silicon, turn on Docker Desktop's Rosetta for x86_64/amd64 emulation):

```sh
./fm1 dev        # http://localhost:8000: the emulator, the installer, the rescue; rebuilds on every save
./fm1 build      # build/web/ and build/n-VERSION.fwsc (n-1.0.fwsc, identity FM-1_450)
./fm1 flash      # install the build over USB (python3 on the computer)
tools/test.sh    # after a build: every test, in the emulator
```

The firmware is `src/main.c`; what it can call is `platform/fm1.h`. See [docs/foma.md](docs/foma.md) for the platform and the
build options. `tools/test.sh docs_shot.js docs` draws this page's pictures.

## License and credits

GPL-3.0-only (`LICENSE`); the parts and their authors are in [LICENSING.md](LICENSING.md). N stands on foma (konsumer),
Felucca's platform (Leo Kuroshita, Hügelton Instruments), SLOOP (isod89) and Dinghy (zvenson). It has no sound files: every
sound, the drums too, is computed.

"M-VAVE" and "FM-1" belong to their owners. This project is not made or endorsed by M-VAVE, or by the makers of the programs and
instruments it was inspired by.
