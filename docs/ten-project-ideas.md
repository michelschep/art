# Ten p5.js art project ideas

Dec 12, 2026

Ten series that each combine Coding Train techniques with a piece of mathematics and a nod to art history. Every work uses the same square canvas: **1080 × 1080 px**, seeded randomness, so any piece can be reproduced.

## 1. Tidewriter

Pendulum drawings that look like handwriting from the sea.

- **Math:** damped sines, x = sin(at + φ)·e^(−dt); Fourier epicycles
- **Techniques:** Lissajous curves, double pendulum, Fourier drawing
- **Nod to:** Ben Laposky's oscilloscope images
- **Works:** *Low Tide* (one faint line, 20,000 steps) · *Ratio Table* (grid of a:b ratios) · *Storm Letter* (chaotic pendulum ink)

## 2. Mycelium Atlas

Maps of invisible underground kingdoms.

- **Math:** nearest-attractor growth; line width from branch area (pipe model)
- **Techniques:** space colonization, diffusion-limited aggregation, Perlin noise
- **Nod to:** Ernst Haeckel's natural history plates
- **Works:** *Two Colonies* (rivals meeting) · *Spore Rain* · *Root Cathedral*

## 3. Salt and Silk

Living skins that grow, then get marbled.

- **Math:** Gray-Scott reaction diffusion; displacement formulas for marbling
- **Techniques:** reaction diffusion, marching squares, mathematical marbling
- **Nod to:** Turing's morphogenesis and Japanese suminagashi
- **Works:** *Leopard Tide* (feed rate varies across canvas) · *Contour Silk* · *Comb Drawn*

## 4. Paper Cities

Impossible towns folded from simple tiles.

- **Math:** constraint propagation and entropy
- **Techniques:** Wave Function Collapse, 10PRINT, quadtree
- **Nod to:** Paul Klee's architectural colour grids
- **Works:** *Canal Town* · *Night Shift* (only windows lit) · *Zoning Error* (tile scale follows a quadtree)

## 5. Prime Weather

Number sequences read as climate charts.

- **Math:** primes, Collatz and Recamán sequences
- **Techniques:** Ulam spiral, arcs, data visualization
- **Nod to:** Agnes Martin's quiet grids
- **Works:** *Prime Drizzle* · *Collatz Reeds* (turn left if even, right if odd) · *Recamán Skyline*

## 6. Murmur Ink

Flocks that paint with their flight paths.

- **Math:** vector fields; separation, alignment and cohesion
- **Techniques:** boids, Perlin flow field, low-opacity trails
- **Nod to:** East Asian ink wash painting
- **Works:** *First Flight* · *Predator* (one hunter tears the flock) · *Calm Field*

## 7. Broken Compass

Perfect ornaments that slowly lose their discipline.

- **Math:** golden angle 137.5°; contact angle in Hankin's method; noise as disorder
- **Techniques:** Islamic star patterns, phyllotaxis, rose curves
- **Nod to:** Vera Molnár's controlled disorder
- **Works:** *Order to Noise* (disorder grows left to right) · *Sunflower Mosque* · *One Degree Off*

## 8. Slow Avalanche

Woven textiles built from falling grains.

- **Math:** abelian sandpile: a cell with 4 grains topples to its neighbours
- **Techniques:** sandpiles, falling sand, elementary cellular automata
- **Nod to:** Anni Albers' weaving
- **Works:** *Million Grains* · *Rule 30 Loom* · *Strata* (coloured sand layers)

## 9. Chladni Choir

Portraits of chords, drawn by sand on a vibrating plate.

- **Math:** cos(nπx)cos(mπy) − cos(mπx)cos(nπy) = 0
- **Techniques:** particle system, FFT, microphone input (optional)
- **Nod to:** Ernst Chladni's sound figures
- **Works:** *Major Third* · *Dissonance* · *Your Voice* (live input picks n and m)

## 10. Darwin's Window

Stained glass that evolves toward a hidden landscape.

- **Math:** fitness as pixel difference; Voronoi cells
- **Techniques:** genetic algorithm, weighted Voronoi stippling, pixel array
- **Nod to:** medieval stained glass
- **Works:** *Generation 1 to 10,000* (nine stages in a grid) · *Glass Dunes* · *Extinct Species* (the rejected children)

## Does it already exist?

A quick web search on 12 December 2026. None of the ten base ideas is new. Where a twist was not found, that only means these searches did not show it.

| Idea | Already exists | Not found |
| --- | --- | --- |
| 1. Tidewriter | Yes: [harmonographs](https://en.wikipedia.org/wiki/Harmonograph); tide data art such as [Tidal Datum](https://www.adriensegal.com/tidal-datum) and [Tide to Time](https://www.kerrieoleary.ie/tide-to-time) | High tides erasing earlier ones |
| 2. Mycelium Atlas | Yes: [space colonization experiments](https://jasonwebb.github.io/2d-space-colonization-experiments) | Colonies keeping apart so a border appears |
| 3. Salt and Silk | Yes: [reaction diffusion](https://www.media.mit.edu/projects/on-reaction-diffusion/overview/) is very common | The combination with marbling |
| 4. Paper Cities | Yes: [Wave Function Collapse](https://github.com/mxgmn/WaveFunctionCollapse) is widely used, also for cities | Nothing clearly new |
| 5. Prime Weather | Yes: [sequence art](https://declanoller.github.io/2018/08/20/neato-sequence-art) and [Ulam spiral prints](https://www.saatchiart.com/art/Mixed-Media-UlamX6/84828/4495225/view) | Nothing clearly new |
| 6. Murmur Ink | Yes: [swarm art](https://cdv.dei.uc.pt/wp-content/uploads/2017/11/gm14a.pdf) | Nothing clearly new |
| 7. Broken Compass | Yes: [Hankin star patterns](https://cs.uwaterloo.ca/~csk/other/starpatterns/), also [generative ones](https://www.media.mit.edu/projects/constellations/overview/) | Disorder growing across the pattern |
| 8. Slow Avalanche | Yes: [sandpiles](https://wikipedia.com/wiki/Sandpile) and [automata in weaving](https://arxiv.org/pdf/1508.02868) | Sandpiles as textile |
| 9. Chladni Choir | Yes, including [live voice input](https://kody-w.github.io/learnwithkody/examples/cymatics-plate/) | Nothing clearly new |
| 10. Darwin's Window | Yes: [evolved art with shapes](https://arxiv.org/abs/1904.06110) | Showing the rejected children |
