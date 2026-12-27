# How the hull meets the sea

[Full comparison · H.264 · 42 seconds](sailing.mp4?raw=1)

These clips show a rendering experiment. [Draft #1283](https://github.com/Draiget/scfa-re/pull/1283) still contains its earlier implementation.

**Left** shows the original FAF effects on RE with the water enhancements disabled. **Centre** shows upstream [7385bbe](https://github.com/Draiget/scfa-re/commit/7385bbec38278968fd0b7b95535168a295db0f74). **Right** shows the same upstream build with the experimental waterline treatment. All three use the original unit effects.

In two-row comparisons, the upper row enables the new simulation foam. The lower row disables it while keeping hull waves on in the two enhanced views.

### Moored destroyer

This UEF destroyer stays in the same place throughout the replay. The sea still reaches its sides.

![Moored UEF destroyer](moored.webp)

### Under way, coasting to a stop, and starting again

The UEF frigate reaches its destination, remains still for over three seconds and sets out again. Look at the short crest against the hull and at how long the stern wash remains visible. The experiment varies the size of new FAF wake sprites during startup and braking. The texture, emission count and lifetime stay the same. The trail still varies in brightness.

![Starting and stopping with simulation foam on and off](transition.webp)

### Turning cruiser

Watch the two shoulders of the Cybran cruiser as its heading changes.

![Cybran cruiser turning with and without simulation foam](turn.webp)

### Frigate at cruising speed

![UEF frigate at speed with and without simulation foam](frigate.webp)

### Pulling back from a mixed fleet

The test spawns 625 ships. They are still accelerating as the shot opens. Up to 624 move simultaneously. The extra detail fades with distance and the existing displacement and particle trails continue.

![Pullback from a close view to the fleet](fleet.webp)

Recorded in game on Windows x64 with Vulkan at 1920 × 1080 using FAF 3841. Each scene uses the same replay, settings for unit effects and camera path across columns. Frames were selected by game time, cropped and resized. The approach to the turn, the cruise and the pullback use a fast-forwarded lead-in. All shown footage plays at normal game speed. No audio.
