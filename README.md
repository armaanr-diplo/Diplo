# Diplomacy maps

Two eight-player Diplomacy maps on real shorelines and terrain. Each one is a playable board that opens in a web browser. There is nothing to install.

| Map | Open this file | Supply centers | To win |
|---|---|---|---|
| **Great Lakes** (version 4, the latest) | `great-lakes/index.html` | 41 | 21 |
| **New York City** | `index.html` | 41 | 21 |

![Great Lakes map](great-lakes/great-lakes-map.jpg)

## Play

1. On this page, press **Code**, then **Download ZIP**.
2. Unzip it.
3. Open one of the files in the table above.

Tap a unit to see where it can go, then tap a marked spot to move it. Press **Next season** to move the calendar and update who owns each center. The rules, starting positions and full adjacency table are on each map's page.

## Great Lakes: what's different

- **Powers:** Chicago, Wisconsin, Minnesota, Michigan, Ohio, Toronto, Buffalo and Thunder Bay. Wisconsin and Michigan start with four units, everyone else with three.
- **Island depots:** six supply centers sit out on the lakes, and only fleets can capture them.
- **Connected lakes:** fleets sail straight from one lake to the next. No canal territories.
- **Fleets do double duty:** a fleet at sea can convoy and support in the same turn.
- **Crossings:** armies cross open water only at the eight marked bridges and ferries, or by convoy.

Versions 1 to 3 are in `great-lakes/older-versions`.

## Test the balance yourself

`great-lakes/balance-test` has the computer players used to balance the Great Lakes map. You need Python 3 and a C++ compiler (`g++`).

```
cd great-lakes/balance-test
python3 run.py
```

It plays about 2,000 games per column and prints how often each power finishes first. Add `--games 24000` for the size used on the map page. The computer players support, convoy and gang up on the leader, but they don't negotiate, so treat the results as a check on the map and not a forecast.

## Put it on a website

Each map is a plain web page with nothing to build. Copy its two files into the same folder on your site:

- **New York City:** `index.html` and `flat.webp`
- **Great Lakes:** `great-lakes/index.html` and `great-lakes/lakes.webp`

You can rename an `index.html` (for example to `nyc.html`), but keep the `.webp` file next to it under its exact name.

To put it inside an existing page:

```html
<iframe src="/diplo/index.html" title="NYC Diplomacy" style="width:100%;height:90vh;border:0"></iframe>
```

## Good to know

- Each person's board is saved only in their own browser. Moves are not sent to other players.
- It is a board, not a referee: it shows legal moves, tracks supply centers and advances seasons, but it does not collect secret orders or resolve battles.
- **Copy position** copies the current position as text to paste into a chat.

New York City terrain and shorelines: U.S. Geological Survey 3D Elevation Program and U.S. Census Bureau TIGER. Great Lakes shorelines and rivers: U.S. Geological Survey National Map. Great Lakes terrain and depths: NOAA.
