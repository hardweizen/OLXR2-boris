# Standard settings of the engines

What a voice gets when you choose an engine (SHIFT + KIT), as the LXR shows it. One column per engine, one row per setting; – means the engine doesn't have it.
What the settings do: [ENGINES.md](ENGINES.md).

**What stays when you change the engine:**

- Envelope (`atk` `dec` `slp`), filter (`frq` `res` `typ` `drv`) and main settings (`vol` `pan` `srt` `drv`) that you have changed stay. If you changed any setting of the
  envelope or of the filter, the whole envelope or the whole filter stays. Of the main settings each one counts by itself.
- If they are still at the standard of the old engine, the new engine brings its own.
- `out`, `len`, `ch`, `nte`, `fx` and `rev` always stay. The table shows them as in a new kit.
- Everything else (oscillator, modulation, FM, click, LFO) starts with the values below.
- To and from `midi`, envelope and filter don't stay: there they are MIDI CCs.

The values of drum, snare, cymbal and hi-hat are those of OpenElixir-02. In a new kit the drums on voices 2 and 3 have a tuning, envelope and pitch envelope of their own:
voice 2 `coa` -19, envelope `dec` 13 `slp` 11, modulation `dec` 93 `slp` 10 `mod` 14; voice 3 `coa` -2, envelope `dec` 3 `slp` 4, modulation `dec` 7 `slp` 14 `mod` 127.

With `qnt` on, `coa` shows the note, otherwise the distance to C4 in semitones.

## Oscillator

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `coa` | -29 | -15 | 67 | -10 | 0 | C2 | -27 | -12 | -29 | -12 | C5 | C4 | 0 |
| `fin` | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | – |
| `wav` | Sin | Tri | Noi | Sin | – | – | – | – | – | – | – | 1 | – |
| `pwm` | 0 | 0 | 0 | 0 | – | – | – | – | – | – | – | – | – |
| `qnt` | off | off | off | off | off | on | off | off | off | off | on | on | off |
| `noi` | – | 127 | – | – | – | – | – | – | – | – | – | – | – |
| `mix` | – | 61 | – | – | – | – | – | – | – | – | – | – | – |
| `gat` | – | – | – | – | – | – | – | – | – | – | – | – | 28 |
| `inp` | – | – | – | – | – | – | – | – | – | – | – | – | off |
| `smp` | – | – | – | – | 1 | – | – | – | – | – | – | – | – |
| `trg` | – | – | – | – | new | – | – | – | – | – | – | – | – |
| `lop` | – | – | – | – | off | – | – | – | – | – | – | – | – |
| `sta` | – | – | – | – | 0 | – | – | – | – | – | – | – | – |
| `len` | – | – | – | – | all | – | – | – | – | – | – | 2k | – |
| `pos` | – | – | – | – | – | – | – | – | – | – | – | 62 | – |
| `sub` | – | – | – | – | – | – | – | – | – | – | – | 0 | – |
| `swv` | – | – | – | – | – | – | – | – | – | – | – | tri | – |

## Envelope

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `atk` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `dec` | 21 | 10 | 107 | – | 127 | 41 | 14 | 25 | 21 | 127 | 41 | 41 | 64 |
| `slp` | 46 | 10 | 0 | 6 | 46 | 12 | 46 | 46 | 46 | 46 | 12 | 12 | – |
| `rpt` | – | 0 | 0 | – | – | – | – | – | – | – | – | – | – |
| `d1` (voice 6) | – | – | – | 5 | – | – | – | – | – | – | – | – | – |
| `d2` (voice 7) | – | – | – | 17 | – | – | – | – | – | – | – | – | – |
| `sus` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `rel` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |

## Modulation

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `dec` | 26 | 14 | – | – | – | – | – | – | – | – | – | – | – |
| `slp` | 22 | 15 | – | – | – | – | – | – | – | – | – | – | – |
| `mod` | 44 | 81 | – | – | – | – | – | – | – | – | – | – | – |
| `dst` | off | off | off | off | off | off | off | off | off | off | off | off | off |
| `amt` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `vol` | off | off | off | off | on | on | off | off | off | off | on | on | – |
| `dmp` | – | – | – | – | – | – | – | – | 64 | 70 | – | – | – |
| `brt` | – | – | – | – | – | – | – | – | 64 | 80 | – | – | – |
| `str` | – | – | – | – | – | – | – | – | 0 | 64 | – | – | – |
| `res` | – | – | – | – | – | – | – | – | – | – | 127 | – | – |
| `den` | – | – | – | – | – | – | – | – | – | – | 0 | – | – |
| `spr` | – | – | – | – | – | – | – | – | – | – | 127 | – | – |
| `swd` | – | – | – | – | – | – | 60 | – | – | – | – | – | – |
| `clk` | – | – | – | – | – | – | 30 | – | – | – | – | – | – |
| `swp` | – | – | – | – | – | – | 60 | – | – | – | – | – | – |
| `de1` | – | – | – | – | – | – | – | 88 | – | – | – | – | – |
| `fb1` | – | – | – | – | – | – | – | 0 | – | – | – | – | – |
| `ton` | – | – | – | – | – | – | – | 100 | – | – | – | – | – |
| `fdc` | – | – | – | – | – | 63 | – | – | – | – | – | – | – |
| `gld` | – | – | – | – | – | 0 | – | – | – | – | – | – | – |
| `fam` | – | – | – | – | – | 63 | – | – | – | – | – | – | – |
| `c16` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c17` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c18` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c19` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |

## FM

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `amt` | 0 | – | – | – | – | – | – | – | – | – | – | – | – |
| `frq` | -60 | – | – | – | – | – | – | – | – | – | – | – | – |
| `wav` | Sin | – | Sin | Sin | – | – | – | – | – | – | – | – | – |
| `mod` | FM | – | – | – | – | – | – | – | – | – | – | – | – |
| `f1` | – | – | -60 | -4 | – | – | – | – | – | – | – | – | – |
| `f2` | – | – | -60 | 67 | – | – | – | – | – | – | – | – | – |
| `g1` | – | – | 0 | 127 | – | – | – | – | – | – | – | – | – |
| `g2` | – | – | 0 | 127 | – | – | – | – | – | – | – | – | – |
| `wav` (2nd) | – | – | Sin | Sin | – | – | – | – | – | – | – | – | – |
| `pos` | – | – | – | – | – | – | – | – | 40 | – | – | – | – |
| `hrd` | – | – | – | – | – | – | – | – | 64 | – | – | – | – |
| `exc` | – | – | – | – | – | – | – | – | mlt | 0 | – | – | – |
| `prt` | – | – | – | – | – | – | – | – | 16 | – | – | – | – |
| `fld` | – | – | – | – | – | – | 0 | – | – | – | – | – | – |
| `sub` | – | – | – | – | – | 50 | 0 | – | – | – | – | – | – |
| `hrm` | – | – | – | – | – | – | 0 | – | – | – | – | – | – |
| `noi` | – | – | – | – | – | – | 0 | – | – | – | – | – | – |
| `ra1` | – | – | – | – | – | – | – | 80 | – | – | – | – | – |
| `fi1` | – | – | – | – | – | – | – | 64 | – | – | – | – | – |
| `ra2` | – | – | – | – | – | – | – | 101 | – | – | – | – | – |
| `de2` | – | – | – | – | – | – | – | 30 | – | – | – | – | – |
| `shp` | – | – | – | – | – | 64 | – | – | – | – | – | – | – |
| `pw` | – | – | – | – | – | 0 | – | – | – | – | – | – | – |
| `det` | – | – | – | – | – | 0 | – | – | – | – | – | – | – |
| `c20` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c21` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c22` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c23` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `siz` | – | – | – | – | 76 | – | – | – | – | – | – | – | – |
| `den` | – | – | – | – | 76 | – | – | – | – | – | – | – | – |
| `spr` | – | – | – | – | 38 | – | – | – | – | – | – | – | – |
| `spd` | – | – | – | – | 0 | – | – | – | – | – | – | – | – |
| `pit` | – | – | – | – | 0 | – | – | – | – | – | – | – | – |
| `wid` | – | – | – | – | 100 | – | – | – | – | – | – | – | – |
| `tai` | – | – | – | – | 0 | – | – | – | – | – | – | – | – |

The settings of `stream` are those of its grains, on the page only with `lop` = `grn`.

## Click

Particle, VA, wavetable and stream have no click.

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `wav` | Snp | Snp | Snp | Snp | – | – | Snp | Snp | Snp | Snp | – | – | – |
| `vol` | 0 | 0 | 0 | 0 | – | – | 0 | 0 | 0 | 0 | – | – | – |
| `frq` | 0 | 0 | 0 | 0 | – | – | 0 | 0 | 0 | 0 | – | – | – |
| `c24` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |
| `c25` | – | – | – | – | – | – | – | – | – | – | – | – | 64 |

## Filter

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `frq` | 127 | 127 | 68 | 104 | 127 | 75 | 127 | 127 | 127 | 127 | 127 | 127 | – |
| `res` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `typ` | LP | LP | HP | HP | off | LP2 | LP | LP | LP | LP | LP2 | LP2 | – |
| `drv` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | – |
| `cut` | – | – | – | – | – | – | – | – | – | – | – | – | 127 |
| `mod` | – | – | – | – | – | – | – | – | – | – | – | – | 0 |

## LFO

`self` is the voice's own number.

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `frq` | 0 | 0 | 0 | 0 | 0 | 20 | 0 | 0 | 0 | 0 | 20 | 20 | 0 |
| `snc` | off | off | off | off | 16 | off | off | off | off | off | off | off | off |
| `mod` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `wav` | sin | sin | sin | sin | rnd | tri | sin | sin | sin | sin | tri | tri | sin |
| `rtg` | off | off | off | off | off | off | off | off | off | off | off | off | off |
| `ofs` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `voi` | self | self | self | self | self | self | self | self | self | self | self | self | self |
| `dst` | off | off | off | off | `sta` | filter `frq` | off | off | off | off | filter `frq` | `pos` | off |

## Main

On the MIX pages.

| Setting | drum | snare | cymbal | hi-hat | stream | VA | sine | fm | modal | string | particle | wavetable | midi |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `vol` | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 |
| `pan` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `srt` | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 | 127 |
| `drv` | 63 | 63 | 63 | 63 | 0 | 63 | 63 | 63 | 63 | 63 | 63 | 63 | 0 |
| `out` | St1 | St1 | St1 | St1 | St1 | St1 | St1 | St1 | St1 | St1 | St1 | St1 | St1 |
| `nte` | any | any | any | any | any | any | any | any | any | any | any | any | – |
| `fx` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `rev` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
