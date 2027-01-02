# Cheat sheet: OLXR2+boris 1.16b

New functions, menus and button combinations of this firmware at a glance. Explanations: [README](README.md), engines and MIDI
in detail: [docs/ENGINES.md](docs/ENGINES.md).

"SHIFT + X" = hold SHIFT, press X. KIT, FX, SONG ... are the functions printed at the step buttons.
Click the encoder on any setting to see its full name and unit.

## Where do I find it?

| I want to ... | Do this |
|---|---|
| change a voice's engine | select the voice, SHIFT + KIT, turn the encoder, click (opens its OSC page) |
| open effect, reverb, compressor, EQ | SHIFT + FX, again for the next screen |
| set root note and scale | PERF, press again until `roo` `scl` appear |
| switch the scale on for a voice | the voice's OSC page: `qnt` |
| open the step menu | SHIFT + VOICE, or press VOICE again while a voice page is open |
| throw a random pattern for a track | SHIFT + PERF three times: `den` rhythm, `rng` notes, see [Mikado](#mikado-shift--perf-third-screen) |
| set probability, random velocity, humanizer and Game of Life of a track | SHIFT + PERF twice: `prb` `vel` `hum` `not` |
| run a track at half, double ... speed | SHIFT + LAST STEP, knob 2: `spd`, see [Length and speed](#length-and-speed-of-a-track-shift--last-step) |
| move all steps of a track later or earlier | SHIFT + PERF, select the voice, knob 4: `mov`, see [Rotate a track](#rotate-a-track-shift--perf-first-screen) |
| play a step only every 2nd, 3rd or 4th time | SHIFT + VOICE, `cnd` |
| build in a fill and play it at the push of a button | `cnd` = `FIL` for its steps, then PERF, hold step 12: [Fill](#conditions-step-menu-first-screen) |
| reset all steps of a track | hold SHIFT, press COPY, turn to `clear [steps]?`, press COPY again |
| send a voice to the effect or the reverb | the voice's MIX page, 3rd screen: `fx`, `rev` |
| play a WAV or AIFF file from the SD card | folder `streams` on the card, SHIFT + KIT, engine `stream`, then `smp` on the OSC page: [samples](#samples-from-the-sd-card-engine-stream) |
| choose a file from a list, with folders | click on `smp`, turn, click on a folder or file: [samples](#samples-from-the-sd-card-engine-stream) |
| stop a long sample | a step with velocity 0, mute the track, or stop the sequencer |
| move through a long file | engine `stream`: `sta` is the start, `len` the length in steps, `lop` = `on`; let an LFO move `sta` |
| chop a loop | engine `stream`: `lop` = `8`, `16`, `32` (equal) or `t8`, `t16`, `t32` (at the attacks), `sta` is the slice: [samples](#samples-from-the-sd-card-engine-stream) |
| play your own wavetables | folder `wavetable` on the card, switch the LXR on, then engine `wavetable`: [wavetables](#wavetables-engine-wavetable) |
| play a VST or external synth from a track | SHIFT + KIT, engine `midi`; then its MIDI channel: MIX page, 2nd screen, `ch` |
| reach the SD card from the computer without taking it out | connect USB, SHIFT + CONFIG, press again until `SD card to USB?` appears, click: [SD card on the computer](#sd-card-on-the-computer) |
| turn on USB audio | SHIFT + CONFIG, press again until `usb` appears: `2ch` or `6ch` |
| record the Main Out by USB | `usb` = `2ch`: [USB audio](#usb-audio) |
| play a loop, filter sweep or dub echo with one button | PERF, then hold a step button 9-16: [performance effects](#performance-effects-perf-hold-step-8-16) |
| play a break: no kick, the other tracks swap their rhythms | PERF, then hold step 8: [`Swap`](#performance-effects-perf-hold-step-8-16) |
| play only the steps I hold, as a loop | SHIFT + PERF, let go, then hold step buttons: [selected breaks](#selected-breaks-shift--perf-hold-steps) |
| change sounds for a moment and get the old ones back | hold PERF, press OSC, FILTER ..., turn knobs, let go: [temporary changes](#temporary-changes-hold-perf) |
| close the filters of all voices, or turn any other setting on all of them | hold PERF, press SHIFT, then FILTER, turn the knob, let go: [control all](#control-all-hold-perf-press-shift) |
| get echoes in time with the beat | SHIFT + FX, effect `del` or `tap`, type `Syn`; note length: `tim` on the next screen |
| let echoes climb, fall, drift out of tune or turn metallic | SHIFT + FX, effect `spi`; on the next screen `frq` how far, `sid` which way |
| get a chorus, a phaser, a resonator or a wobble | SHIFT + FX, effect `spi`, `pre` on `Cho` `Pha` `Res` `Wob` |
| get the worn echoes of a tape machine | SHIFT + FX, effect `tap`; on the next screen `flu` and `sat` |
| make the echoes wider | SHIFT + FX, 4th knob: `spr` |
| use effects of the computer | USB audio on, return them on channels 3+4: [USB audio](#usb-audio) |

On the voice pages, PERF, SHIFT + PERF, FX, CONFIG and the step menu you can also reach the next screen by turning the encoder past the last setting.
The settings go round: after the last one comes the first again, also backwards. Voice pages: round the screens of the same button. Lists (engines, kits, patterns) stop at their ends. Switch it off with `wrp` in the config menu (SHIFT + CONFIG, 5th screen).

## FX sends (MIX page of each voice, 3rd screen)

| Setting | What it does |
|---|---|
| `fx` | send to the effect (delay, tape delay, spiral delay, drive, ring modulator, compressor), 0 = off |
| `rev` | send straight to the reverb, past the effect, 0 = off |

Both come after volume and pan. The dry sound stays on `out`; with `out` `off` only the sends are heard. The effect has no dry/wet any more: the send is the mix.
`FX` is no longer an output. A voice of an older kit can still show it: it then plays only through the effect until you change `out`.
Effect and reverb play on the `out` of the
FX page. Voices 6 and 7 share their sends. Saved with the **kit**.

The MIX page has three screens, press MIX again for the next: `vol pan srt drv` · `out len ch note` · `fx rev`.

Signal path: voices > effect > reverb > master compressor with ducking > EQ > DJ filter > limiter > output level.

`lvl` in the config menu (SHIFT + CONFIG, 5th screen, next to `wrp`) turns both outputs down by 3, 6, 9 or 12 dB, for example if headphones distort. The recording by USB (`2ch`, `6ch`) stays at full level.

## Effect, reverb, master compressor and EQ (SHIFT + FX)

| Screen | Setting | What it does |
|---|---|---|
| Effect 1 | `typ` `out` ... | effect (`off` `drv` `rng` `cmp` `del` `tap` `spi`), its output, its type, ratio or preset, and `spr` for the three delays |
| Effect 2 | | the four settings of the effect together, e.g. `tim` `rng` `ton` `fbk` of the delay (the ring modulator has only `frq`, on the first screen) |
| Delay (`del`) | `typ` | `Fre` free time, `Syn` synced to the tempo (own or external clock). It starts with `Syn` |
| `del` `tap` `spi` | `spr` | stereo spread: 0 = mono. The right side comes later, by up to half the time; with `spi` both sides turn apart |
| Synced delay | `tim` | note length, T = triplet, D = dotted: `32` `16T` `16` `8T` `16D` `8` `4T` `8D` `4`; starts with `8D`. No `rng`. Too long for the delay (`8D` below 61 bpm, `4` below 81 bpm): half the length |
| Tape delay (`tap`) | `typ` | `Fre` free time (start), `Syn` note lengths as above |
| | `tim` | time: 1 ms-0.74 s, or the note. Turning it bends the pitch |
| | `flu` | flutter: how unsteady the tape runs |
| | `sat` | saturation: warmer, more compressed and darker with every echo |
| | `fbk` | feedback, 0-110 %: above 115 the echoes don't end by themselves |
| Spiral delay (`spi`) | `pre` | preset: `Spi` spiral, `Cho` chorus, `Pha` phaser, `Res` resonator, `Wob` wobble. Sets the four knobs of the next screen, then turn them as you like |
| | `frq` | frequency: every echo is this much higher or lower than the one before. 0 = off, 1-28 slow, 0.05-30 Hz, 29-99 exact semitones, C1 to A#6 |
| | dot, e.g. `.53` | this `frq` is the root (`roo`) or the fifth of the kit's scale |
| | `tim` | time: 1 ms-0.74 s, no sync. Turning it bends the pitch like a tape |
| | `sid` | sideband: left down, middle both, right up |
| | `fbk` | feedback, 0-110 %: above 115 the echoes don't end by themselves |
| Reverb | `fx` | how much of the effect goes on into the reverb, 0 = none |
| | `usb` | how much of [USB channels 3+4](#usb-audio) goes into the reverb, 0 = none |
| | `dec` | decay time, up to about 15 s |
| | `dmp` | damping: darker tail |
| Compressor | `thr` | threshold for the level of voice 1: the lower, the longer it ducks |
| | `atk` `rel` | attack and release time |
| | `duc` | ducking level: how far voice 1 pushes everything else down, 0 = off |
| EQ | `low` `mid` `hi` | below 200 Hz, around `frq`, above 4 kHz: 0 = unchanged, -26 to +6 dB |
| | `frq` | center frequency of the mids, 160 Hz to 6.3 kHz (between `mid` and `hi`) |

Voice 1 is always the trigger and is never ducked. Saved with the **kit**.

## Performance effects (PERF, hold step 8-16)

| Step | Name | While held |
|---|---|---|
| 8 | `Swap` | track 1 (the kick) pauses, tracks 2-7 play each other's rhythms. A new mix with each press |
| 9 | `Loop 4` | repeats a 1/4 |
| 10 | `Loop 8` | repeats a 1/8 |
| 11 | `Loop 16` | repeats a step |
| 12 | `Fill` | steps with `cnd` = `FIL` play, those with `XFI` don't, see [Conditions](#conditions-step-menu-first-screen) |
| 13 | `Low-pass` | closes over two bars |
| 14 | `High-pass` | opens over two bars |
| 15 | `Dub` | all voices into the delay and the reverb, the echoes grow into noise within about two bars, and the voices fade out meanwhile, so that only the echoes are left; high-pass in both rising from 200 to 800 Hz over one bar |
| 16 | `Short` | all sounds cut to about 60 ms, MIDI notes too |

Let go and everything is as before; the pattern goes on underneath a loop. Effects can be combined; of the loops and of the two
filters one plays at a time, the last one pressed. Nothing is saved.

`Swap` starts and ends with a 1/16. Velocity, probability, condition, flam, length and speed move with the rhythm; every sound keeps its own notes
and plays the one of its last own step. Empty and muted tracks stay out, with fewer than two others only the kick pauses. Without the kick there is no
ducking. Rolls still play their own track, also the kick.

## Selected breaks (SHIFT + PERF, hold steps)

Open SHIFT + PERF (any of its screens), let go of SHIFT and hold step buttons while the sequencer runs:

| Held | What plays, on all tracks |
|---|---|
| one step | this step on every 1/16 |
| several steps | one after the other on every 1/16, **in the order in which you pressed them**, then from the first again: 5, 1, 7 = 5-1-7-5-1-7 |
| another one added | joins at the end of the order |
| one let go | drops out, the others go on |
| all let go | the pattern is where it would have been |

- It starts and ends with a 1/16. A short press between two of them still plays its step once. The held buttons blink.
- The buttons are the 16 places of the bar you see when you press. Change the bar and add steps from another one.
- All tracks play what they have at this place, counted from the start of the pattern: a track of 12 steps plays its step 1 on button 13. At half speed a new
  step begins only on every second button, at double speed both steps of a button play.
- Velocity, notes, flam, probability, conditions (of the current pass) and mutes count as always. Steps shifted early play on the beat.
- Nothing is saved or changed. Hold the steps and open another page to turn knobs meanwhile.

## Temporary changes (hold PERF)

| While PERF is held | |
|---|---|
| OSC, FILTER ... | opens the page of the voice; from then on the voice buttons select voices instead of muting them |
| knobs, encoder | change settings of as many voices as you like, also those of the PERF page |
| SHIFT | switches on [control all](#control-all-hold-perf-press-shift) |
| step buttons | rolls and performance effects, as always |
| REC | keeps all changes made so far (`Changes kept`). What you change after that is temporary again |
| let go | every changed setting gets its old value back, the PERF page opens |

Not temporary: engine, effect type, delay type, loaded kits and voices, mutes, settings of steps and tracks, and knob movements recorded with REC on.
With nothing changed, REC switches recording on and off as always. LOAD and SAVE bring the old values back first: to save the changes, press REC,
let go, then save the kit. On the PERF page a short press of PERF goes to the next screen, holding it stays on this one.

## Control all (hold PERF, press SHIFT)

Temporary changes on all voices at once. PERF first, then SHIFT: the display shows `Control all` and the light of SHIFT stays on until you let go of PERF. SHIFT
itself you can let go of.

| While PERF is held | |
|---|---|
| OSC, FILTER ... | opens the page, as many as you like |
| knobs, encoder | each voice moves up or down from its own value. At the end of the range it waits until the others come back. Lists and switches: all get the same |
| SHIFT again + knob | bigger steps |
| voice buttons | select the voice on a voice page, mute on the PERF page |
| step buttons | rolls and performance effects |
| REC | keeps all changes made so far (`Changes kept`) |
| let go | every changed setting of every voice gets its old value back |

- Filter, envelope, volume, LFO, sends and all other settings that every voice has: all voices, also the kick. Settings of an engine: the voices with the same engine.
- Left alone: voices with the engine `midi`, `out`, MIDI channel and note, track length, targets of LFO and velocity.
- While it is on, SHIFT doesn't mute and opens no menus.

## Conditions (step menu, first screen)

| `cnd` | The step plays |
|---|---|
| `off` | always |
| `1:2` `2:2` | in the 1st / 2nd of every 2 passes |
| `1:3` `2:3` `3:3` | in the 1st / 2nd / 3rd of every 3 passes |
| `1:4` `2:4` `3:4` `4:4` | in the 1st / 2nd / 3rd / 4th of every 4 passes |
| `FIL` | only while the performance effect [Fill](#performance-effects-perf-hold-step-8-16) is held (PERF, step 12) |
| `XFI` | not while it is held |

A pass is one run through the track, each track counts its own. Start and pattern change begin with 1. Saved with the **pattern**.

## 32 patterns

A project has 32 patterns (up to 1.15b: 64), 64 kits and 64 songs. An older one opens with its first 32 patterns, its songs leave out the others.
**Saving to the same place removes patterns 33-64 from the card**; save to another place if you still need them.

## Rotate a track (SHIFT + PERF, first screen)

| Setting | What it does |
|---|---|
| `mov` | moves all steps of the selected track by up to 16 steps, later (`1` to `16`) or earlier (`-1` to `-16`). `0` = where they were, the knob catches there |

- Select the track with its voice button. Each track has its own `mov`, the others stay where they are.
- The steps really move, and the step LEDs with them. Each takes everything along: note, velocity, probability, condition, flam, shift and automation.
- It goes round within the length of the track, over all its bars. What goes out at the end comes in at the start, so 16 on a track with 16 steps is the same as 0.
- It is a change of the pattern like any other: save the pattern to keep it. SHIFT + RELOAD or a pattern change brings back the saved one.
- `mov` counts from the last load, save or pattern change: after that it shows 0 again. Also after changing the length of the track, clearing it or a new Euclid rhythm.
- Together with the Euclid generator: set `stp` first, then `mov`. `rot` turns only the generated rhythm, `mov` the whole steps with their notes.

`mrp` (morph), which was here up to 1.06b, is on the PERF page.

## Track settings (SHIFT + PERF, second screen)

The knobs go in steps of 5 %, a quarter turn from 0 to 100.

| Setting | What it does |
|---|---|
| `prb` | probability of the whole track, multiplied with that of each step |
| `vel` | random velocity: each hit is up to this much softer than its step (`rnd` up to 0.12) |
| `hum` | humanizer: hits drift slightly early or late, at 100 % mostly within 7 ms, at most 20 ms; the first step of a pattern is never early; in the same step track 6 moves with track 7 (hi-hats) |
| `not` | Game of Life (`Life 5 - 100%`): steps switch on and off and change their notes, by a generation whenever the track starts over; the first pass is the pattern, the value sets how many steps follow. Uses the kit's `roo` and `scl`, also with `qnt` off. The random notes of older versions are gone, patterns with them play their own notes |

100 % and 0 % = as programmed; the steps keep their own values. Saved with the **pattern**.

`clear [steps]?` sets all steps of the track to C4, velocity 127, probability 100 %, no condition, no shift, no automation, and `prb` back
to 100 and `vel`, `hum`, `not` to 0. The rhythm, flam, track length and speed stay.

## Mikado (SHIFT + PERF, third screen)

Random patterns for the selected track. Turn a knob: a new throw plays at once and stays until you turn again.

| Setting | What it does |
|---|---|
| `den` | rhythm: how many steps play, 5 to 100 % in steps of 5. The beats are more likely. `off` = the rhythm from before |
| `rng` | notes: up to this many semitones above and below the root, +-1 to +-24. `off` = the notes from before |

- While you keep turning, the same throw gets denser or wider. After a pause of a second the next turn is a new throw, also at the end of the range.
- The two are independent: keep a rhythm and throw only notes, also on a rhythm of your own or from the Euclid generator.
- Notes come from the kit's `roo` and `scl`, also with `qnt` off. The root is the most likely, then the fifth; notes far away are rarer. After changing
  `roo` or `scl`, throw again.
- The throw is written into the pattern as normal steps, within the length of the track. Velocity, probability and conditions stay.
- `off` works until you leave the screen or change the track or the pattern. After that: SHIFT + RELOAD brings back the saved pattern and kit.

## Length and speed of a track (SHIFT + LAST STEP)

The screen `Length Scale` shows the track (`Tr1` - `Tr7`); press LAST STEP again for `All`: then every change is for all tracks.

| Setting | How to change it | What it does |
|---|---|---|
| `len` | step button, knob 1 or encoder | last step of the track, 1 to 64 |
| `spd` | knob 2, or click the encoder and turn it | speed of the track |

`>` shows which of the two the encoder changes; a click switches.

| `spd` | A step is a | 16 steps last | One bar is |
|---|---|---|---|
| `/4` | 1/4 | 4 bars | 4 steps |
| `/2` | 1/8 | 2 bars | 8 steps |
| `3/4` | 1/8 triplet | 1 1/3 bars | 12 steps |
| `x1` | 1/16 | 1 bar | 16 steps |
| `3/2` | 1/16 triplet | 2/3 bar | 24 steps |
| `x2` | 1/32 | 1/2 bar | 32 steps |
| `x4` | 1/64 | 1/4 bar | 64 steps |

The pattern changes when the track that takes the longest is through, at the next 1/16. A change while playing puts the track where it
would be if it had always run at that speed: it stays in time. Flam, `shf` and the gate time `gat` get longer or shorter with the step. Rolls
and performance loops keep their tempo. Saved with the **pattern**.

## Scales

| Setting | Where | What it does |
|---|---|---|
| `roo` | PERF, 3rd screen | root note of the kit |
| `scl` | PERF, 3rd screen | `Maj` major, `Min` minor, `mPt` minor pentatonic, `MPt` major pentatonic, `Blu` blues, `Dor` dorian, `Phr` phrygian, `HMi` harmonic minor, `1+5` root + fifth |
| `qnt` | OSC page of each voice | voice plays in the scale; `coa` then shows the note |

Saved with the **kit**.

## Voice engines (SHIFT + KIT)

Order in the menu: drum, snare, cymbal, hi-hat, stream, VA, sine, fm, modal, string, particle, wavetable, midi.

Drum, snare, cymbal, hi-hat and modal come from OpenElixir-02. Overlapping notes of the drum engine don't click any more, so it
also works as a bass with a long decay. New are:

| Engine | Sound | Settings |
|---|---|---|
| String | plucked string | `dmp` ring time, `str` sitar - string - stiff, `brt` brightness, `exc` pluck noise |
| Particle | random grains | `res` diffuse room - resonance, `spr` pitch spread, `den` density |
| Sine | bass, tom, kick | `swp` `swd` pitch sweep and its time, `clk` click, `fld` wavefolder, `sub` octave down, `hrm` 2nd harmonic, `noi` noise |
| FM | bells, metal, hard bass | `ra1` `ra2` ratios, `de1` `de2` depths (`de1` above 64: decays after the hit), `fi1` detune (64 = in tune), `fb1` feedback, `ton` softer |
| Modal (in OpenElixir-02 too) | strings, wood, skins, bells | new: `rgo` ring on, `exc` = `rai` rain with `den`, see [Modal](#modal-ring-on-and-rain) |
| Midi | none: plays a VST or synth by MIDI | see [MIDI track](#midi-track-engine-midi) |
| Stream | WAV and AIFF files from the SD card, one voice per kit | `smp` `trg` `lop` `sta` `len`, see [samples](#samples-from-the-sd-card-engine-stream) |
| Wavetable | your own wavetables or any WAV or AIFF file as one, on any voice | `pos` `sub` `swv` `wav` `len`, see [wavetables](#wavetables-engine-wavetable) |
| VA | analog bass, acid, reese | `shp` triangle - saw - pulse, `pw` pulse width, `det` second oscillator, `sub` octave down, `fam` `fdc` filter envelope: amount and decay, `gld` glide |

Changing the engine loads its [standard settings](docs/ENGINE_DEFAULTS.md). These stay:

- envelope (AEG page), filter and main settings (`vol` `pan` `srt` `drv`) that you have changed; if they are still the standard of the old engine, the new one brings its own
- always `out`, `fx`, `rev`, `len`, `ch` and `nte`

Particle, VA, stream and wavetable have no click (CLICK page is empty).

### Modal: ring on and rain

| Setting | Where | What it does |
|---|---|---|
| `rgo` | MOD page | how much of the ringing a new hit leaves: 0 = none, every hit starts anew, 127 = all, the hits add up. For long `dmp` (from about 100) and a long `dec` |
| `exc` = `rai` | FM page | rain: random hits of random strength while the envelope is open; with `dec` 127 it doesn't stop. `hrd` makes the drops softer or sharper |
| `den` | OSC page | density of the rain, 2 to 600 hits per second; only for `rai` |

All notes share one resonator: with `rgo`, the old ringing moves to the new note. Rain always rings on. `rgo` and `den` can be modulated and automated.

## Samples from the SD card (engine `stream`)

Files: folder `streams` on the card, WAV or AIFF (PCM, not compressed), 16 or 24 bit, mono or stereo, best 44.1 kHz with 16 bit. Any length, up to 128 files per folder and 32 folders. One voice per kit: for the other voices the engine menu shows which one has it, e.g. `[stream] on v2`, and a click does nothing.

| Setting (OSC page) | What it does |
|---|---|
| `smp` | number of the file in its folder; click for the list. `007_VOX.WAV` is always 7, names without three digits fill the free numbers alphabetically |
| `trg` | `new`: every step starts the sample. `run`: steps are ignored while it plays, for samples longer than the pattern |
| `lop` | `on`: repeats what it plays. `8`, `16`, `32`: cuts the file into that many equal slices, a hit plays one of them once. `t8`, `t16`, `t32`: the same, cut at the strongest attacks |
| `sta` | where in the file a hit starts; click for the time. With `lop` = `on` also where each repeat starts, so an LFO moves through the file. With slices it is the number of the slice |
| `len` | how much of it is played: `all` = to the end, or `1` `2` `4` ... `64` steps at the current tempo. Near the end of the file the start moves back so that the length fits |
| `coa` `fin` | speed and pitch together: 0 = original, up to two octaves up |
| `qnt` | in the kit's scale |

- **List:** a click on `smp` opens it. `back...` leads out of a folder, `>NAME` is a folder, a click on a file loads it. Until then the old one goes on.
- **Folders:** turning the knob and steps on `smp` stay in the folder of the loaded file. The kit remembers both. Renaming or moving a folder makes kits lose it, adding others doesn't.
- **Slices:** hold a step and turn `sta` for the slice of that step, or let an LFO or velocity choose it. `len` can make a slice shorter, not longer. Equal slices are best with a loop that is cut to whole bars. The attacks are searched once after loading, about a second for a short loop. Until then, and in files over 30 s, the slices are equal. Another slice than before begins some milliseconds late (the card).
- **Stop:** velocity 0 step, mute, or stop the sequencer. After unmuting, the next step starts it from the beginning.
- **To its end:** `dec` (AEG page) at the top, the standard. Lower values fade it out.
- **As recorded:** the standard is the filter `off` and `drv` 0. Choose a filter type first, then `frq` works. `off` also saves CPU.
- `pan` is the balance of a stereo file. On `L1`, `R1`, `L2`, `R2` and the `6ch` USB channel it is mixed to mono.
- Instead of the name: `---` no file with this number, `16/24 bit?` another format, `fragments` copy the file onto the card again.
- After `sta` has moved, the next hit is some milliseconds late (the card). A running loop follows it with up to 0.1 s of delay.
- While a sample plays, the autosave waits until it is over. Saving by hand works.

## Wavetables (engine `wavetable`)

**Loading:** put WAV or AIFF files (16, 24 or 32 bit, also float, up to 192 kHz, stereo is mixed to mono) into the folder `wavetable` on the card. The first five are loaded, in the order of their numbers or names, when the LXR is switched on: only if the files on the card are
new or changed, that takes some seconds. By hand, for example after changing the card: SHIFT + CONFIG, press again until `Load waves?` appears, click the
encoder. This stops the sequencer, mutes the sound for some seconds and replaces the files loaded before. They stay in the LXR without the card.
Space: one ready-made wavetable with 256 cycles takes half of it, other files 5.9 s in total at 44.1 kHz.

| Setting (OSC page) | What it does |
|---|---|
| `pos` | position in the file: by knob, step automation, velocity or LFO; neighbouring cycles melt into each other |
| `sub` | level of a sub octave, exactly one octave below the note. 0 = off; at 127 it is as loud as the wavetable, which gets quieter to make room |
| `swv` | wave of the sub octave: `tri` dirty triangle, `sqr` soft square, `wav` the wavetable itself (follows `pos`) |
| `wav` | the file, 1 to 5 or as many as are loaded, click for its name. Can be automated per step |
| `len` | length of the window that becomes one cycle: `256` `512` `1k` `2k` samples. Not used by ready-made wavetables |
| `coa` `fin` | pitch |
| `qnt` | in the kit's scale |

- **Ready-made wavetables** have 2048 samples per cycle (Serum and others): recognized by a length that is a multiple of 2048.
- **Any other file** works too: a small window of it is one cycle of the played note. A file shorter than `len` is a single cycle.
- **Any number of voices**, all with the same files.
- **It sounds** until the envelope has closed (`dec` below the top), a step with velocity 0, mute or sequencer stop.
- **Standard:** `pos` 62, filter `LP2` fully open, `dec` 41, LFO target `pos` (with `mod` 0).
- Files that weren't loaded are shown after loading with the reason, later instead of the name: `no space` the memory was full, `bad format` compressed, 8 bit or more than two channels, `read error` card problem.

## MIDI track (engine `midi`)

The track makes no sound itself. It sends its notes and knobs as MIDI by USB and the MIDI jack, on the voice's own channel.

| Setting | Where | What it does |
|---|---|---|
| `ch` | MIX, 2nd screen | MIDI channel. All voices start on the same one: give this track its own |
| `coa` | OSC | transposes the notes |
| `gat` | OSC | note length in steps of the track: 1/8 to 64, at the top `hold` until the next note |
| `qnt` | OSC | notes in the kit's scale |
| `inp` | OSC | audio that comes back by USB: `off`, `usb` = channels 1+2, stereo. Needs `usb` `2ch` or `6ch` (CONFIG) |
| `vol` `pan` `srt` `drv` `out` `fx` `rev` | MIX | for that audio, like for any voice |

| Page | Knob 1 | 2 | 3 | 4 |
|---|---|---|---|---|
| AEG | `atk` CC 73 | `dec` CC 75 | `sus` CC 79 | `rel` CC 72 |
| MOD | `c16` CC 16 | `c17` CC 17 | `c18` CC 18 | `c19` CC 19 |
| FM | `c20` CC 20 | `c21` CC 21 | `c22` CC 22 | `c23` CC 23 |
| CLICK | `c24` CC 24 | `c25` CC 25 | | |
| FILTER | `cut` CC 74 | `res` CC 71 | `mod` CC 1 | |

A CC is sent when its value changes: by knob, step automation, LFO, velocity or loading a kit. Choosing the engine sends nothing.
Defaults: 64, except `atk` 0, `cut` 127, `res` 0, `mod` 0.
Muting stops the notes, not the audio from USB.

## Outputs (`out` on the MIX page)

`St1` · `St2` · `L1` · `R1` · `L2` · `R2` · `off`

`St` = stereo output 1 or 2, `L`/`R` = one side of it, `off` = no output, only the sends and the USB channel of the voice (`6ch`) are heard. Older kits with a voice or the
effect on `U1`, `U2` or `U12` play on output 1.

## USB audio

SHIFT + CONFIG, press again until `usb` appears. 44.1 kHz, 16 bit.

| `usb` | LXR to computer | Computer to LXR |
|---|---|---|
| `off` MIDI only | only MIDI | only MIDI |
| `2ch` Main Out | 1+2: stereo output 1, for recording | 1+2 and 3+4 |
| `6ch` 6 Voices | 1 to 5: voices 1 to 5, 6: voice 6/7 | 1+2 and 3+4 |

| Computer to LXR | Where it goes |
|---|---|
| 1+2 | synth: into a [MIDI track](#midi-track-engine-midi) with `inp` on, otherwise straight to an output (`u12`) |
| 3+4 | return of your effects: to an output (`u34`) and into the reverb |

| Setting | What it does |
|---|---|
| `u12` | output of channels 1+2 when no track takes them in: `St1` `St2` `off`. Shows the track if one does, e.g. `Tr3`; click to see and change the setting |
| `u34` | output of channels 3+4: `St1` `St2` `off`. With `off` they are heard only through the reverb (`usb` on the reverb screen) |

Changing `usb` disconnects the LXR for a moment. `2ch` and `6ch` are two devices for the computer: choose the new one in your DAW.

**`2ch`:** all that plays on stereo output 1, with effect, reverb, compressor, EQ, DJ filter and limiter. Not in it: stereo output 2, and
1+2 from the computer straight to an output. In it: 3+4 on output 1 or in the reverb, and 1+2 through a MIDI track. Switch off the
monitoring of the recorded track in the DAW, otherwise it can feed back there.

**`6ch`:** the voices are always sent, mono, whatever their `out` is: after volume, drive and sample rate, before pan, ducking and effects.
The channel of a MIDI track is silent, so the computer's audio never goes back to it.

Voice 1 ducks 1+2 and 3+4 from the computer.

## SD card on the computer

Connect the LXR by USB, press SHIFT + CONFIG until `SD card to USB?` appears and click the encoder. The sequencer and all sound stop, and the card appears as a drive.

| Display | What it means |
|---|---|
| `Connect USB...` | no computer yet. A click goes back |
| `Card on computer` `eject it to end` | ready: copy, rename or delete files |
| `Card on computer` `busy...` | the computer is reading or writing |
| `Not ejected yet!` `push: end anyway` | after a click. Another click ends it, but files that the computer hasn't finished writing are damaged |

- **Back:** eject the drive on the computer. The LXR then reads the card, loads new wavetables and plays on. USB audio and MIDI come back by themselves, a DAW may have to choose the LXR again.
- **Firmware update:** copy the `.img` onto the card, delete other `LXR*.img` files, eject, switch off, then switch on with the encoder held.
- **Backup:** copy the whole card to the computer.
- The kit and pattern you were working on stay as they were. Changed projects have to be loaded again.
- Leave the folder `tmp` alone: the autosave is in there.

## MIDI

| Function | Message |
|---|---|
| DJ filter | CC 1: 0 low-pass closed, 63 off, 127 high-pass closed (or NRPN 138: CC 99 = 1, CC 98 = 10, CC 6 = value) |
| DJ filter resonance | NRPN 139: CC 99 = 1, CC 98 = 11, CC 6 = value |
| Send to the effect, voice 1-6 | NRPN 163-168: CC 99 = 1, CC 98 = 35-40, CC 6 = value |
| Send to the reverb, voice 1-6 | NRPN 169-174: CC 99 = 1, CC 98 = 41-46, CC 6 = value |
| Change the engine | NRPN 98: CC 99 = 0, CC 98 = 98, CC 6 = value from the next table |

| Engine | Voice 1 | 2 | 3 | 4 | 5 | 6+7 |
|---|---|---|---|---|---|---|
| Drum | 0 | 4 | 8 | 12 | 16 | 20 |
| Snare | 1 | 5 | 9 | 13 | 17 | 21 |
| Cymbal | 2 | 6 | 10 | 14 | 18 | 22 |
| Hi-hat | 3 | 7 | 11 | 15 | 19 | 23 |
| Modal | 24 | 25 | 26 | 27 | 28 | 29 |
| String | 30 | 31 | 32 | 33 | 34 | 35 |
| Particle | 36 | 37 | 38 | 39 | 40 | 41 |
| Sine | 48 | 49 | 50 | 51 | 52 | 53 |
| FM | 54 | 55 | 56 | 57 | 58 | 59 |
| VA | 60 | 61 | 62 | 63 | 64 | 65 |
| Midi | 72 | 73 | 74 | 75 | 76 | 77 |
| Stream | 78 | 79 | 80 | 81 | 82 | 83 |

With `bpm` on MIDI clock: Start begins at step 1, Stop then Continue goes on where it stopped, or at the song position sent by the DAW.
If an output gets more than it can send, CCs are left out first, never clock.

## All button combinations

Including those of OpenElixir-02 and the original firmware.

| Buttons | Function |
|---|---|
| **Menus** | |
| SHIFT + VOICE | step menu, again for the next screen: `vel nte prb cnd`, `flm shf`, automation |
| SHIFT + KIT | engine menu of the voice |
| SHIFT + FX | effect, reverb, compressor, EQ |
| SHIFT + CONFIG | global settings, again for the next screen: `usb`, `wrp` (menus go round `on` `off`), `lvl` (level of the outputs), `Load waves?`, `SD card to USB?` |
| SHIFT + PATTERN / SONG | pattern page / song page |
| SHIFT + PERF | Euclid generator and [`mov`](#rotate-a-track-shift--perf-first-screen), again for the next screen: `prb vel hum not`, [Mikado](#mikado-shift--perf-third-screen) |
| SHIFT + REC | choose the automation track for recording |
| **Loading and saving** | |
| LOAD + step 1-7 | load a single voice from any kit |
| LOAD or SAVE + KIT, MORPH, PATTERN, SONG, PROJECT | load or save it; "Change Project" shows other projects |
| SHIFT + RELOAD | back to the saved pattern and kit, DJ filter off |
| **Steps and tracks** | |
| voice page: hold a step, turn a knob | value for this step only, up to two settings per step. An LFO or the velocity on the same setting moves it around this value |
| step menu: hold several steps, turn a knob | `vel nte prb flm shf` and automation values go up or down from each step's own value; `cnd` and automation targets become the same |
| voice page: hold a step until it blinks, add more, turn a knob | sound setting for all held steps, up or down from each one's own value; lists become the same |
| hold COPY, press the source voice, then the target voice | copy a track |
| SHIFT + COPY | clear menu: kit, track, steps, pattern, automation 1 or 2. Keep SHIFT held |
| SHIFT + COPY while recording and playing | erase the steps of the voice while held |
| COPY + page up | copy this bar into the next one and make the track longer |
| SHIFT + page up / down | next / previous bar, the track ends there |
| SHIFT + LAST STEP, then a step | length of the track; press LAST STEP twice for all tracks. Knob 2: [speed](#length-and-speed-of-a-track-shift--last-step) |
| **Playing** | |
| SHIFT + PLAY | play the song from its start |
| SHIFT + voice | mute, unmute |
| PERF, then voice | mute, unmute |
| PERF, then hold step 1-7 | roll |
| PERF, then hold step 8-16 | [performance effect](#performance-effects-perf-hold-step-8-16) |
| SHIFT + PERF, then hold steps | [selected breaks](#selected-breaks-shift--perf-hold-steps): only these play |
| hold PERF, page button, turn knobs | [temporary changes](#temporary-changes-hold-perf), back when you let go |
| hold PERF, press SHIFT, page button, turn knobs | [control all](#control-all-hold-perf-press-shift): changes on all voices, back when you let go of PERF |
| hold PERF, turn knobs, REC | keep the changes |
| SHIFT + knob | bigger steps |

## What is saved where?

| Kit | Pattern | Global |
|---|---|---|
| engines, outputs, sends, effect, reverb, compressor, EQ, scale | steps, flams, conditions, `prb`, `vel`, `hum`, `not`, track lengths and speeds, shuffle | `usb`, `u12`, `u34`, `wrp`, `lvl`, limiter, MIDI settings |

Changes to a pattern are lost when you switch to another pattern without saving.

## If something goes wrong

`Crash! Restart` with a code: the firmware has crashed and muted the outputs. Take a photo of the code, then switch off and on again.
