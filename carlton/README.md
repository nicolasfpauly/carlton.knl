# Carlton 0.1.6 · OP-1 original
Graphics revision only. Same audio code and preset format as 0.1.1. Figma 733:11902 supplies the shelf proportions and three cropped panels. The panels translate in and out with the noise parameter, without scaling or rotation. Two damped stages follow each control with a longer glide for noise. Only the high white rail and its supporting stem respond to notes. The pattern regions cover 8872 design pixels instead of 14168. The stock screen crops the lowest four rows on the 320 × 156 panel.
Prototype T1 synth for Hundekraft 3.4 beta 30 (R246). Built for Blackfin BF524. No firmware image or patch required. Private study. No hardware or emulator validation yet.

## First play
Keep a backup of your work. Load carlton.knl using the usual KNL installer. Select carlton in the synth list. Start at low volume with T2 mono, native portamento at zero, fast attack, full sustain, short release, T3 and T4 off. Start with a repeated low note. Raise blue slowly. Check monitor load before adding FX or more voices. Avoid doubling the two portamento sources. Mono is selected on T2. The plugin respects host voice allocation.

| Control | Turn | Shift + turn |
| --- | --- | --- |
| Blue | Filter cutoff / ripple height | Saw to square blend / shelf tilt |
| Green | Resonance / brace angle | Square sub one octave down / shelf width |
| White | Filter envelope depth / spine height | White noise / sliding Bacterio panels |
| Orange | Filter decay / feet spread and sun height | Portamento / single sun moves right |

The four secondaries use 33 positions including both endpoints. They occupy words 5, 6 and two 7-bit fields in word 7. The UI registers op1_engine_shift and uses op1_screen_hash. Page 1 stays available for modulation. Test saving and reloading all eight values in a spare preset.

## Sound
Single phase source with shared saw and 50% pulse, quadratic edge correction on the main waves, octave divider and white noise. 88.2 kHz fixed-point voice rendering, four trapezoidal low-pass stages with algebraic feedback and cubic saturation. The stock T2 envelope controls amplitude and scales the filter contour. Orange adds an exponential filter decay. Pitch slides use the last increment on the allocated voice and linear frequency smoothing. This can glide from a previous note when that voice is reused. Glide can be inconsistent in poly mode.

The target is SH-101 bass articulation. No measured analogue calibration, full mixer, PWM, selectable divider, analogue drift or guarantee of tuned self-oscillation. Main oscillator resets on trigger. The display animation follows parameter changes and a trigger impulse. DSP and UI are separate translation units so the artwork can change independently.

## Build and verify
Use the verified [beta 30 SDK](https://hundekraft.github.io/op1-workshop/beta/source/hundekraft-3.4-beta-30-source.tar.gz), SHA-256 cc8035ba46c2d1929501a3add1b34430aba0f05540229a52dbd31ee4e1a1a3ed. Set HK to its absolute ext/kennel folder. Put bfin-elf-gcc and bfin-elf-ld on PATH. This build used GCC 7.3.0 bfin-uclinux with bfin-elf command aliases. Run from the directory containing the carlton folder.

~~~sh
python3 "$HK/tools/kennel/pack.py" carlton -o carlton.knl
python3 carlton/check.py "$HK"
cc -O2 -fsanitize=undefined -fno-sanitize-recover=undefined carlton/test.c -o audio-test
./audio-test
python3 carlton/metrics.py
cc -O2 -fsanitize=undefined -fno-sanitize-recover=undefined carlton/test_display.c -lm -o screen-test
./screen-test
~~~

metrics.py requires NumPy. The audio test writes ten mono signed 16-bit raw oscillator probes at 88200 Hz. generate.py emits coeff.h to stdout. Run python3 panels.py > marks.h from the source folder with ImageMagick convert available. These three packed 2-bit tiles are cropped from the Figma reference.

## Checks on the build host
- 10,448 bytes packaged. SDK C and Python reference loader outputs agree at two test bases with mock service addresses. The required symbols are in kn_exports.c.
- 256 extreme control combinations, 16,777,216 generated samples, absolute peak 21,843. Undefined behaviour sanitiser passed. Host test supplies fixed velocity and bypasses the stock T2 multiplier. A 110 Hz probe shows the fundamental and 55 Hz sub.
- 9,216 simulated display frames plus six previews. The 42-unit outer diameter annulus passed 2,475 placements across 320, 376 and 400 raster rows. At half coverage the two diameters differed by at most one pixel. The preview uses native capsule and ring code with an approximation of firmware line drawing for diagonals and the ripple.
- Still to check on OG: CPU headroom, clicks, high resonance, note transitions and stolen voices, display joins and refresh, Shift persistence, modulation, T2 interaction. No hardware writing or GitHub publication.

## Credits
Carlton studies by nfp. Code under GPL-3.0-or-later with OP-1 firmware permission, see LICENSE and NOTICE for the SDK terms. The visual reference is Ettore Sottsass, Carlton and Bacterio. Panel data in marks.h and reference.png derive from the [laminate reference](https://www.artsy.net/artwork/ettore-sottsass-laminate) in the private Figma board. No rights to the original artwork are granted. Clear or replace those fragments before distributing publicly.

Run cc -O2 carlton/test_slide.c -lm -o slide-test followed by ./slide-test to check 33 forward and reverse positions on three raster sizes. The test generates simulated 320 × 160 PPM frames for the forward sweep and a 112-frame motion study. The mock approximates firmware strokes. A hardware visual check is still needed.

## 0.1.6
Horizontal rails use one continuous rounded stroke with a single subpixel coverage calculation. Diagonal tips, triangle corners and ripple ends use the exact transformed stroke width and subpixel position. Each corner receives one round join. Run cc -O2 carlton/test_rails.c -lm -o rails and ./rails. The isolated green rail has no increase in pixel coverage at either edge over 76 widths and three raster sizes.
The DSP source is identical to 0.1.4. T2 is applied by the host after render (synth_sdk/op1_plugin.h). The additional filter contour reads the native envelope and uses its own decay. Native T2 behaviour needs a device test.

To rebuild the bank, run python3 carlton/bank.py "$HK" >bank.txt then cc -O2 carlton/test_bank.c -o bank and ./bank <bank.txt. The test uses three pitches per sound before T2, effects or LFO. See Bank.txt for the patch list.
