# Charybdis 4×6 Splinky · Colemak-DH

The layout lives in [`keymap.c`](keyboards/bastardkb/charybdis/4x6/keymaps/cyrusduong/keymap.c).
Look for the five `LAYOUT` blocks. These are the compiled defaults for `cyrusduong`;
saved VIA remaps can differ. Use a US input layout on macOS and Linux: the keyboard
already sends Colemak-DH.

## Blank keycap cheat sheet

On either thumb cluster, the two keys closest to the split are **Num** (upper)
and **Sym** (lower). Hold one, then press the indicated base position:

- `(` and `)` → Num or Sym + `Y` and `'` respectively. Or use Shift+9 and Shift+0.
- `[` and `]` → Sym + `R` and `S`. `{` and `}` → Sym + `I` and `O`.
- Arrows → hold Num + Sym, then use `M N E I` for left, down, up, right.
- Slower trackball → hold `Z` until Pointer engages, hold the left Shift thumb,
  then tap `L` once. If it suddenly speeds up, it wrapped; release Shift and tap `L`.

## Layout

Each diagram ends with the two thumb rows. `tap/hold` means tap for the first
action or hold for the second (`//Ptr` taps `/`). `..` falls through to the
next active layer; `XX` does nothing. L/R mean left/right. GUI is Command on
macOS and Super on Linux; Alt is Option on macOS.

### 0 · Base

```text
Esc    1      2      3      4      5         6      7      8      9      0      Del
Tab    Q      W      F      P      B         J      L      U      Y      '      Bspc
LCtl   A      R      S      T      G         M      N/RGUI E/RAlt I/RCtl O/RSft Enter
LAlt   Z/Ptr  X      C      D      V         K      H      ,      .      //Ptr  -
                     LGUI   Space  Num       Num    Repeat
                            LSft   Sym       Sym
```

`Repeat` repeats the last eligible key. Use the top-left key for Escape.
The `N` + `E` combo lists plain `KC_N` and `KC_E`, which don't match the
[full mod-tap keycodes QMK expects](https://github.com/Bastardkb/bastardkb-qmk/blob/8f3b92fff27e6356120913a4ec6b21a017d0fef6/docs/features/combo.md#L21-L26).

### 1 · Numbers — hold Num

```text
F12    F1     F2     F3     F4     F5        F6     F7     F8     F9     F10    F11
..     !      @      #      $      %         ^      &      *      (      )      ..
..     1      2      3      4      5         6      7/RGUI 8/RAlt 9/RCtl 0/RSft ..
..     6      7      8      9      0         ~      +      =      >      ?      ..
                     ..     ..     ..        ..     ..
                            ..     Sym       Sym
```

### 2 · Symbols — hold Sym

```text
XX     XX     XX     XX     XX     XX        XX     XX     XX     XX     XX     PrtSc
..     !      @      #      $      %         ^      &      *      (      )      ..
..     `      [      ]      :      '         "      ;      _      {      }      ..
..     \      <      XX     -      |         ~      +      =      >      ?      ..
                     ..     ..     Num       Num    ..
                            ..     ..        ..
```

### 3 · Navigation and media — hold Num + Sym

```text
XX     XX     XX     XX     XX     XX        XX     XX     XX     XX     XX     XX
..     XX     XX     XX     XX     XX        Home   PgDn   PgUp   End    XX     ..
..     1      2/LCtl 3/LAlt 4/LGUI 5         Left   Down   Up     Right  ..     ..
..     6      7      8      9      0         Prev   Vol-   Vol+   Next   Play   Mute
                     ..     ..     XX        ..     ..
                            ..     XX        ..
```

### 4 · Pointer — hold Z or /

```text
..     ..     ..     ..     ..     ..        XX     XX     XX     XX     Boot   Clear
..     ..     ..     ..     ..     ..        Snipe+ DPI+   XX     XX     XX     ..
..     ..     ..     ..     ..     ..        XX     RGUI   RAlt   RCtl   XX     XX
..     ..     ..     ..     ..     ..        Middle Left   Right  Scroll ..     XX
                     ..     ..     XX        ..     ..
                            ..     XX        XX
```

`K H ,` are middle, left and right click. Hold `.` and roll the ball to scroll.
**Boot** (`0`) enters the bootloader. **Clear** (`Del`) erases EEPROM settings,
including VIA changes. It isn't a DPI reset shortcut.

## Trackball

The ball moves the pointer on Base. Hold Pointer to access the controls.
`L` (`DPI_MOD`) cycles normal sensitivity from 400 to 3400 DPI in steps of 200.
Shift reverses direction. The setting wraps and persists across power cycles.
`J` (`S_D_MOD`) adjusts the separate sniping preset (200–500 in steps of 100);
it doesn't activate sniping. No sniping key is bound, and automatic sniping and
automatic Pointer activation are off.

For finer steps, change `CHARYBDIS_DEFAULT_DPI_CONFIG_STEP` or
`CHARYBDIS_MINIMUM_DEFAULT_DPI` in the pointing-device section of
[`config.h`](keyboards/bastardkb/charybdis/4x6/keymaps/cyrusduong/config.h) and rebuild.
`PMW33XX_LIFTOFF_DISTANCE` controls lift-off, not speed.
The [board code](https://github.com/Bastardkb/bastardkb-qmk/blob/8f3b92fff27e6356120913a4ec6b21a017d0fef6/keyboards/bastardkb/charybdis/charybdis.c)
and this keymap don't add a custom acceleration curve or smoothing filter.
If fast rolls overshoot only on a Mac, try turning off
[System Settings → Mouse → Advanced → Pointer acceleration](https://support.apple.com/guide/mac-help/change-mouse-settings-mh29222/mac)
on that Mac before changing firmware for every machine.

## Build on macOS

This repo contains the keymaps, not the QMK core or compiled UF2 files.
[`qmk.json`](qmk.json) lists only `vendor` builds. The
[workflow](.github/workflows/build_binaries.yaml) names `bkb-master`, now archived
as [`bkb-master-archive`](https://github.com/Bastardkb/bastardkb-qmk/tree/8f3b92fff27e6356120913a4ec6b21a017d0fef6).
Use that revision for this keymap. The newer BastardKB firmware uses different pointing APIs.

One-time setup for a fresh Mac with Homebrew and this repo at `~/qmk_userspace`:

```sh
brew install python@3.13 make hidapi osx-cross/arm/arm-none-eabi-binutils osx-cross/arm/arm-none-eabi-gcc@8
git clone --depth 1 -b bkb-master-archive https://github.com/Bastardkb/bastardkb-qmk.git ~/bastardkb-qmk
git -C ~/bastardkb-qmk submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/lufa lib/pico-sdk lib/printf
python3.13 -m venv ~/.venvs/charybdis
source ~/.venvs/charybdis/bin/activate
python -m pip install qmk==1.1.8 milc==1.9.1 -r ~/bastardkb-qmk/requirements.txt
qmk config user.qmk_home="$HOME/bastardkb-qmk" user.overlay_dir="$HOME/qmk_userspace"
```

To rebuild after an edit:

```sh
cd ~/qmk_userspace
source ~/.venvs/charybdis/bin/activate
export PATH="$(brew --prefix)/opt/arm-none-eabi-gcc@8/bin:$(brew --prefix)/opt/arm-none-eabi-binutils/bin:$PATH"
qmk compile -j 6 -kb bastardkb/charybdis/4x6 -km cyrusduong
```

## Flash the Splinky (RP2040)

Finder is enough. The `install.sh` in the keymap folder is for Linux.
Back up any VIA changes first. Leave the cable between halves connected;
never unplug it under power.

1. Connect USB to the right half. Double-tap its RESET/UPDATE button within
   half a second. Finder should show `RPI-RP2`.
2. Drag `~/qmk_userspace/bastardkb_charybdis_4x6_cyrusduong.uf2` onto that drive.
   Wait for it to disappear and the controller to reboot before unplugging USB.
3. For a QMK or trackball change, or if unsure, move USB to the left half
   and repeat with the **same UF2**. Return USB to the right half for normal use.

[BastardKB flashing and recovery guide](https://docs.bastardkb.com/fw/flashing.html)