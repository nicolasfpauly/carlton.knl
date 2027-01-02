# Carlton

## Beta 35 review

Original OP-1 · HK 3.4 beta 35 · Blackfin GCC 7.3.0. Local SDK checks only. Hardware testing pending.

- [carlton.knl](dist/carlton.knl?raw=true) · 9,810 bytes of RAM


A synth for the original OP-1 running Hundekraft 3.4 beta 35. A single oscillator blends saw and pulse with a sub octave and noise, then feeds a resonant four-pole filter. The sound takes its cue from the SH-101. The screen borrows its silhouette from Ettore Sottsass’s Carlton.

<img src="images/carlton.gif" width="640" alt="Carlton screen simulation showing the noise panels sliding in and the blue rail turning into a wave">

**0.1.7 · experimental** · [Plugin ZIP](dist/Carlton-0.1.7-KNL.zip?raw=true) · [carlton.knl](dist/carlton.knl?raw=true) · [Ten presets](dist/Carlton-10-Presets.zip?raw=true) · [Source ZIP](dist/Carlton-0.1.7-source.zip?raw=true)

## Install

1. Unzip the plugin and add **carlton.knl** to [Qennel](https://github.com/nicolasfpauly/Qennel). Install on the original OP-1 and confirm on the instrument when prompted. Restart and choose Carlton in the synth browser.
2. For the full bank, install [Jackpot](https://github.com/nicolasfpauly/jackpot.knl) and the Hundekraft Reverb plugin. Delay is built in.
3. Unzip the preset bank. Enter disk mode with Shift + COM, then T3. Copy the ten .aif files into **synth/carlton/**. Keep any existing sounds you want to retain. Eject and let the OP-1 index the bank.

## Play

| Encoder | Turn | Shift + turn |
| --- | --- | --- |
| Blue | Filter cutoff | Sawtooth / pulse blend |
| Green | Resonance | Sub oscillator level |
| White | Filter envelope depth | White noise level |
| Orange | Filter decay | Glide time |

Try mono in T2 for bass lines. Start with stock portamento at zero. Bring the cutoff up slowly, then add resonance. For the cleanest test of amplitude, turn filter envelope depth down and use the T2 ADSR.

## Credits

Carlton by Nicolas Franck Pauly. Code under [GPL-3.0-or-later](LICENSE) with the OP-1 firmware permission in [NOTICE](NOTICE). The screen takes inspiration from Ettore Sottsass’s Carlton bookcase. [panels.js](carlton/panels.js) generates the noise patterns without external image files.
