# Carlton

A synth for the original OP-1 running Hundekraft 3.4 beta 30. A single oscillator blends saw and pulse with a sub octave and noise, then feeds a resonant four-pole filter. The sound takes its cue from the SH-101. The screen borrows its silhouette from Ettore Sottsass’s Carlton.

<img src="images/carlton.gif" width="640" alt="Carlton screen simulation showing the noise panels sliding in and the blue rail turning into a wave">

**0.1.6 · experimental** · [Plugin ZIP](dist/Carlton-0.1.6-KNL.zip?raw=true) · [carlton.knl](dist/carlton.knl?raw=true) · [Ten presets](dist/Carlton-10-Presets.zip?raw=true) · [Source ZIP](dist/Carlton-0.1.6-source.zip?raw=true)

## Install

1. Unzip the plugin and add **carlton.knl** to [Qennel](https://github.com/nicolasfpauly/Qennel). Install on the original OP-1 and confirm on the instrument when prompted. Restart and choose Carlton in the synth browser.
2. For the full bank, install [Jackpot](https://github.com/nicolasfpauly/jackpot.knl) and the Hundekraft Reverb plugin. Delay is built in.
3. Unzip the preset bank. Enter disk mode with Shift + COM, then T3. Copy the ten .aif files into **synth/carlton/**. Keep any existing sounds you want to retain. Eject and let the OP-1 index the bank.

## Play

| Encoder | Turn | Shift + turn |
| --- | --- | --- |
| Blue | Cutoff · ripple | Saw to pulse · tilt |
| Green | Resonance · brace angle | Sub octave · rail width |
| White | Filter envelope depth · height | Noise · sliding panels |
| Orange | Filter decay · feet and ring | Glide · ring position |

Try mono in T2 for bass lines. Start with stock portamento at zero. Bring the cutoff up slowly, then add resonance. For the cleanest test of amplitude, turn filter envelope depth down and use the T2 ADSR.

## Bank 01

| Sound | Character | T3 | Jackpot |
| --- | --- | --- | --- |
| 01 Plinth | Sub bass | Dry | Key → cutoff |
| 02 Acid | Resonant bass | Delay | Beat → cutoff |
| 03 Rubber | Pulse bass | Reverb | Key → filter decay |
| 04 Chrome | Pluck | Delay | Bar → mix |
| 05 Neon | Sliding lead | Delay | Tilt X → cutoff |
| 06 Vellum | Soft pad | Reverb | Tilt Y → mix |
| 07 Static | Noise percussion | Reverb | Beat → resonance |
| 08 Dusk | Low pad | Reverb | Bar → cutoff |
| 09 Snap | Short envelope | Dry | Off |
| 10 Swell | Long envelope | Dry | Off |

**T2 test** · Snap and Swell use identical engine settings with zero filter envelope depth. Hold the same note for three seconds on each patch, then release. Compare attack, sustained level and tail with master effects off. The firmware applies amplitude after Carlton renders. This comparison still needs confirmation on hardware.

## Development

0.1.6 rounds the diagonal tips, triangle corners and ripple ends at the exact stroke width. Audio and presets are unchanged. The detail below shows the earlier horizontal rail correction.

![Green rail end detail](images/Carlton-0.1.6-rails.png)

- [Source, build and test notes](carlton/README.md) · [Checksums](SHA256SUMS) · [Individual sounds](synth/carlton)
- [Browser study](prototype/index.html) · Open index.html locally with the other prototype files alongside it. The Web Audio approximation has its own amplitude response.
- [Archive](archive) · Builds and sources from 0.1.0 to 0.1.5, motion studies and the original 09 prototype.

Host checks cover loader consistency, display geometry, dry audio and patch structure. Timing, processor load, T2 and the full effects chain still need testing on the instrument.

## Credits

Carlton by Nicolas Franck Pauly. Code under [GPL-3.0-or-later](LICENSE) with the OP-1 firmware permission in [NOTICE](NOTICE). The visual study uses fragments of [Ettore Sottsass’s laminate design](https://www.artsy.net/artwork/ettore-sottsass-laminate). The code licence does not grant rights to the original artwork.
