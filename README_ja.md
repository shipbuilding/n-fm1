# N — FM-1用アルゴリズム作曲ファームウェア

![N](docs/card.png)

Nは、M-VAVE FM-1用のカスタムファームウェアです（バージョン1.0、制作：oasi instruments）。4つのCHに短いパターンを入れ、密度、順番、高さ、連符を切り替えながら、ライブで曲を育てます。手で動かすことも、自動で変化させることもできます。音源は内蔵で、シンセ7種類とドラムがあります。

**[Cycling '74](https://cycling74.com/)のMにインスパイアされています。** Mは1987年にIntelligent Musicから発売され、のちにCycling '74が引き継いで販売しました。作者はMacintosh PlusでMを使っていました。NはMの公式版ではなく、Mの制作者とは関係ありません。

- **ブラウザで試す**：<https://shipbuilding.github.io/n-fm1/>（同じファームウェアをWebAssemblyにしたもの）
- **チートシート**（A4・1枚）：[PDF](docs/cheatsheet_ja.pdf)・[PNG](docs/cheatsheet_ja.png)（英語版：[PDF](docs/cheatsheet.pdf)・[PNG](docs/cheatsheet.png)）
- **英語のマニュアル**：[README.md](README.md)

書き込みは自己責任でお願いします。土台は[foma](https://github.com/konsumer/foma)とFeluccaのプラットフォーム、ライセンスはGPL-3.0-onlyです。

![VAR、VAR MOVES、PAT、CYC、COND、SNAPの画面](docs/screens.png)

## まず鳴らす

1. `PLAY`を押します。メモリー1の曲が鳴り、A〜Fのマスが自動で進みます。
2. 左端の白鍵4つ（F G A B）で、CH1〜4をミュートしたり戻したりします。
3. 黒鍵のG#でDENSの行を選び、中央の白鍵6つ（C〜A）でマスA〜Fを切り替えます。
4. `KNOB1`〜`KNOB4`で、選んだ行の値をCHごとに変えます。
5. 右の白鍵6つ（B〜G）で、SNAP 1〜6を呼び出します。
6. `PRESETS`でメモリー1〜8を切り替えます。`HOME`をVARが出るまで押すと、メイン画面に戻ります。

## 基本の言葉

- **CH**：同時に鳴る4つのパート。それぞれにパターンと音色があります。1が青、2が橙、3が紫、4がピンクです。
- **パターン**：最大32ステップの音、和音、休符の並び。
- **マス（A〜F）**：VARの5つの行に6個ずつあり、1つのマスが4CH分の値を覚えます。
- **SNAP**：場面を丸ごと覚えます。1つのメモリーに16個あります。
- **メモリー（P1〜P8）**：パターン、音色、マス、SNAPをまとめた1曲分。

## 画面

同じボタンをもう一度押すと次の画面、`SEL`＋同じボタンで前の画面です。

| ボタン | 1回 | 2回 | 3回 | 4回 |
|---|---|---|---|---|
| HOME | VAR | VAR MOVES | CH | |
| EDIT | OSC | VOICE | MTX | |
| ENV | ENV | | | |
| LFO | LFO | LFO2 | | |
| GLO | GLOBAL | TEMPO RANGE | | |
| ARP | COND | MAP | SNAP | |
| SEQ | CYC | PAT | TOOLS | TUPLET |

## 演奏する（VAR）

| 黒鍵 | 行 | 切り替わるもの | KNOB1〜4（CH1〜4） |
|---|---|---|---|
| F# | PTRN | 4CH分のパターン | 音量 |
| G# | DENS | 音が鳴る割合 | 0〜100 |
| A# | ORDER | 音を読む順番 | SEQ、REV、PEND、RAND、URN、DRNK、SHUF |
| C# | TRANS | 移調 | −24〜+24半音 |
| D# | TUPL | 連符 | 連符になる確率。`SEL`を押しながらだと比率 |

- ノブで変えた値は、鳴っているマスに入ります。`SEL`＋マスの鍵で、いまの値を別のマスに写します。
- 残りの黒鍵は、左から順に次の働きです。**→**は次のマスへ、**||**は自動送りの停止と再開、**?**はくじ引き（この3つは`SEL`を押しながらだと5行すべて）。**TAP**はテンポ、**TOP**は次の小節で全CHを頭から、**UNDO**はSNAPを呼び出す前に戻る、です。
- **順路（ROUTE）**：最初のマスの鍵を0.3秒以上押したまま、残りのマスを順に押します。
- **VAR MOVES**：行が自動で進む設定です。WAY（SEQ、PEND、ROUTE、RAND）、EVERY（OFF、1、2、4、8小節）、CHANCE（進む確率）を決めます。順路の並びもここに出ます。`SEL`＋`KNOB4`のTAKEで、マスが切り替わる区切りをNOW、BEAT、BARから選びます。
- **FX**を押しているあいだは、どの画面でもこの鍵盤になります。短く押すと開いたままになります。

## パターンを作る

触るCHは`SEL`＋`OCT−`／`OCT+`で選びます。

- **REC**：`REC`を押し、鍵盤を順に押します（同時に押すと和音）。`SEL`だけを押すと休符です。もう一度`REC`で終わり、入れた数がパターンの長さになります。
- **PAT**：音の並びを見ながら直します。ノブはSCROLL、STEP、NOTE、LENGTHです。`SEL`＋`SELECT`で、鳴っているマスとは別のマスを直せます。`SEL`＋中央の白鍵6つで、表示中のCHのパターンをA〜Fへ写します。写した先は確認なしで置き換わり、元に戻せません。
- **TOOLS**：ROTATE、PITCH、SPREAD、REVERSE。白鍵のF G A BでCH1〜4へコピー、Cでステップの挿入、Dで削除、Eでパターンを空にします（確認が出ます）。
- **CH**：1つのCHのORDER、DENSITY、TRANS、TIME（1/4〜1/32、3連あり）。再生中に鍵盤を押すと、C4を基準にそのCHが移調します。
- `OCT−`／`OCT+`は鍵盤で弾く音のオクターブです。パターンの音は動きません。
- `SEL`＋`REC`でパターンを空にします（確認が出ます）。

1つのメモリーには、全部のパターンを合わせて516音まで入ります。休符も1つと数えます。

## 変化をつける

- **CYC**：CHごとに3つの周期（1〜16段）が、パターンともお互いともずれながら回ります。動かすものは、DUR（次の音までの長さ）、ART（音の伸ばし方）、ACC（強さ）、OSCの4つのノブから、`SEL`＋`KNOB1`で選びます。値の「?」はくじ引きです。
- **TUPLET**：3:2、3:1、3:4、4:3、5:2、5:4、7:4、MIXの連符に、CHANCEの確率で移り、STAYの確率で続け、拍をずらさずに戻ります。白鍵のF G A Bで、CH1〜4を1回だけ連符にできます。
- **COND、MAP**：XとYの1点で、たくさんの値をまとめて動かします。`SELECT`がX、`ALGORITHM`がYです（音色の画面では音源と和音）。MAPで、CHごとのDENS、TRANS、ACC、ART、TIME、TUPLと音色2つを、どれだけ動かすかを決めます。AUTOにすると、RANGE XとRANGE Yの枠の中をひとりでに動きます。
- **SNAP**：`SEL`＋鍵で覚え、鍵で呼び出します。各CHの順番、密度、移調、速さ、周期の長さ、連符と、XとY、パターンのマスを覚えます。音色とテンポは覚えません。WAY、EVERY、LASTで、場面を自動で送れます。
- **TEMPO RANGE**：テンポがLOWとHIGHのあいだで揺れます。XかYにつなぐか、ひとりでに動かします（WALK）。

## 音色

音色の画面（OSC、VOICE、MTX、ENV、LFO、LFO2）では、`SELECT`で音源、`ALGORITHM`で和音を選びます。

| 音源 | KNOB1 | KNOB2 | 内容 |
|---|---|---|---|
| WAVE | MORPH | WARP | 波形を連続的に変える |
| SUPER | DETUNE | MIX | 7本のノコギリ波 |
| VA | PWM | DETUNE | ノコギリ波とパルス波 |
| FM | INDEX | RATIO | 2オペレーター |
| ADD | BRIGHT | ODD | 倍音を足し合わせる |
| CHIP | WAVE | CRUSH、WIDTH、RATIO（波形ごと） | 8ビットチップ風 |
| CHIPARP | WAVE | CHIPと同じ | CHIPの音で、和音を高速に分散 |
| DRUMS | TUNE | DECAY | 808風の12音（C〜Bの鍵） |

DRUMSを除く7つのシンセ音源は、[PRISM](https://github.com/shipbuilding/prism-fm1) 1.0相当です。エフェクトなど、PRISMにその後加わった機能は入っていません。

`KNOB3`はCUTOFF、`KNOB4`はRESOです。和音はUNISON、OCTAVE、FIFTH、POWER、MAJOR、MINOR、SUS2、SUS4、MAJ7、MIN7、DOM7、MIN9、ADD9、DIM、AUG、QUARTAL、POLYです。VOICEにはINVERT、WIDTH、GLIDE、DRIVE、MTXには4ルートのマトリックスがあります。

## テンポ、同期、出力、MIDI

- `SEL`＋`PRESETS`で、どの画面でもテンポを変えられます。GLOBALの`SEL`＋`KNOB3`で、そのメモリーを2倍の速さで進めます。
- **SYNC**（GLOBAL）：INT、EXT（MIDIクロックとスタート、ストップ）、NOTE（MIDIノート1つで1ステップ。C1で頭に戻る）。
- **OUTPUT**（GLOBAL）：LINE（オーディオ機器向け）、MOD（モジュラー向け、+12dB、リミッター付き）。
- **MIDI出力**：CH1〜4がチャンネル1〜4に出ます。
- **MIDI入力**：ノートで選んでいるCHの音が鳴ります。CC 16・17はXとY、CC 23〜26はCH1〜4の連符、CC 74・71はCUTOFFとRESO、CC 1とアフタータッチはマトリックス、ピッチベンドは±2半音です。プログラムチェンジ0〜7はメモリー（未保存の変更は消えます）、16〜31はSNAPです。

## 保存

`SAVE`を押し、`PRESETS`で保存先を選び、もう一度`SAVE`で保存、`SEL`で取り消しです。メモリー番号の横の`*`は、未保存の変更がある印です。テンポは自動で保存され、ミュートとOCTは保存されません。`SEL`＋`SAVE`で、工場出荷の曲を呼び出します（確認が出ます）。

## 書き込みと復旧

- **書き込み**：上のページから（ChromeかEdge、USB接続）、またはパソコンのターミナルで`./fm1 flash`。
- **ほかのファームに替える**：別のファームウェアも、公式V15（ページのRescueタブ）も書き込めます。
- **起動しなくなったら**：`OCT−`を押しながら電源を入れるとUSBレスキューモードになります。そこからページで書き込んでください。
- **保存データ**：Feluccaのフラッシュ配置の設定領域に保存されます。PRISMやPASCALなど、同じ領域を使うファームに替えると、互いのデータを上書きすることがあります。残したいものは先にバックアップしてください。

## ビルドとテスト

必要なのはDockerだけです（Apple Siliconでは、Docker DesktopのRosettaをオンにしてください）。

```sh
./fm1 dev        # http://localhost:8000 でエミュレーター
./fm1 build      # build/web/ と build/n-VERSION.fwsc（n-1.0.fwsc、識別番号FM-1_450）
./fm1 flash      # USBで書き込み（パソコンのpython3を使う）
tools/test.sh    # ビルドしたあと、全テストをエミュレーターで実行
```

本体は`src/main.c`です。`tools/test.sh docs_shot.js docs`で、このページの図を描き直します。

## ライセンス

GPL-3.0-only（`LICENSE`）です。各部分の作者は[LICENSING.md](LICENSING.md)にあります。foma（konsumer）、Feluccaのプラットフォーム（Leo Kuroshita、Hügelton Instruments）、SLOOP（isod89）、Dinghy（zvenson）を土台にしています。音のファイルは使わず、ドラムも含めてすべて計算で鳴らしています。「M-VAVE」「FM-1」はそれぞれの権利者のものです。このプロジェクトはM-VAVEや、参考にしたソフトウェアと楽器の制作者が制作・推奨するものではありません。
