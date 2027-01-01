<!-- title: control all and spiral delay -->
Custom firmware for the Erica Synths LXR-02 drum machine, based on
[OpenElixir-02](https://github.com/tunefish777/openelixir-02) 1.5. Not official Erica Synths firmware;
you install it at your own risk.

**This is a beta release.** It is not recommended to be used in an actual live show, though the author personally doesn't care and does it anyway.
If you notice any strange or faulty behaviour please get in touch so we can fix it.

## New in 1.12b

- **Control all:** hold PERF, press SHIFT, and a knob moves the setting on all voices at once, each from its own value. Let go of PERF and everything is
  as before, or press REC first to keep it. SHIFT only switches it on, you can let go of it.
- **Spiral delay,** a new effect after the delay: SHIFT + FX, `typ` `spi`. Every echo is higher or lower than the one before, from slightly out of tune
  to spirals and metal.
- **Four settings:** `frq` the shift per echo (0-2000 Hz), `tim` the time, `sid` down, both or up, `fbk` feedback up to 110 %, softly limited.
- **In time or free:** type `Syn` plays note lengths at the tempo, `Del` goes from 1 ms to 0.74 s. Turning `tim` bends the pitch like a tape.
- With a very short time and a slow `frq` it is a phaser.
- `Dub` builds its noise from the spiral when the kit uses it.
- While PERF is held, SHIFT no longer mutes voices or opens menus. Bigger steps for one voice only are not possible there any more.
- Kits with the spiral delay play without an effect in older versions.

Everything else is the same as in 1.10b.

## What it adds to OpenElixir-02

- **USB audio:** each voice on its own channel to the computer or the Main Out in stereo, two stereo returns for a synth and effects, plus MIDI.
- **FX sends:** two per voice, one to the effect and one to the reverb.
- **The SD card as a USB drive,** without taking it out.
- **Synced delay** for the effect bus.
- **Spiral delay:** echoes that climb, fall or turn metallic.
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

1. Download `LXR_OLXR2-boris_V1.12b.img` below.
2. Copy it to the top folder of the SD card and delete any other `LXR*.img` files there.
3. Switch the LXR-02 off, insert the card, hold the encoder button and switch it on. Keep holding until
   "LXR Updater" appears.
4. Wait for "Update OK!". The start-up screen then shows `OLXR2+boris` and
   `1.12b (OE 1.5)`; OE is OpenElixir.

To go back, install the official firmware from Erica Synths the same way. The `.hex` and `.elf` files are only for
debugging.
