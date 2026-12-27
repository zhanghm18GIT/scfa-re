# Ship wakes and the waterline

[Watch the full comparison · 52 seconds · H.264](waterline.mp4?raw=1)

**Left** shows the original FAF effects on RE with its water enhancements disabled. **Centre** shows upstream [7385bbe](https://github.com/Draiget/scfa-re/commit/7385bbec38278968fd0b7b95535168a295db0f74). **Right** shows a rendering experiment based on the same upstream commit. [Draft #1283](https://github.com/Draiget/scfa-re/pull/1283) still has the earlier code.

Where there are two rows, the top row has simulation foam on. The lower row turns it off for the two enhanced views. Hull waves stay on and the original FAF particle effects remain available.

## How the bow parts the water

The two UEF ships have different waterlines. The experiment samples the mesh where it crosses the nominal water plane, stores the widths and uses them to shape the bow wave. The moving ship also leaves short ripples in the water using the texture from the original idle effect.

### Frigate

![Frigate, approaching the camera](bow.webp)

### Destroyer

![Destroyer from above](flanks.webp)

## Starting and stopping

The same frigate moves off, slows to a stop, waits and accelerates again. Watch the wash behind the stern on the second run. It can still brighten abruptly.

![Frigate starting and stopping](transition.webp)

## Close to the surface

![Frigate under way from a low camera](course.webp)

## Steering through a turn

![Cybran cruiser turning](turn.webp)

## At anchor

![Stationary UEF frigate](moored.webp)

![Moored UEF destroyer](destroyer.webp)

## Pulling back over the fleet

This replay starts with 625 vessels from four factions. At simulation tick 165, 624 had changed position since the preceding sample. The fine wave treatment fades with distance and covers up to 32 nearby hulls. The wider view uses the ordinary wake system.

![Mixed fleet at increasing camera distance](fleet.webp)

## Capture notes

The three views use the same scripted camera and the same replay for each scene. The captures run on FAF 3841 with x64 RE, Vulkan, a GeForce RTX 3070 Ti Laptop GPU and a 1920 × 1080 window on SCMP_009. Video frames are cropped, scaled and matched by nearest game time. Playback follows game time at 24 frames per second. Some frames repeat, especially in the fleet view. The WebP previews run at 14 frames per second.

## Checks on these clips

At rest, a 659 by 14 pixel strip along the frigate's waterline was sampled every 0.1 seconds. A sample counted as a flash if its luma exceeded both adjacent samples by more than 45 on a 0–255 scale. There were 990 such samples upstream and one in the experiment, out of 405,944 comparisons per build. This counts isolated bright pixels within this view.

During the stop and restart, the mean absolute change in a tracked patch behind the stern fell from 4.88 to 3.86 over 96 intervals of 0.1 seconds. The largest change rose from 27.04 to 32.01. The patch includes ordinary waves and highlights.

## Fleet cost

Each build ran twice without frame capture, using the same 625-ship replay with the frame limit set to 144. The table shows median GPU milliseconds per frame from the engine's 30-frame profile blocks, omitting the first block in each view. There were 48 blocks per build at medium range, then 52 upstream and 53 in the experiment at long range.

| Camera | Upstream GPU | Experiment GPU | Upstream water draw | Experiment water draw |
| --- | ---: | ---: | ---: | ---: |
| Medium | 2.430 | 2.775 | 0.710 | 1.135 |
| Far | 1.980 | 2.100 | 0.679 | 0.804 |

The median wall time per frame was 6.71 ms in all four cases under the frame cap. These are Vulkan measurements on this machine. They do not measure uncapped throughput or other backends.
