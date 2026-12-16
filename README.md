# art

Generative art made by Michel Schep together with Claude (AI). Verdicts such as "museum candidate" in the gallery are an AI opinion.

## Gallery

`index.html` is a single page with 83 works in twenty projects (three of them marked as rejected). Every work carries a label from our own style hierarchy, shown under "Styles", where styles we have not tried yet are listed too. It loads p5.js and mp4-muxer from a CDN.
Run it through a web server (the film does not load its download from `file://`):

```
python3 -m http.server
```

| Project | About |
|---|---|
| Style Spikes | The earthquakes of Fault Fur drawn twenty times, each in another style and named after it: five on the map (Stipple, Voronoi, Contour, Glitch, Stained Glass) and five without it (Op Art, Ink Wash, Circle Packing, Truchet, Isometric), then three that look like a place or a material (Grove, Pond, Marbling), and three more styles (Falls, Ringing Globe, Magnitudes) and three made of thick dots (Seed Head, Gumballs, Swell), and one made of a single complex formula (Antipodes) |
| Four Sources | Other data, each in a form made for it: births in the United States knitted as a blanket (Birth Blanket), global temperature grown as one snow crystal (One Snowflake), rocket launches as smoke (Launch Smoke) and planet systems as lace (Orbit Lace) |
| Beyond Flat | Carbon dioxide as a folded sheet (Folded Years) and great earthquakes as light under water (Forty Drops) |
| Solar Years | 275 years of monthly sunspot numbers as loops around one Sun (Sun Crown) and as magnetic field lines (Field Lines) |
| Unseen Forces | Physics as abstract models: electrons branching through a landscape (Branched Flow), frozen magnetic vortices (Frozen Vortices), a slice through a hydrogen atom (One Electron), a quantum particle in a box (Quantum Carpet) and a crystal of repelling electrons (Crowded Electrons) |
| Moving Legs | Shtuka legs drawn as an echo, a count and a journey (Echoing Legs, On the Circle, Excursion) |
| Over the Integers | Number-theory ideas behind shtukas over the whole numbers: primes as loops (Closed Orbits), as threads (The Weave of Reciprocity) and as waves (Primes from Waves) |
| Motion | A seamless loop of sand on a vibrating plate (Chladni Breath, Pendulum Wave and Quantum Billiard) |
| Mandelbrot Redrawn | The Mandelbrot set bent by real data: Torn Set (earthquakes), Storm Plane (Atlantic hurricane tracks), Volcano Orbits Set Planet (3D, volcanoes and the sea floor) and Zeta Eclipse (zeta zeros) |
| Gouache | Layered paint and cut paper made from real data: Sea Floor Paper, Rain Diary and Combed Drops (marbling with earthquakes) and Bristle Storms (Atlantic storm tracks) |
| Planet Transforms | Heavy mathematics on Earth data: Hyperbolic Earth, Loxodrome Quakes and Harmonic Earth (3D) |
| El Super Nino | The 2026 Pacific warming (NOAA Nino 3.4 index, 1950 to 2026) drawn two ways: Heat Ridges (3D spiral of ridges) and Nino Fur (a pelt of hairs) |
| In the Round | 3D works you can turn and zoom: Pearls (Apollonian soap bubbles), Fault Globe and Fault Pelt (the Earth in quake fur) and Knot Fur |
| High Water | Pendulum drawings; several use Rijkswaterstaat water levels for Vlissingen, 1 January to 31 March 2018 (via MATROOS, as included in Deltares/hatyan) |
| Mycelium Atlas | Space colonization growth |
| Tide Signals | The same water levels as clocks and hatching |
| Shtuka | Arithmetic geometry, including *Shadows of a Thing* |
| Count of Days | The Maya calendar, Guatemala. Made by an AI, not by a Maya artist; no textile designs are copied |
| Riddagshausen | Half-timbered walls of a district of Braunschweig through conformal maps, hyperbolic tiling and flow fields; earlier attempts are kept and marked |
| Restless Earth | Earthquakes (USGS), Atlantic hurricanes (NOAA HURDAT2), Arctic sea ice (NSIDC), witnessed meteorite falls, Mauna Loa CO2, wildfires (NASA MODIS), sea depth (NOAA ETOPO) and volcanic eruptions (Smithsonian GVP) combed into fibre works, plus Tiger Fur, Cowlick Fur and Mane Fur made from the same earthquakes without a map |

## Shadows of a Thing

A cloud of gold cubes turns in a dark room. Its three shadows read 34, 8 and 41: 34 = 41 + 1 − 8.

- Film: `shadows-film.mp4` · still: `shadows-film.png`
- Source: `film/` (ray tracer in C, synthesised sound). Build with `film/build.sh`.

## Documents

In `docs/`: the ten project ideas, the Tidewriter production plan, p5.js art websites and Coding Train techniques.
