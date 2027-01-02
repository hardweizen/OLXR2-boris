# OLXR2+boris

[![Build](https://github.com/hardweizen/OLXR2-boris/actions/workflows/build.yml/badge.svg)](https://github.com/hardweizen/OLXR2-boris/actions/workflows/build.yml)

Custom firmware for the Erica Synths LXR-02 drum machine, version **OLXR2+boris 1.16b**
(called undboris up to 0.15). 

I hate carrying stuff (well, I think I hate "stuff" in general to a degree). I also hate preparing things in advance. Maybe, because that goldfish brain of mine is not capable of remembering too many things. 

But I like techno and playing live. Which usually requires gear and prep. 

So, the idea here is to build a "improvised techno machine in one box" (maybe two boxes, if you count my iPhone with AUM via USB) 
Obviously a lot of the added functionality are "inspired" by other devices (most of which I owned over the years). So, you might call it my personal "best of" compilation. 

So, you get 
[OpenElixir-02](https://github.com/tunefish777/openelixir-02) 1.5 with USB audio, FX sends, tape and spiral delay, a reverb, a master
compressor with ducking, a three band EQ, performance effects, scales, five more voice engines, long samples straight from the SD card, your own wavetables, MIDI tracks for external
synths, different speed for each track, and loads of randomization options. 


**Download:** [Releases](https://github.com/hardweizen/OLXR2-boris/releases)

**Try it in the browser:** [play it here](https://hardweizen.github.io/olxr2-boris-fm1/synth/), without an LXR-02 and without installing anything. It is the same firmware on a drawn panel, and for the most
part it does the same: only short samples (`stream`), no USB audio, and one stereo output instead of two.

**Manual:** [on the website](https://hardweizen.github.io/olxr2-boris-fm1/manual/) or [here in the repository](docs/manual/index.md)

**All new functions and button combinations at a glance:** [cheat sheet](cheatsheet.md)

Thank you to everyone who made this possible for an non-coding noob like me.

> This is not official Erica Synths firmware and is not affiliated with or approved by Erica Synths.
> You install it at your own risk.

## What is new compared with OpenElixir-02 1.5

### USB audio
Config menu `usb` (global settings, off by default) turns the LXR into a USB audio (UAC2, 44.1 kHz, 16 bit) + MIDI device:

| `usb` | LXR to computer | Computer to LXR |
|---|---|---|
| `off` MIDI only | no audio, USB-MIDI as before | |
| `2ch` Main Out | 1+2: stereo output 1, for recording | 1+2 and 3+4 |
| `6ch` 6 Voices | 1 to 5: voices 1 to 5, 6: voice 6/7 | 1+2 and 3+4 |

With both, the computer sends:

- **1+2, a synth:** into a [MIDI track](#midi-tracks) with `inp` on, otherwise straight to an output (`u12`).
- **3+4, the return of your effects:** to an output (`u34`) and into the reverb.

More about it:

- **Changing `usb`** disconnects the LXR for a moment. `2ch` and `6ch` are two devices for the computer, "OLXR2+boris Stereo" and
  "OLXR2+boris Audio": choose the new one in your DAW.
- **Main Out (`2ch`):** everything that plays on stereo output 1, as it leaves the limiter, with effect, reverb, compressor, EQ and DJ
  filter. What plays on stereo output 2 is not in it, unless only output 2 has cables: then everything plays there and is recorded.
- **Voices (`6ch`):** always sent, mono, whatever their `out` is: after volume, drive and sample rate, before pan, ducking and the
  effects of the LXR. With `out` `off` a voice is heard only through the computer and its sends.
- **Effects of the computer:** send the voices to them in your DAW and their output (100 % wet) to channels 3+4 of the LXR. They are
  late by the buffers of the computer: use small ones.
- **`u12` and `u34`** (config menu) are the outputs of 1+2 and 3+4: `St1`, `St2` or `off`. If a track takes in 1+2, `u12` shows that
  track, e.g. `Tr3`. 3+4 also have a send to the [reverb](#reverb), `usb`.
- The master compressor ducks both. 1+2 have no volume control or limiter, 3+4 go through the DJ filter and the limiter.
- **The computer's audio in the recording:** with `6ch` never, the channel of a MIDI track is silent. With `2ch`, 1+2 are not recorded
  when they go straight to an output. They are when a MIDI track takes them in, and so are 3+4 on output 1 or in the reverb. To
  avoid feedback, don't let the DAW play the recorded track on those channels: switch its monitoring off.
- The outputs `U1`, `U2` and `U12` of earlier versions are gone. Kits with them play on output 1.

### SD card on the computer
No more taking the card out: connect the LXR by USB, press SHIFT + CONFIG until `SD card to USB?` appears and click the encoder. The card then is a drive on the computer,
for wavetables, samples, backups and firmware updates.

- The sequencer and all sound stop meanwhile, USB audio and MIDI too.
- **Eject the drive on the computer** when you have finished. The LXR then reads the card, loads new wavetables and is back with the kit and pattern you were working on.
  Projects that you changed on the computer have to be loaded again.
- **Firmware update:** copy the `.img` onto the card, eject, switch off, then switch on with the encoder held.
- USB is slow here (full speed, below 1 MB/s): for many large samples a card reader is faster.

### FX sends
Every voice has two sends on the 3rd screen of its MIX page (press MIX again), after volume and pan:

| Setting | What it does |
|---|---|
| `fx` | send to the effect of the FX page (delay, tape delay, spiral delay, drive, ring modulator, compressor) |
| `rev` | send straight to the reverb, past the effect |

- `out` on the 2nd screen sets where the dry sound goes. `FX` is no longer in that list, the sends replace it.
- The effect has no dry/wet any more; the send level does that. Effect and reverb play on the `out` of the FX page.
- The first screen of the FX page has the effect, its output and type, the second its four settings together.
- The master compressor stays last: voice 1 ducks effect and reverb too.
- Voices 6 and 7 share their sends. By MIDI: NRPN 163-168 (`fx`) and 169-174 (`rev`).
- Older kits: a voice on `FX` with a `d/w` up to 67 % gets its dry sound on the FX page's `out` and the matching sends when
  the kit loads. That is as before up to 50 %, except that drive and compressor get less level and sound cleaner. Above 67 % it stays on `FX`
  and loses the dry part: it plays only through the effect until you change `out`.

### Synced delay
The delay `del` and the tape delay `tap` have two types: `Fre` has a free time, `Syn` plays its echoes in time with the tempo, the LXR-02's own or an
external clock. `tim` then chooses a note length, T = triplet, D = dotted: `32` `16T` `16` `8T` `16D` `8` `4T` `8D` `4`. It starts with `8D`, a dotted 1/8.
The effect `del` starts with `Syn` when you choose it, also in new kits.

- `ton` and `fbk` work as before, `rng` has no function and is hidden. The echo is mono until you turn up `spr`.
- The delay holds 0.74 s. A note that is longer at a slow tempo is halved and so stays in time: `8D` below 61 bpm, `4` below 81 bpm.
- Going back to `Fre` brings back the time from before.
- Saved with the kit. Versions before 0.11 play such a kit with the ping-pong delay.
- The ping-pong delay `Pp` is gone, `spr` takes its place. Older kits with it get `Fre` with the same time and full `spr`.

### Stereo spread
`spr`, the 4th knob on the first screen of `del`, `tap` and `spi`, makes the echoes wider. With `del` and `tap` the right side comes later than
the left, by up to half the time. With `spi` both sides have the same time, but turn apart. 0 is mono.

### Tape delay
The effect `tap` is a delay on a worn tape.

| Setting | What it does |
|---|---|
| `typ` | `Fre`: free time. `Syn`: in time with the tempo, as with the [synced delay](#synced-delay) |
| `tim` | time, 1 ms to 0.74 s, or the note length. Turning it bends the pitch of the echoes |
| `flu` | flutter: the tape runs unsteadily, from a slight movement to seasick |
| `sat` | saturation: louder echoes are pressed together and get warmer and darker every time round |
| `fbk` | feedback up to 110 %, softly limited: above 115 the echoes don't end by themselves |

Saved with the kit. Versions before 1.13b play such a kit without an effect.

### Spiral delay
The effect `spi` is a delay with a frequency shifter in its loop: every echo is a few or a lot of Hz higher or lower than the one before. The echoes
climb, fall, drift out of tune or turn into metal. It is not a pitch shifter, so the overtones don't stay in tune, and that is the fun of it.

| Setting | What it does |
|---|---|
| `frq` | frequency, the shift per echo. 0 is off, 1 to 28 are slow, 0.05 to 30 Hz. From 29 on every step is a semitone, C1 (33 Hz) to A#6 (1865 Hz) |
| `tim` | time: 1 ms to 0.74 s, without sync. Turning it bends the pitch of the echoes like a tape |
| `sid` | sideband, the direction: left down, right up, in the middle both at once |
| `fbk` | feedback up to 110 %, softly limited: above 115 the echoes don't end by themselves |

A dot in front of `frq`, e.g. `.53`, marks the root (`roo`) and the fifth of the kit's scale. A voice that plays the root gets echoes that fit.

`pre`, the 3rd knob on the first screen, is a preset to start from. Choosing one sets the four knobs, and then you can turn them as you like:

| `pre` | Sounds like |
|---|---|
| `Spi` | spiral: echoes that climb by a D3 (147 Hz) each time |
| `Cho` | chorus: short echoes, slightly out of tune |
| `Pha` | phaser: a very short time and a slow `frq`. The dry sound has to be there too, so leave `out` of the voice on |
| `Res` | resonator: no shift, a short time and a lot of `fbk` make a tuned ring. `tim` is its pitch |
| `Wob` | wobble: a slow shift both ways makes the echoes pulse |

- An LFO or the step automation can move all four settings.
- `del`, `tap` and `spi` each keep their own settings. They come back when you return to them, until you load a kit.
- Saved with the kit. Kits from 1.11b and 1.12b are converted when you load them: `frq` goes to the nearest new value, and a synced `tim` becomes
  the time it has at the current tempo. Step automation of `frq` and `tim` is not converted, so check it. Older versions play a kit saved with
  this one at another `frq`.

### Reverb
Behind the effect of the FX page (e.g. the delay), with a tail of up to about 15 s. Press SHIFT + FX again for
the next screen, or turn the encoder past the last effect parameter.

| Setting | What it does |
|---|---|
| `fx` | how much of the effect goes on into the reverb, 0 = none |
| `usb` | how much of USB channels 3+4 goes into the reverb, 0 = none |
| `dec` | decay time |
| `dmp` | damping: how much darker the tail gets |

### Master compressor with ducking
On the screens behind the reverb. It always listens to voice 1, whatever output that uses, and ducks all other
voices, the FX bus and incoming USB audio. Voice 1 always keeps its level.

| Setting | What it does |
|---|---|
| `thr` | threshold for the level of voice 1: the lower, the longer its decay goes on ducking (`tre` before 0.14) |
| `atk`, `rel` | attack time and release (1 ms - 2 s, fine steps up to 20 ms) |
| `duc` | ducking level: how deep, 0 = off to 48 dB, fine steps at the bottom |

Before 0.14 there were also a ratio `amt` and `d/w`. Kits with the defaults of these (127 and 100) sound the same. In others `duc` is
set to the same depth when they load; with a lower ratio they can duck longer or a little more than before.

### Three band EQ
On the screen behind the compressor. It works on everything on the outputs, like the EQ of a DJ mixer; behind it come only the
DJ filter and the limiter.

| Setting | What it does |
|---|---|
| `low`, `mid`, `hi` | below about 200 Hz, around `frq`, above about 4 kHz: 0 in the center, left down to -26 dB, right up to +6 dB |
| `frq` | center frequency of the mids, 160 Hz to 6.3 kHz, 64 = 1 kHz, like the sweepable mids of an analog mixer |

- In the center a band takes no CPU time.
- Not in the EQ: USB channels 1+2 when they play directly on an output, and the voices sent to the computer (`6ch`).

Reverb, compressor and EQ are saved with the kit; older kits load with all of them off. New (init) kits have a delay that goes
on into the reverb with 50: turn up a voice's `fx` to hear it.

### Five more voice engines
For any voice: select it, then SHIFT + KIT (or NRPN 98).

- **String:** a plucked string, from guitar-like to sitar and stiff, metallic strings
- **Particle:** random grains through resonators or a small diffuse room
- **Sine:** a sine with wavefolder, sub, harmonic, noise, pitch sweep and click, for basses, toms and kicks
- **FM:** a sine with two modulators, for bells, metal and hard basses
- **VA:** a virtual analog synth for basses: two oscillators from triangle over saw to pulse, sub, filter envelope and
  glide. Based on the virtual analog models of Plaits; starts with the `LP2` filter

When its engine changes, a voice keeps its output and sends, and the envelope, filter and main settings that you have changed. The rest starts with the
engine's standard settings, listed in [docs/ENGINE_DEFAULTS.md](docs/ENGINE_DEFAULTS.md).

The modal engine from OpenElixir-02 has two additions: with `rgo` a new hit adds to what is still ringing, and the exciter `rai` is rain, random drops on metal, wood or a
drum skin with the density `den`. See the [cheat sheet](cheatsheet.md#modal-ring-on-and-rain).

The original drum engine now also works as a bass: a note that starts while the one before still sounds no longer clicks.

The bass drum TRX-BD of 0.3 and 0.4 is gone; kits with it load with a similar kick of the Sine engine.

Settings of all engines: [docs/ENGINES.md](docs/ENGINES.md).

### Samples from the SD card
The engine `stream` (SHIFT + KIT) plays WAV and AIFF files straight from the SD card, however long they are: loops, vocals, field recordings, whole backing
tracks. One voice of a kit can have it; on the others the engine menu shows which one, e.g. `[stream] on v2`.

- **Files:** put them into a folder `streams` on the SD card. WAV or AIFF (PCM, not compressed), 16 or 24 bit, mono or stereo. 44.1 kHz with 16 bit is best; other rates up to
  96 kHz play at the right pitch too. Stereo files play in stereo.
- **Choosing:** a click on `smp` on the OSC page opens a list with the folders and the files. A click on a folder opens it (`back...` leads out again), a click on a file loads it. Up to 32 folders below `streams`.
- **Numbers:** `smp` is the number of the file within its folder, for turning through the folder or for steps. A name that starts with three digits (`007_VOX.WAV`) always has this number, the
  others fill the free ones in alphabetical order. Up to 128 files per folder; the LXR shows the card's short names of 8 characters.
- **Parts of a file:** `sta` is where a hit starts, `len` how many steps it lasts (`all` = to the end). With `lop` = `on`, an LFO on `sta` moves through a long file piece by piece, in time.
- **Slices:** `lop` on `8`, `16` or `32` cuts the file into that many equal slices, `t8`, `t16` or `t32` at its strongest attacks. `sta` is the number of the slice, a hit plays it once. Steps, an LFO or velocity can choose it: for chopping drum loops.
- **Long samples:** with `trg` = `run`, steps are ignored while the sample plays. So it runs on over the repeats of the pattern, and over pattern
  changes with the same kit. When it is over, the next step starts it again. `new` starts it at every step. With `lop` on it repeats.
- **Stopping it:** a step with velocity 0, muting the track or stopping the sequencer.
- **As on any voice:** filter, amp envelope, drive, LFO, velocity, sends, performance effects. `coa` 0 is the original speed; tuning and step notes
  change speed and pitch together, up to two octaves up. With `dec` at the top the sample plays to its end.

Details: [docs/ENGINES.md](docs/ENGINES.md#stream).

### Your own wavetables
The engine `wavetable` (SHIFT + KIT) plays wavetables from the LXR's own memory, on as many voices as you like and without the card.

- **Loading:** put WAV or AIFF files into a folder `wavetable` on the SD card. The first five are loaded, in the order of their numbers or names (16, 24 or 32 bit, also float, stereo is mixed to mono).
  This happens when you switch the LXR on, and only if the files on the card are new or changed; then it takes some seconds. To load them by hand, press SHIFT + CONFIG until `Load waves?` appears and
  click the encoder: the sound stops meanwhile.
- **Files:** ready-made wavetables with 2048 samples per cycle (Serum and others), single cycles, or any other sound: then a small window of it becomes one cycle. One wavetable with 256 cycles
  takes half of the memory.
- **Playing:** `wav` chooses the file (as many as are loaded), `pos` moves smoothly through it, by knob, per step, by velocity or LFO. `len` is the length of the window for files that aren't ready-made wavetables.
  `sub` adds a sub octave, `swv` chooses its wave: a dirty triangle, a soft square or the wavetable itself.

Details: [docs/ENGINES.md](docs/ENGINES.md#wavetable).

### MIDI tracks
With the engine `midi` (SHIFT + KIT) a track plays a VST or an external synth instead of its own sound: the sequencer with
everything it can do sends notes, and the knobs send MIDI CCs, on the voice's MIDI channel (`ch`), by USB and the MIDI jack.

- **Notes:** `coa` transposes, `qnt` keeps them in the kit's scale, `gat` sets their length from 1/8 step to 64 steps of the track or
  `hold`.
- **CCs:** 17 per track, e.g. attack 73, decay 75, sustain 79, release 72, cutoff 74, resonance 71, mod wheel 1 and 16-25
  for anything else. Step automation, LFO and velocity can move them, and they are saved with the kit.
- **Audio back in:** with USB audio on, `inp` on the OSC page takes the computer's audio (channels 1+2, stereo) into the track.
  Volume, pan, sample rate, drive, `out`, both sends and ducking then work on the VST as on any voice. All MIDI tracks share this one stereo input.

Give the track a channel of its own: by default all voices send on the same one. The table of all CCs is in the
[cheat sheet](cheatsheet.md#midi-track-engine-midi).

### Scales
Every voice can be limited to the notes of a scale: turn any tuning knob or play random notes, it stays in key.

- **Root and scale** are set once for the kit: press PERF until `roo` and `scl` appear, or turn the encoder past
  the last parameter. Major, minor, minor and major pentatonic, blues, dorian, phrygian, harmonic minor, root + fifth.
- **Switch per voice:** `qnt` on its OSC page. `coa` then shows the note it plays.
- The sum of coarse tuning, step note (also MIDI notes) is moved to the nearest note of the scale, `fin` has
  no effect. Pitch envelope and LFOs stay free. A new root or scale is heard from the next hit on.

### Track speed
Every track can run at its own speed, like "scale per track" on Elektron devices or "track scale" on the OP-XY. SHIFT + LAST STEP opens the
screen `Length Scale` with the length `len` (knob 1) and the speed `spd` (knob 2). The encoder changes the one marked `>`, a click switches.
Press LAST STEP again for `All`: then both are for all tracks. The step buttons still set the last step.

| `spd` | A step is a | Steps in a bar |
|---|---|---|
| `/4` | 1/4 | 4 |
| `/2` | 1/8 | 8 |
| `3/4` | 1/8 triplet | 12 |
| `x1` | 1/16 | 16 |
| `3/2` | 1/16 triplet | 24 |
| `x2` | 1/32 | 32 |
| `x4` | 1/64 | 64 |

- **In time:** all tracks follow the same clock. If you change the speed while playing, the track jumps to where it would be if it had always run at that speed.
- **Pattern change:** when the track that takes the longest is through. 16 steps at `/2` last two bars. With `3/4` and `3/2` that can be
  between two 1/16; the next pattern then starts at the next 1/16. With a length of 12 or 24 it fits the bar.
- **Shuffle** moves every second 1/16, as before. The steps in between share the time evenly.
- **With the step:** flam, `shf` and the gate time of [MIDI tracks](#midi-tracks) get longer or shorter with it. At `x4` a flam has at most 6 hits. Conditions
  and Game of Life count the track's own passes. The humanizer stays the same in milliseconds.
- **Not with it:** rolls and the [performance loops](#performance-effects) keep their tempo.
- Saved with the pattern. Older patterns load with `x1`, and versions before 0.18 ignore it.

### Rotate a track
`mov` on the first screen of SHIFT + PERF (knob 4) moves all steps of the selected track by up to 16 steps, later or earlier, while the other tracks stay where they are. Turn a hi-hat or
a tom against the kick and you get a new groove from the same steps. It also goes well with the Euclid generator on the same screen.

- **The real steps:** the step LEDs move along, and every step keeps its note, velocity, probability, condition, flam, shift and automation.
- **Round the track:** within its length, over all bars. What goes out at the end comes in at the start.
- **Back:** at 0, where the knob catches, the steps are where they were. 0 is the pattern as it was last loaded or saved. SHIFT + RELOAD or a pattern change brings back the saved one.
- **Keep it:** save the pattern, as after any other change. `mov` then starts at 0 again. Also after a change of the track's length, clearing it or a new Euclid rhythm.
- It took the place of `mrp` (morph), which is still on the PERF page.

### Mikado: random patterns
Like the sticks of the game: two knobs throw a new pattern for the selected track, on the third screen of SHIFT + PERF (press it three times):

| Setting | What it does |
|---|---|
| `den` | density, the rhythm: how many of the track's steps play, 5 to 100 % in steps of 5 |
| `rng` | range, the notes: how far they go up and down from the root, +-1 to +-24 semitones |

- **Throwing:** a turn throws once, and you hear it right away. While you keep turning, the same throw gets denser or wider. After a pause of a second
  the next turn throws anew, also with the knob at its end.
- **Independent:** `den` leaves the notes alone and `rng` the rhythm. So you can keep a rhythm and throw only notes, also on one of your own or from
  the Euclid generator.
- **Musical:** beats are more likely than the steps between them, at every track speed. Notes come from the [root and scale](#scales) of the kit, also for a
  voice with `qnt` off. The root is the most likely, above all on the first beat of a bar, then the fifth; the further away, the rarer. The middle is the root
  next to what the voice plays with C4. A new root or scale counts from the next throw on.
- **Back:** `off` brings back the rhythm or the notes from before, until you leave the screen or change the track or the pattern. After that, SHIFT + RELOAD
  brings back the saved pattern and kit.
- The result are normal steps in the pattern, within the length of the track: edit and save them like any others. Velocity, probability, conditions and
  the rest of the steps stay. For the thrown pattern as it is, `not` should be 0.

### Probability, random velocity, humanizer and Game of Life
Four settings for all steps of the selected track, on the second screen of SHIFT + PERF (press it twice, or turn the
encoder past the Euclid generator). They go in steps of 5 %, a quarter turn of a knob for all:

| Setting | What it does |
|---|---|
| `prb` | probability of the whole track. It multiplies that of each step: a step with 50 % on a track with 50 % plays a quarter of the time |
| `vel` | random velocity: every hit is up to this much softer than the velocity of its step, 0 = off. With 30 %, a step with 120 plays at 84 - 120 (called `rnd` up to 0.12) |
| `hum` | humanizer: hits come slightly early or late. At 100 % mostly within 7 ms, never more than 20 ms |
| `not` | Conway's Game of Life: steps switch on and off and change their notes. A higher value changes more steps |

- **`hum`** drifts like a player instead of scattering at random: the timing wanders slowly around the beat, as measured in
  [human rhythms](https://doi.org/10.1371/journal.pone.0026457). Each track drifts on its own. The first step of a pattern is never early.
  When tracks 6 and 7 (closed and open hi-hat) play in the same step, 6 moves with 7, so that it never cuts it off.
- **`not`, Game of Life:** the track lives on by itself, rhythm and melody, like in
  [Xynthesizr](https://phonolyth.com/products/xynthesizr). Behind it lies a grid of its steps by up to 16 notes of the scale, about an octave up and
  down from the average note of the track. The first pass plays the pattern as programmed; each step brings a small group of living cells around its
  note, a single one would die at once. Whenever the track starts over, [Conway's rules](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life)
  make the next generation: a cell with 2 or 3 living neighbours lives on, one with exactly 3 is born, all others die.
  - A step with a living cell plays, also one you didn't program; a step without is silent. Of several cells it plays a newborn one,
    each track has one voice.
  - The value sets how many steps follow the cells, always the same ones: 50 % is half of them, 100 % all. The others play as programmed.
  - It doesn't return to the programmed pattern by itself: when the cells stand still or die out, and after 24 generations at the latest, a few new
    ones drop into the grid as it is. Start, a pattern change and changed steps begin again from the pattern.
  - The pattern itself stays as it is, also on the step LEDs. New steps are as loud as the programmed one before them.
- It uses the root and scale of the [kit](#scales), also for a voice with `qnt` off. All hits of a flam share one note. Works on MIDI tracks too.

The steps keep their own values: back at 100 % and three times 0 %, all is as before. All four are saved with the pattern; older
patterns load with 100 % and 0 %, and versions before 0.13 ignore `hum` and `not`.
Up to 1.15b the upper half of `not` was random notes: patterns with them now play their own notes.

### Conditions: steps that don't play every time
`cnd` on the first screen of the step menu (SHIFT + VOICE) sets in which passes of its track a step plays, like the A:B conditions of
Elektron devices: `1:2` the first of every two, `2:2` the second, then `1:3` to `3:3` and `1:4` to `4:4`; `off` is always.

- **For fills:** a step with `FIL` plays only while you hold the [performance effect](#performance-effects) `Fill` (PERF, step button 12). One with `XFI`
  is left out as long as you hold it. So a pattern can have its fill built in: put the extra hits on `FIL` and what would be in their way on `XFI`.
- Every track counts its own passes, so tracks of different length drift apart. Start and pattern change begin with pass 1; in a song a
  repeated pattern goes on counting.
- The probability of the step and the track still applies: `1:2` with 50 % plays a quarter of the time.
- A held loop effect keeps repeating what played when it was pressed.
- Saved with the pattern. Older patterns load without conditions, versions before 0.13 ignore them, and versions before 1.16b play steps with `FIL` and `XFI` always.

### 32 patterns
From 1.16b on a project has 32 patterns instead of 64, as on the FM-1, in two banks (PAGE buttons on the pattern page). Kits and songs stay 64. That makes room
in the LXR's memory for new functions.

- **A project with 64 patterns** opens with its first 32. Songs leave out entries with the others, also a `REP` right behind them.
- **The card keeps patterns 33 to 64 until you save** the project to the same place. To keep them for good, save to another place, or copy the project's folder
  `projNN` to a computer first. Version 1.15b opens it as before.

### Sound settings per step
On a voice page, hold a step button for half a second until it blinks, turn a knob and let go: this step plays with the new value, the others
stay as they are. Up to two settings per step. An LFO or the velocity on the same setting moves it around the value of the step.

### Change several steps at once
Hold several step buttons, up to all 16, and turn a knob (or the encoder on a selected setting). The held steps blink.

- **Step menu** (SHIFT + VOICE): `vel`, `nte`, `prb`, `flm`, `shf` and the automation values go up or down from the value of each step, so
  accents stay and melodies are transposed. `cnd` and the automation targets become the same for all.
- **Voice pages:** hold the first step until it blinks; every step you then add joins at once. The sound setting you turn moves from the
  value of each step; steps without one start from the kit's. Lists like the waveform become the same for all. It ends when the last button
  is let go.
- **At the limit** a step stays there while the others go on. As long as you hold the buttons, turning back restores the distances.
- The display shows the step pressed last. Pressing the selected step again in the step menu still shows the next screen, now when you let go
  and only if you changed nothing.

### Reset all steps
Hold SHIFT, press COPY, choose `clear [steps]?` with the encoder and press COPY again: all steps of the selected track go back to note
C4, velocity 127, probability 100 %, without condition, shift and automation; the track's `prb`, `vel`, `hum` and `not` too. Which steps are
on, flam, the track length and speed stay.

### Performance effects
Press PERF and hold one of the step buttons 8-16: the effect plays as long as you hold it. It needs no settings and changes nothing
in the kit or the pattern.

| Step button | Effect | While held |
|---|---|---|
| 8 | `Swap` | the kick pauses, the other tracks play each other's rhythms: for breaks |
| 9 | `Loop 4` | repeats a 1/4 (4 steps) |
| 10 | `Loop 8` | repeats a 1/8 (2 steps) |
| 11 | `Loop 16` | repeats a step |
| 12 | `Fill` | plays the steps with the [condition](#conditions-steps-that-dont-play-every-time) `FIL` and leaves out those with `XFI` |
| 13 | `Low-pass` | closes over two bars |
| 14 | `High-pass` | opens over two bars |
| 15 | `Dub` | all voices into the delay and the reverb; the echoes grow into a wall of noise within about two bars, while the voices themselves fade out. In the end you only hear the echoes, about as loud as the beat was. A high-pass keeps the bass out of both and rises from 200 to 800 Hz over one bar |
| 16 | `Short` | cuts every sound to about 60 ms |

- **Swap** throws a new mix each time you press, and keeps it as long as you hold (a new pattern gets a new one). It starts and ends with a 1/16.
  Tracks 2 to 7 get the rhythm of another track: its steps with velocity, probability, condition, flam, length and speed. Each sound keeps its own
  notes and plays the one of its last own step, so a bass line follows its melody in another rhythm. Empty and muted tracks stay out. Track 1
  always counts as the kick: it pauses, and so does its ducking, but its roll on step 1 still works. Step automation keeps controlling the setting it was made for.
- **Fill** does nothing in a pattern without these conditions. It counts from the next step on, so press a little early.
- **Loops** repeat the steps of the 1/4, 1/8 or 1/16 in which you press, always on the beat. If there is no hit in it, the last one with a hit is
  repeated. They work on MIDI tracks too. The pattern goes on silently underneath: let go and it is where it would have been.
  Hold several and the last one pressed plays.
- **Filters** use the DJ filter: they start at the position of its knob and go back there. Only one of the two plays at a time.
- **Dub** ends quickly: the noise is gone about two seconds after you let go, only the reverb rings on with the kit's `dec`. The reverb sends rise
  over the first bar. The voices are back at once. It uses the kit's `del`, `tap` or `spi`. With another effect or none, a synced delay (`8D`) takes its place while you hold the button; its
  echoes then fade out within a second. The dry sound keeps its bass.
- **Short** leaves delay and reverb ringing. MIDI tracks send their note offs earlier; audio coming in by USB is not cut.
- Effects can be combined, e.g. `Fill` with `Loop 16`, `Loop 16` with `Short` or `Loop 4` with `Swap`.

### Selected breaks
Press SHIFT + PERF, let go of SHIFT and hold one or more step buttons: all tracks play only these steps, one on every 1/16, in a loop. Like the step jump
of a Volca Sample, but with as many steps as you have fingers.

- **The order is the one in which you press them:** 5, 1, 7 plays 5-1-7-5-1-7. One step alone repeats, three make a loop of 3/16 against the beat. Steps you
  add join at the end, steps you let go of drop out.
- **Always in time:** every change comes with the next 1/16. Let go of all and the pattern is where it would have been.
- **The buttons are places in the pattern,** in the bar you see. Tracks with their own length or speed play what they have there, counted from the start of the
  pattern: a track of 12 steps plays its step 1 on button 13, and a track at half speed has a new step on every second button only.
- Velocity, notes, flam, probability, conditions and mutes count as always. Steps that are shifted early play on the beat.
- Nothing is saved or changed in the pattern. You can open another page while you hold the steps and turn its knobs.

### Temporary changes
Hold PERF, press a page button (OSC, FILTER ...) and turn knobs: when you let go of PERF, everything is as before. For breaks and build-ups
you can bend as many settings of as many voices as you like and drop back to the original sound in one go.

- **The voice buttons select voices** once a page is open. On the PERF page itself they mute as always, and its knobs are temporary too while
  you hold the button: tempo, morph, shuffle, DJ filter.
- **Keep it:** press REC before you let go. The display shows `Changes kept` and the new values are the kit's current settings, as if you had
  turned the knobs normally. To have them in the kit for good, save it. What you change after REC is temporary again.
- Rolls and performance effects work at the same time.
- Engine, effect type, delay type, mutes and the settings of steps and tracks don't go back, nor does anything you load. With recording on, the
  knob movements are recorded as step automation and stay.
- A short press of PERF on its page still goes to the next screen (it does so when you let go).

### Control all
Hold PERF, press SHIFT, then a page button: now a knob changes its setting on all voices at once. Close all filters, shorten all decays, and when
you let go of PERF, everything is as before.

- **The order counts:** PERF first, then SHIFT. SHIFT first opens the track screens.
- **SHIFT only switches it on.** You can let go of it: its light stays on and it goes on until you let go of PERF.
- **Up or down from its own value:** each voice moves by the same amount, so the kit keeps its balance. A voice that gets to the end of the range waits there
  until the others come back. Switches and lists (filter type, LFO wave) are set alike on all voices.
- **Settings that every voice has** (filter, envelope, volume, LFO, sends ...) change on all of them, also on the kick. Those of an engine
  (e.g. the detune of `VA`) change on the voices with the same engine.
- **Left alone:** voices with the engine `midi`, outputs, MIDI channels and notes, track lengths, targets of LFO and velocity.
- **The other buttons** do what they do while PERF is held: the voice buttons select voices on a voice page and mute on the PERF page, the step buttons
  play rolls and effects, REC keeps the changes. Press SHIFT again and hold it for bigger steps.

### DJ filter
The filter is a live control: it is not saved and stays where it is when the pattern changes. SHIFT + RELOAD switches it
off, together with going back to the saved pattern and kit.

CC 1 (mod wheel) moves the filter: 0 low-pass closed, 63 off, 127 high-pass closed. The resonance is NRPN 139
(CC 99 = 1, CC 98 = 11, CC 6 = value), because no second CC was free. Some DAWs send CC 1 = 0 on stop, which
closes the filter: turn `dj` back to the middle or press SHIFT + RELOAD.

### Menus that go round
Turn the encoder past the last setting and you are back at the first one, also backwards: from the effect it is one click to the EQ. On the
voice pages it goes round the screens of the same button (e.g. the three of MIX). Lists like engines, kits and patterns, and the values
themselves, still stop at their ends.

If you don't like it: `wrp` (menu wrap) in the config menu, `on` or `off`. Press SHIFT + CONFIG until it appears. `on` is the standard, and the
setting is saved for the whole LXR, not with the kit.

### Output level
`lvl` in the config menu, next to `wrp`: 0, -3, -6, -9 or -12 dB for both outputs, behind the limiter. For headphones that distort. What the computer
records by USB stays at full level. Saved with the settings of the project; opening a project from before 1.15b leaves the level as it is.

### MIDI under load
- Nothing gets lost on USB input: the computer waits when the LXR-02 is busy. USB MIDI and its clock also go on while a kit is loaded or saved.
- When an output can't keep up, CCs are left out first. Clock goes ahead of everything else at the MIDI jack, and messages are never cut in half.
- MIDI Continue goes on where Stop came, or at the song position the DAW sends. (Start still begins at step 1.)

### If something goes wrong
- **Crash:** the LXR falls silent and shows `Crash! Restart` with a code in the second line. Switch it off and on again. A photo of
  the code helps to find the cause.
- **SD card pulled out or not answering:** loading and saving give up after a few seconds instead of blocking the controls for good.

### Under the hood
- The Modal engine needs less CPU: about 45 % less while ringing.
- NRPN 98 now also switches the menu and the kit to the Modal engine, not only the sound.

## What comes from OpenElixir-02

Everything else, among others the assignable voice engines with Modal, loading kits, voices and patterns from
any project, song mode, 64-step Euclid generator, DJ filter, LFOs on the whole unit, readable values
and many bug fixes. It is described in the
[README of OpenElixir-02](https://github.com/tunefish777/openelixir-02#readme) and its
[release notes](https://github.com/tunefish777/openelixir-02/releases). Its step arp is gone since 0.17: steps with an arp in older
patterns play as plain flams.

Kits, patterns and projects of the stock firmware load as before. Stock issues kept on purpose:
[docs/KNOWN_ISSUES.md](docs/KNOWN_ISSUES.md).

## Installing

Copy `LXR_OLXR2-boris_V<version>.img` to the top folder of the SD card ([by USB](#sd-card-on-the-computer) from 1.00b on) and delete any other `LXR*.img` there. Hold
the encoder while switching on until "LXR Updater" appears, and wait for "Update OK!". The official firmware
can be installed again the same way.

## Building

```sh
cmake --preset release      # add -DARM_TOOLCHAIN_DIR=<toolchain>/bin if arm-none-eabi-gcc isn't on PATH
cmake --build --preset release
```

The update file is in `build/release/`. Requirements, options and development details:
[README_LXR.md](README_LXR.md).

## Sources

| Project | Used for |
|---|---|
| [OpenElixir-02](https://github.com/tunefish777/openelixir-02) by tunefish777 | the firmware this one is based on |
| [LXR V2 firmware](https://github.com/erica-synths/lxr-desktop-app) by Erica Synths | the original firmware |
| [SHARD-02](https://github.com/olloylv/shard-lxr02) | integration of String and Particle in the LXR-02 |
| [MONO2K](https://github.com/InigoHernandez/mono2k) by Iñigo Hernández | Sine and FM |
| [Mutable Instruments Plaits](https://github.com/pichenettes/eurorack) by Emilie Gillet | String, Particle and VA |
| [TinyUSB](https://github.com/hathach/tinyusb) | USB audio |

All third-party components and their licences: [NOTICE.md](NOTICE.md).

## Licence

GPL-3.0-only, with the additional terms in [NOTICE.md](NOTICE.md); see [LICENSE](LICENSE). "Erica
Synths", "LXR" and "LXR-02" are trademarks of Erica Synths, and the LXR hardware is their property.
