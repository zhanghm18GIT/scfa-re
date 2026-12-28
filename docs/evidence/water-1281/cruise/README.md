# Ship wakes at cruise and on restart

[Watch the three-way comparison (69 s)](wake.mp4?raw=true) · [Watch the patched view at 1080p (52 s)](water.mp4?raw=true) · [Draft PR #1283](https://github.com/Draiget/scfa-re/pull/1283)

Read left to right. The two long views at cruise stack the same three views from top to bottom so the faint ends of the wakes fit on screen.

1. Stock FAF effects on RE with the water enhancements off.
2. Upstream [7f559ee](https://github.com/Draiget/scfa-re/commit/7f559ee1356dfb1bf2df4a315ae647e28f21302c) with the water enhancements on.
3. The same upstream build with [the draft](https://github.com/zhanghm18GIT/scfa-re/commit/c6fa5f54a47e76b619b329f0b4b4a3abbd74b1df) and all the same water settings enabled.

The shots use SCMP_009, FAF Develop 3841, Vulkan and an RTX 3070 Ti Laptop at 1920 × 1080. Both enhanced views use water quality 2, simulation, hull waves, surface detail, foam, caustics and screen-space reflections. The clips match replay time and camera paths. The videos run at 24 fps with the nearest captured frame for each time. The loops run at 15 fps.

| Time | Comparison loop |
|---|---|
| 0:00.0 | [Start, coast to a stop and restart](transition.webp) |
| 0:10.7 | [Restart at the propellers](detail.webp) |
| 0:13.7 | [Frigate at speed 6.0](length.webp) |
| 0:17.8 | [Destroyer at speed 5.5](lengthlarge.webp) |
| 0:21.9 | [Wash after braking](brake.webp) |
| 0:25.2 | [Destroyer accelerating](destroyer.webp) |
| 0:29.5 | [Moored frigate](still.webp) |
| 0:32.4 | [Frigate at a low angle](course.webp) |
| 0:35.9 | [Frigate bow](nose.webp) |
| 0:38.3 | [Destroyer bow](blunt.webp) |
| 0:40.8 | [Cybran cruiser turning](turn.webp) |
| 0:44.1 | [Open water and wave crests](sea.webp) |
| 0:47.8 | [Wash on the beach](shore.webp) |
| 0:52.3 | [Shallow water and caustics](edge.webp) |
| 0:55.8 | [289 ships in formation](crowd.webp) |
| 1:03.3 | [625 ships, zoom out](fleet.webp) |

## Pulling away

![Restart at the stern](detail.webp)

I followed a 125 × 74 pixel strip just behind the UEF frigate from 11.63 to 14.23 seconds of game time. The largest rise and fall below use sliding 100 ms windows over linearly interpolated mean luma on a 0–255 scale. The mean absolute step uses a fixed 100 ms grid. Each row covers two runs on the same upstream revision.

| Revision | Largest rise | Largest fall | Mean absolute step | Mean luma at 13.33–14.23 s |
|---|---:|---:|---:|---:|
| 30a7c1c | 18.7 | 11.4 | 4.27 | 104.9 |
| c6fa5f5 | 9.3 | 9.7 | 2.87 | 94.0 |

## Steady speed

![UEF frigate](length.webp)
![UEF destroyer](lengthlarge.webp)

Each ship stays in view before the measurement to let its wake fill in. The emitter only catches up on a limited number of ticks if the camera switches ships. The comparison covers 18.6–23.4 seconds at a camera distance of 34. Both runs use the same ship, route and view for each pair.

I measured contrast in a 68-pixel band along the track against two 50-pixel strips of water on either side. I averaged the frames and smoothed the result over 84 pixels along the track. Starting 222 pixels astern, I used the first drop below the given contrast as an estimate of the end of the continuous wake. Distances are pixels from the stern at the original resolution. Figures are means of two runs.

| Ship and view | 6 luma levels | 8 levels | 10 levels |
|---|---:|---:|---:|
| Frigate, stock effects | 867 | 724 | 541 |
| Frigate, draft | 795 | 689 | 587 |
| Destroyer, stock effects | 851 | 767 | 677 |
| Destroyer, draft | 982 | 888 | 542 |

On the destroyer the brighter core stops earlier and the faint end stretches farther. Surface reflections and the brightness of the surrounding sea affect the cutoffs. The sparse particles still use the original lifetimes.

## Formation and zoom

![Dense formation](crowd.webp)
![Mixed fleet](fleet.webp)

See the [PR measurements](https://github.com/Draiget/scfa-re/pull/1283) for separate runs with frame capture disabled.
