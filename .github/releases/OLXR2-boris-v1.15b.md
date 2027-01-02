<!-- title: ring on and rain for modal, sliced loops, output level -->
Custom firmware for the Erica Synths LXR-02 drum machine, based on
[OpenElixir-02](https://github.com/tunefish777/openelixir-02) 1.5. Not official Erica Synths firmware;
you install it at your own risk.

**This is a beta release.** It is not recommended to be used in an actual live show, though the author personally doesn't care and does it anyway.
If you notice any strange or faulty behaviour please get in touch so we can fix it.

## New in 1.15b

- **Ring on for the engine `modal`:** with `rgo` (MOD page), a new hit adds to what is still ringing instead of cutting it. 0 is the sound as before, 127 keeps everything. For bells, strings and rolls with a long `dmp` and `dec`.
- **Rain:** `exc` = `rai` hits the material at random, with random strength, as long as the envelope is open. `den` (OSC page) sets how dense, from single drops to a hiss, and an LFO can move it.
- **Output level:** `lvl` in the config menu turns both outputs down by 3, 6, 9 or 12 dB, for example if headphones distort. Recording by USB stays at full level. It is saved with the project's settings.
- **Slices in the engine `stream`:** `lop` on `8`, `16` or `32` cuts a file from the SD card into that many equal slices. `sta` is the number of the slice, a hit plays it once.
- **Slices at the attacks:** `t8`, `t16` or `t32` cuts at the strongest attacks instead, for loops with swing or without an exact length. The LXR looks for them once after loading, up to 30 seconds of audio.
- Hold a step and turn `sta` to give it its own slice, or let an LFO or velocity choose. `len` makes the slices shorter.
- Older kits sound the same. Older versions play rain as `bow`, and a kit with slices as a normal loop.

Everything else is the same as in 1.13b. There was no release of 1.14b: what was new in it is in here.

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
- **Modal engine** with ring on and rain, and less CPU load.

From OpenElixir-02 come, among others, freely assignable engines, access to kits and patterns of all projects,
song mode and many bug fixes. Kits, patterns and projects of the stock firmware load as before.

All settings are described in the [README](https://github.com/hardweizen/OLXR2-boris#readme).

## Installing

1. Download `LXR_OLXR2-boris_V1.15b.img` below.
2. Copy it to the top folder of the SD card and delete any other `LXR*.img` files there.
3. Switch the LXR-02 off, insert the card, hold the encoder button and switch it on. Keep holding until
   "LXR Updater" appears.
4. Wait for "Update OK!". The start-up screen then shows `OLXR2+boris` and
   `1.15b (OE 1.5)`; OE is OpenElixir.

To go back, install the official firmware from Erica Synths the same way. The `.hex` and `.elf` files are only for
debugging.
