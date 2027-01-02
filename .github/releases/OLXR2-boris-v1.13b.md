<!-- title: tape delay, spiral presets and stereo spread -->
Custom firmware for the Erica Synths LXR-02 drum machine, based on
[OpenElixir-02](https://github.com/tunefish777/openelixir-02) 1.5. Not official Erica Synths firmware;
you install it at your own risk.

**This is a beta release.** It is not recommended to be used in an actual live show, though the author personally doesn't care and does it anyway.
If you notice any strange or faulty behaviour please get in touch so we can fix it.

## New in 1.13b

- **Three delays as effects of their own:** `del`, `tap` and `spi` on SHIFT + FX. Delay and tape run free (`Fre`) or in time (`Syn`).
- **Tape delay** `tap`: `tim` time, `flu` flutter, `sat` saturation, `fbk` feedback up to 110 %.
- **Presets for the spiral delay:** `pre` chooses `Spi` spiral, `Cho` chorus, `Pha` phaser, `Res` resonator or `Wob` wobble to start from.
- **`frq` of the spiral delay goes from 0 to 99:** up to 28 slow, 0.05-30 Hz, from 29 on exact semitones. A dot in front of the number marks the
  root and the fifth of the kit's scale.
- **Stereo spread:** `spr` makes all three delays wider. It replaces the ping-pong delay.
- **`Dub`:** the voices fade out over two bars, so that only the echoes are left, and its noise is no longer louder than the beat.
- The spiral delay has no sync any more.
- Older kits are converted when you load them: ping-pong becomes `Fre` with full `spr` and the same time, and the spiral delay of 1.11b and 1.12b gets
  the nearest new `frq`. Step automation of its `frq` and `tim` is not converted, so check it.
- Older versions play kits with the tape without an effect, and the spiral delay of new kits at another `frq`.

Everything else is the same as in 1.12b.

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
- **Samples** of any length straight from the SD card, on one voice.
- **Your own wavetables** from the LXR's memory, on any voice.
- **MIDI tracks** for VSTs and external synths, with their audio back in by USB.
- **Scales:** one root note and scale for the kit, switched on per voice, so random knob turns stay in key.
- **Track speed:** each track at its own speed, from a quarter to four times, with triplets.
- **Rotate a track** against the others.
- **Several steps at once:** hold them and turn a knob.
- **Track settings:** probability, random velocity, humanizer and random notes for all steps of a track, and a reset of all its steps.
- **Mikado:** random rhythms and notes for a track, in the kit's scale.
- **Menus that go round:** after the last setting comes the first again.
- **DJ filter by MIDI:** CC 1, resonance NRPN 139.
- **Less CPU load** for the Modal engine.

From OpenElixir-02 come, among others, freely assignable engines, access to kits and patterns of all projects,
song mode and many bug fixes. Kits, patterns and projects of the stock firmware load as before.

All settings are described in the [README](https://github.com/hardweizen/OLXR2-boris#readme).

## Installing

1. Download `LXR_OLXR2-boris_V1.13b.img` below.
2. Copy it to the top folder of the SD card and delete any other `LXR*.img` files there.
3. Switch the LXR-02 off, insert the card, hold the encoder button and switch it on. Keep holding until
   "LXR Updater" appears.
4. Wait for "Update OK!". The start-up screen then shows `OLXR2+boris` and
   `1.13b (OE 1.5)`; OE is OpenElixir.

To go back, install the official firmware from Erica Synths the same way. The `.hex` and `.elf` files are only for
debugging.
