# NYC Diplomacy

An eight-player Diplomacy map of New York City, New Jersey, Connecticut, the Hudson Valley and Long Island. 41 supply centers; hold 21 to win. Rules, starting positions and the full adjacency table are on the page itself.

## Put it on a website

It is a plain web page with nothing to install or build. Copy these two files into the same folder on your site:

- `index.html`: the board, the rules and all the code
- `flat.webp`: the terrain picture behind the map

You can rename `index.html` (for example to `nyc.html`), but keep `flat.webp` next to it under that exact name.

To put it inside an existing page:

```html
<iframe src="/diplo/index.html" title="NYC Diplomacy" style="width:100%;height:90vh;border:0"></iframe>
```

## Good to know

- Each person's board is saved only in their own browser. Moves are not sent to other players.
- It is a board, not a referee: it shows legal moves, tracks supply centers and advances seasons, but it does not collect secret orders or resolve battles.
- **Copy position** copies the current position as text to paste into a chat.

Terrain and shorelines: U.S. Geological Survey 3D Elevation Program and U.S. Census Bureau TIGER.
