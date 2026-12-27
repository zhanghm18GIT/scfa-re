# Ship wakes in motion

[Play or download the full comparison](./waterline.mp4?raw=true) · 14 clips at 24 fps, without audio

Each row follows the same replay and camera path. The left column shows the original FAF unit effects with RE water enhancements disabled. The middle column shows upstream RE at 7385bbe. The right column shows the waterline changes proposed in [draft #1283](https://github.com/Draiget/scfa-re/pull/1283). Where two views are stacked, the top row enables the extra foam and the bottom row disables it. The original FAF effects stay enabled.

Captured at 1920 × 1080 on Vulkan with an RTX 3070 Ti Laptop GPU. The water views use quality 2, SSR, detailed water, caustics at 100%, simulation and ship waves. The columns are cropped and scaled alike. Frames are paired by game time. The renderer can place individual wavelets and particles differently between runs.

## Propeller wash during acceleration, braking and restart

![UEF frigate slowing down and starting again](transition.webp)

## Fine and broad bows

![UEF frigate approaching with foam on and off](bow.webp)

![UEF destroyer with foam on and off](flanks.webp)

## Low view and turn

![A moving frigate seen just above the surface](course.webp)

![Cybran cruiser turning through its own wake](turn.webp)

## Ships at rest

![Moored UEF frigate](moored.webp)

![Moored UEF destroyer](destroyer.webp)

## Fleets

![Zooming out above a mixed formation of 625 ships](fleet.webp)

![A closer view of 289 tightly spaced ships](crowd.webp)
