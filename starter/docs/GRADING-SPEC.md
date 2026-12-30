# TrayScan grading rules, version 3

Tandula Machine Works (fictional) · Quality lab, Raipur · approved by the lab head on 18 November 2026

TrayScan is our lab analyser. A technician spreads about 100 rice grains on a matte blue tray, and a camera takes one top-down photo. The software finds every object in the photo, measures it and grades the sample. Rice mills use the result to agree a price with farmers and traders, so **two copies of the program must always give the same answer for the same photo.** That is why every rule below is exact.

When the code and this document disagree, this document wins.

---

## G1. The photo file

- The photo is a **binary PPM** file. The header is ASCII text, then the pixels follow as raw bytes.
- Header tokens, in this order: the magic `P6`, the width, the height, the maximum value. The maximum value is always `255`.
- Tokens are separated by any whitespace (spaces, tabs, line breaks).
- **Comments.** A `#` starts a comment that runs to the end of the line. A comment can appear before or after any header token. Keep the comment text (without the `#`); TrayScan puts its settings there.
- After the maximum value there is exactly **one** whitespace byte. Everything after that byte is pixel data: 3 bytes (red, green, blue) per pixel, rows from top to bottom, each row from left to right. A pixel byte can have any value, including the value of `#` (35) or a newline (10).
- Anything else (wrong magic, missing size, maximum value not 255, too few pixel bytes) is an error.

The scanner writes two comment lines. The first one holds the settings you need:

```
P6
# TRAYSCAN-2 sample=RS-1041 variety=MSR-SL scale_px_per_mm=5.00 captured=2026-11-21T10:42
# lab=Raipur-QA operator=QA-03 lamp=ring-LED tray=blue-matte
480 360
255
```

`scale_px_per_mm` tells you how many pixels make one millimetre.

## G2. Object pixels

A pixel belongs to an object when `r + g + b >= 240`, added as normal integers. Every other pixel is tray (background).

## G3. Components

- Object pixels that touch, **including touching only at a corner** (8-connectivity), belong to the same component.
- Number the components in **raster order**: read the rows from top to bottom and each row from left to right. The first object pixel you meet that has no number yet starts a new component with the next number (0, 1, 2, ...).
- A component can be very large (a spilled sample can cover the whole photo). Your code must not crash on a photo of any size up to 4000 x 4000 pixels.

## G4. Measurements

For each component, with `n` pixels at positions `(x, y)` (column, row):

| Value | Rule |
| --- | --- |
| `area` | `n`, the number of pixels |
| `cx`, `cy` | the mean of `x` and the mean of `y` |
| `mean_r`, `mean_g`, `mean_b` | the mean of each colour over the component's pixels |
| `mu20`, `mu02`, `mu11` | `Σ(x − cx)² / n`, `Σ(y − cy)² / n`, `Σ(x − cx)(y − cy) / n` |
| `λ1`, `λ2` | `(mu20 + mu02)/2 ± sqrt(((mu20 − mu02)/2)² + mu11²)` (use 0 if `λ2` comes out below 0) |
| `length_px` | `4 × sqrt(λ1)` |
| `width_px` | `4 × sqrt(λ2)` |
| `touches_border` | true if any pixel has `x = 0`, `y = 0`, `x = width − 1` or `y = height − 1` |

This is the "second moments" method. It gives the same length whichever way a grain lies on the tray. Use `double` for every calculation. Colour sums can be large: a 4000 x 4000 photo has 16 million pixels.

Convert to millimetres by dividing by `scale_px_per_mm`. Areas: `area_mm2 = area / scale²`.

## G5. Classes

Give each component exactly one class. Check the rules **in this order**; the first one that matches wins.

| Order | Class | Rule |
| --- | --- | --- |
| 1 | `dust` | `area < 15` pixels |
| 2 | `edge` | `touches_border` is true (the grain is cut off, so it cannot be measured) |
| 3 | `foreign` | `(mean_r + mean_g + mean_b) / 3 < 150` (stones, unhusked paddy, soil) |
| 4 | `discoloured` | `mean_r − mean_b >= 45` (yellowed or heat-damaged grains) |
| 5 | `cluster` | `area_mm2 > 1.8 × whole_area_mm2` of the variety (grains lying against each other) |
| 6 | `whole` | `length_mm >= 0.75 × avg_whole_length_mm` of the variety |
| 7 | `broken` | everything else |

The variety comes from the photo header (`variety=...`). Its reference values are in `data/varieties.csv`.

## G6. Cluster estimate

For a cluster, the estimated number of grains is `area_mm2 / whole_area_mm2` rounded to the nearest whole number, with halves rounded away from zero (2.5 becomes 3). The estimate is never below 2.

## G7. Summary numbers

| Number | Meaning |
| --- | --- |
| `whole`, `broken`, `discoloured`, `foreign`, `clusters`, `dust`, `edge` | how many components got each class |
| `cluster_grains` | the sum of the estimates of all clusters |
| `broken_pct` | `100 × broken / (whole + broken)`, or `0` when `whole + broken` is 0 |

Clusters, discoloured grains and edge grains are **not** part of `broken_pct`. The lab reports them separately.

## G8. Output

The summary is one line, single spaces, no trailing space, `broken_pct` with exactly one decimal (`printf("%.1f")`):

```
sample=<sample> variety=<code> whole=<n> broken=<n> broken_pct=<x.x> discoloured=<n> foreign=<n> clusters=<n> cluster_grains=<n> dust=<n> edge=<n>
```

The program also writes `<sample>_objects.csv`, one row per component in id order. `src/cli.cpp` already does this; it uses your functions.
