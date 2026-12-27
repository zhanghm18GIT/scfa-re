# Stern wash and hull contact

[Watch the full comparison](./wake.mp4?raw=true) · [Draft PR #1283](https://github.com/Draiget/scfa-re/pull/1283)

Read each row from left to right.

| FAF effects | RE | Draft |
| --- | --- | --- |
| RE with the water enhancements disabled | Upstream at `5fbeca2` | The same build with the changes in #1283 |

Each row uses the same replay and camera path on Vulkan at 1920 × 1080. The video uses the nearest captured frame for each time in the replay. The left column keeps the original FAF emitters on the same engine. In clips 7 and 8 only the extra foam is disabled in the middle and right columns. Ship waves remain on.

Watch the water immediately behind the frigate as it leaves the patch where it stopped. The old patch stays white for longer in the first two columns. On the right, the brighter part of the trail stays closer to the propellers. The last two clips show the same effect under load and at strategic zoom.

## 1. Frigate starting, slowing to a stop and getting under way again

![Frigate starting, slowing to a stop and getting under way again](transition.webp)

## 2. The stern during the restart

![The stern during the restart](detail.webp)

## 3. Frigate coasting to a stop

![Frigate coasting to a stop](brake.webp)

## 4. Destroyer accelerating and cruising

![Destroyer accelerating and cruising](destroyer.webp)

## 5. Frigate under way from a low angle

![Frigate under way from a low angle](course.webp)

## 6. Cybran cruiser turning with extra foam on

![Cybran cruiser turning with extra foam on](turn.webp)

## 7. The same turn with extra foam off

![The same turn with extra foam off](turnoff.webp)

## 8. Frigate under way with extra foam off

![Frigate under way with extra foam off](courseoff.webp)

## 9. Frigate at anchor

![Frigate at anchor](still.webp)

## 10. Close view of a 289-ship formation

![Close view of a 289-ship formation](crowd.webp)

## 11. Pulling back from a mixed fleet of 625 ships

![Pulling back from a mixed fleet of 625 ships](fleet.webp)
