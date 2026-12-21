# Charybdis 4×6 Splinky · Colemak-DH

**[Open Argos](https://argos.bastardkb.com/)** in Chrome or Edge, click **Connect**
and select **Charybdis (4x6) Splinky**. [Argos guide](https://docs.bastardkb.com/fw/argos.html)

Change keys, combos and trackball settings without reflashing. Argos saves changes
on the keyboard, not in Git. Export a JSON backup from **Keyboard settings**
before flashing or clearing EEPROM.

The layout lives in [`keymap.c`](keyboards/bastardkb/charybdis/4x6/keymaps/cyrusduong/keymap.c).
Look for the five `LAYOUT` blocks. These are the compiled defaults for `cyrusduong`;
saved Argos remaps can differ. Use a US input layout on macOS and Linux: the keyboard
already sends Colemak-DH.

Migrating from the 2025 build? [Back up and flash both halves](#flash-the-splinky-rp2040).
This is a custom build with [BastardKB r14](https://github.com/Bastardkb/qmk_userspace/releases/tag/r14)
modules. The stock `vendor` UF2 uses QWERTY.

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
[full mod-tap keycodes QMK expects](https://github.com/Bastardkb/bastardkb-qmk/blob/70912524452a217d056f22658713e3932a1f016b/docs/features/combo.md#L21-L26).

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
including Argos changes. It isn't a DPI reset shortcut.

## Trackball

Hold Pointer to access the controls. `L` (`DPI_MOD`) adjusts the **active mode**
in 100 DPI steps. Normal starts at 1200 DPI and wraps between 100 and 3100.
The first boot of this update also sets existing boards to 1200 DPI once.
Subsequent boots keep your selection.
Hold Shift to step down. `J` (`S_D_MOD`) adjusts the precision preset (initially
200 DPI) without activating it. Horizontal drag-scroll starts reversed.

**Resting-thumb filter:** Hold `Z` until Pointer engages, hold `I` (Ctrl),
then tap `L` (DPI) to cycle. With RGB enabled, the `L` key shows the mode
while Pointer is active. The selection survives unplugging the keyboard.

| Mode / LED | Normal start | Restart after catching a flick |
| --- | --- | --- |
| Off / white (default) | Raw input, including one-count adjustments | No brake |
| Light / green | 2 counts in 20 ms | 4 counts in 12 ms for 350 ms |
| Medium / amber | 2 counts in 12 ms | 5 counts in 12 ms for 500 ms |
| Firm / magenta | 3 counts in 20 ms | 6 counts in 12 ms for 600 ms |

These are net movement thresholds, not fixed delays. After a fast roll (10 or
more counts in one report), a 12–44 ms pause within 900 ms of that burst
triggers the brake when movement resumes. A new flick cancels the brake.
Crossing the threshold releases buffered movement immediately. A full 45 ms
of quiet closes the gate even during braking, without extending the brake.

Slow corrections can be lost. Use Off for unfiltered aiming. Scroll, precision
and other Argos modes bypass the [filter](keyboards/bastardkb/charybdis/4x6/keymaps/cyrusduong/trackball_filter.h).

In [Argos](https://argos.bastardkb.com/), choose **Pointing modes** to tune
scrolling independently or assign new modes. Automatic mouse and precision modes
start off. If enabled, they use Pointer (4), not Nav (3). Settings persist on
the keyboard. The [pointing module](https://github.com/Bastardkb/qmk_modules/blob/309202383aca26a62b0f5670c51833a59206d146/bk_pointing_device/bk_pointing_modes.c)
doesn't add smoothing or acceleration to normal movement.
`PMW33XX_LIFTOFF_DISTANCE` controls lift-off, not speed.
If fast rolls overshoot only on a Mac, try turning off
[System Settings → Mouse → Advanced → Pointer acceleration](https://support.apple.com/guide/mac-help/change-mouse-settings-mh29222/mac)
on that Mac before changing firmware for every machine.

## Build on macOS

Run from this userspace checkout. The [workflow](.github/workflows/build_binaries.yaml)
and local build use the same pinned core and [personal target](qmk.json).
Keep the old QMK checkout and UF2 for rollback. On a fresh Mac with Homebrew:

```sh
brew install python@3.13 make hidapi osx-cross/arm/arm-none-eabi-binutils osx-cross/arm/arm-none-eabi-gcc@8
git clone --depth 1 --revision=70912524452a217d056f22658713e3932a1f016b https://github.com/Bastardkb/bastardkb-qmk.git ~/bastardkb-qmk-r14
git -C ~/bastardkb-qmk-r14 submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/lufa lib/pico-sdk lib/printf
python3.13 -m venv ~/.venvs/charybdis
source ~/.venvs/charybdis/bin/activate
python -m pip install qmk==1.1.8 milc==1.9.1 -r ~/bastardkb-qmk-r14/requirements.txt
```

To rebuild, bypass saved QMK paths for both the CLI and its module generator.
Otherwise the generator can silently look in a different worktree.

```sh
git submodule update --init modules/bastardkb
source ~/.venvs/charybdis/bin/activate
export PATH="$(brew --prefix)/opt/arm-none-eabi-gcc@8/bin:$(brew --prefix)/opt/arm-none-eabi-binutils/bin:$PATH"
QMK_HOME="$HOME/bastardkb-qmk-r14" qmk --config-file /dev/null compile -j 6 \
  -kb bastardkb/charybdis/4x6/splinktegrated_rev1 -km cyrusduong \
  -e 'QMK_BIN=qmk --config-file /dev/null'
```

## Flash the Splinky (RP2040)

**Before migrating**, export any VIA remaps and record your settings. Bootmagic
clears saved settings, and the new firmware uses a different storage layout.
Keep the old UF2 separately. Leave the cable between halves connected; never
unplug it under power. Use Finder, not the old Linux `install.sh`.

1. With USB disconnected, hold the right half's top-right key while plugging
   USB into that half, then release. Finder should show `RPI-RP2`.
2. Drag `bastardkb_charybdis_4x6_splinktegrated_rev1_cyrusduong.uf2` from this
   checkout onto the drive.
   Wait for it to disappear and the controller to reboot before unplugging USB.
3. Repeat on the left half using its top-left key and the **same UF2**.
   Return USB to the right half. To roll back, repeat for both halves with
   the old UF2 and restore your old settings separately.
4. Check typing, Num + Sym, clicks, scrolling and DPI after reconnecting.
   In Chrome or Edge, [connect to Argos](https://argos.bastardkb.com/)
   and export a backup. Argos defaults to a 150 ms Flow Tap term; check the
   home-row modifiers and `Z` / `/` holds after typing quickly.

For later updates, double-tap RESET/UPDATE within half a second to enter the
bootloader without deliberately clearing settings. Back up before reflashing.

[BastardKB flashing and recovery guide](https://docs.bastardkb.com/fw/flashing.html)