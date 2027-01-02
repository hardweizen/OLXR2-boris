<!-- title: fills, 32 patterns, a tidier menu -->
Custom firmware for the Erica Synths LXR-02 drum machine, based on
[OpenElixir-02](https://github.com/tunefish777/openelixir-02) 1.5. Not official Erica Synths firmware;
you install it at your own risk.

**This is a beta release.** It is not recommended to be used in an actual live show, though the author personally doesn't care and does it anyway.
If you notice any strange or faulty behaviour please get in touch so we can fix it.

## New in 1.16b

- **Fills built into the pattern:** two new conditions in the step menu. A step with `cnd` = `FIL` plays only while you hold the new performance effect `Fill` (PERF, step button 12). One with `XFI` is left out as long as you hold it.
- `Fill` takes the place of `Loop 32`. The other loops are as before.
- **Shorter ways for the random settings:** `prb`, `vel`, `hum` and `not` (SHIFT + PERF twice) and `den` of Mikado go in steps of 5 %, a quarter turn of the knob for all.
- **`not` is only the Game of Life now,** from 0 to 100 %. The random notes in its upper half are gone; patterns that used them play their own notes. For random notes there is `rng` of Mikado.
- **32 patterns in a project instead of 64,** as on the FM-1. This frees 137 KB of the LXR's memory for new functions. Kits and songs stay 64.
- **A shorter config menu:** `wrp` has moved up to the 3rd screen, `lvl` to the USB settings on the 4th. The limiter and the wavetable fix (`lim` and `wtf`) are always on and no longer settings.
- **The engine `wavetable` is gone,** and with it `Load waves?`. It took up half of the LXR's flash, and that space makes the development of further features possible. Other engines can take its place: `particle` for noise and crackle, and `VA` for morphing through the classic waveforms with `shp`.

**What may sound different in older projects:** voices with the engine `wavetable` now play `VA`, a saw with the same sub octave; what moved `pos` moves `shp`. And if `wtf` was off, as it was from the start, low notes of the classic waveforms are brighter now.

**Before you save an older project:** it opens with its first 32 patterns, and its songs leave out the others. Patterns 33 to 64 stay on the card until you save the project to the same place. If you need them, save to another place or copy the project's folder to a computer first.

Everything else is the same as in 1.15b.

## What it adds to OpenElixir-02

- **USB audio:** each voice on its own channel to the computer or the Main Out in stereo, two stereo returns for a synth and effects, plus MIDI.
- **FX sends:** two per voice, one to the effect and one to the reverb.
- **The SD card as a USB drive,** without taking it out.
- **Synced delay** for the effect bus.
- **Tape delay** with flutter and saturation.
- **Spiral delay:** echoes that climb, fall or turn metallic, also as chorus, phaser, resonator and wobble.
- **Stereo spread** for the delays.
- **Performance effects** on step buttons 8-16.
- **Selected breaks:** hold steps and only these play.
- **Temporary changes** while PERF is held.
- **Control all:** one knob for all voices.
- **Reverb** behind the effect, with a tail of up to about 15 s.
- **Master compressor with ducking:** voice 1 (the kick) ducks all other voices, the FX bus and USB audio.
- **Three band EQ** behind the compressor.
- **New voice engines:** String and Particle (from Mutable Instruments Plaits by way of
  [SHARD-02](https://github.com/olloylv/shard-lxr02)), Sine and FM (from MONO2K) and VA
  (from Plaits), for any voice.
- **Samples** of any length straight from the SD card, on one voice, also cut into slices.
- **MIDI tracks** for VSTs and external synths, with their audio back in by USB.
- **Scales:** one root note and scale for the kit, switched on per voice, so random knob turns stay in key.
- **Track speed:** each track at its own speed, from a quarter to four times, with triplets.
- **Rotate a track** against the others.
- **Several steps at once:** hold them and turn a knob.
- **Track settings:** probability, random velocity, humanizer and Game of Life for all steps of a track, and a reset of all its steps.
- **Mikado:** random rhythms and notes for a track, in the kit's scale.
- **Menus that go round:** after the last setting comes the first again.
- **DJ filter by MIDI:** CC 1, resonance NRPN 139.
- **Modal engine** with ring on and rain, and less CPU load.

From OpenElixir-02 come, among others, freely assignable engines, access to kits and patterns of all projects,
song mode and many bug fixes. Kits, patterns and projects of the stock firmware load as before.

All settings are described in the [README](https://github.com/hardweizen/OLXR2-boris#readme).

## Installing

1. Download `LXR_OLXR2-boris_V1.16b.img` below.
2. Copy it to the top folder of the SD card and delete any other `LXR*.img` files there.
3. Switch the LXR-02 off, insert the card, hold the encoder button and switch it on. Keep holding until
   "LXR Updater" appears.
4. Wait for "Update OK!". The start-up screen then shows `OLXR2+boris` and
   `1.16b (OE 1.5)`; OE is OpenElixir.

To go back, install the official firmware from Erica Synths the same way. The `.hex` and `.elf` files are only for
debugging.
