# Tidewriter production plan

Dec 12, 2026

Five p5.js artworks of pendulum drawings that look like handwriting from the sea, built on one shared engine.

## Shared foundation

- **Canvas:** 1080 × 1080 px, 90 px margin, `pixelDensity(1)`
- **Seed:** read from `?seed=`; feed it to `randomSeed()` and `noiseSeed()`
- **Controls:** R = new seed, S = save PNG, space = pause
- **Rendering:** draw many short segments per frame so the line appears to be written
- **Structure:** one `tide.js` (seed, palette, pendulum functions) plus one sketch file per artwork

| Colour | Hex | Use |
| --- | --- | --- |
| Paper | #F2EDE1 | background |
| Ink | #12263A | main line |
| Deep | #1F4E66 | second line |
| Foam | #9FC3C7 | guides and highlights |
| Rust | #B5543A | one accent per work |

The base of most works is the harmonograph, a sum of damped sines per axis:

```latex
x(t)=\sum_{i=1}^{2} A_i \sin(f_i t+\varphi_i)\,e^{-d_i t}
```

## 1. Low Tide

One faint line that slowly settles, like water leaving sand.

- **Math:** harmonograph, f near 2 and 3 with a detune of 0.002 to 0.01
- **Parameters:** A = 225, d = 0.002 to 0.006, t step 0.02, 20,000 steps
- **Style:** Ink at alpha 40, weight 0.6; the last 500 steps in Rust
- **Steps:** pick phases from the seed; draw 100 segments per frame; stop at the last step
- **Done when:** ten seeds give ten clearly different, unclipped figures

## 2. Ratio Table

A specimen chart of 25 frequency ratios.

- **Math:** Lissajous, x = sin(at + δ), y = sin(bt), for a and b from 1 to 5
- **Parameters:** 5 × 5 grid, cells of 180 px, curve radius 70 px
- **Style:** Deep lines; Rust for cells where a = b; small a:b labels
- **Motion:** δ grows by 0.005 per frame, so all figures turn together
- **Done when:** the animation loops without a jump at δ = 2π

## 3. Storm Letter

A chaotic pendulum writes an unreadable page.

- **Math:** double pendulum, integrated with fourth-order Runge-Kutta, fixed step
- **Parameters:** both arms 30 px, equal masses, start angles 90° to 170°
- **Mapping:** pen = write position + tip offset; the write position moves right 0.4 px per step
- **Layout:** 11 lines, 80 px apart; a new pendulum for each word, gaps between words
- **Style:** Ink; weight follows tip speed, slow = thick
- **Done when:** it reads as handwriting from 2 metres and as physics up close

## 4. Ghost Shore

Circles riding circles trace a coastline that never existed.

- **Math:** discrete Fourier transform of a closed shape
- **Input:** 256 points on a circle, radius distorted with looping Perlin noise
- **Parameters:** terms sorted by size; start with 4, add more each lap up to 256
- **Style:** circles in Foam at alpha 60; every lap leaves its trace in Ink
- **Done when:** the last lap matches the input shape within 1 px

```latex
X_k=\frac{1}{N}\sum_{n=0}^{N-1} z_n\,e^{-2\pi i kn/N}
```

## 5. Spring Tide

Sixty pendulum strokes stacked into a rising sea.

- **Math:** damped sines with a phase shift of 0.12 per row
- **Parameters:** 60 rows, 15 px apart; amplitude 4 to 45 px, largest near the middle
- **Style:** gradient from Foam (top) to Ink (bottom); each row hides what lies behind it
- **Accent:** one Rust circle as the moon, its height set by the seed
- **Done when:** the rows read as one body of water, not as separate lines

## Build order

- [ ] Shared engine: seed, palette, save, harmonograph
- [ ] Low Tide
- [ ] Ratio Table
- [ ] Spring Tide
- [ ] Ghost Shore
- [ ] Storm Letter (hardest: layout and chaos)
- [ ] Gallery page with a seed field per work
