# Unit mesh draw test

This scene uses Open Palms and locally generated torus meshes. It needs no third-party mod. Screenshots use the same camera and map positions. The model order in the game is 65,536, 65,537 and 131,072 triangles from left to right.

1. With Python and NumPy, run `python rings.py "<Forged Alliance install>" "<empty test folder>/assets"`. This reads the local scout's SCM header and skeleton from the game's units archive and writes only to the test folder. No game files are included here.
2. In an isolated game setup, mount the generated assets directory at `/`. Mount a separate hook folder and put `simInit.lua` under its `lua` folder. Add the folder's mount point to the game hook list.
3. Start a sandbox game on Open Palms (SCMP_007) with army 1. Look at the centre of the map after three seconds. The camera position used here was `Vector(256,22,256)`, orientation `{0,1.5,0}`, zoom `100`.

The first two rings have 32,768 vertices each. Their vertex buffers are identical. An extra copy of the first triangle is appended to the second ring's index buffer. The last ring has 65,536 distinct vertices and 131,072 unique triangles. Both its halves must be present. A fourth mesh with 76,800 unique triangles is available for additional checks by substituting `76800` into the list of counts.

Only the game screenshots are needed to compare the results. The scripts are here to make the scene reproducible. They do not change the engine or the installed mod.

## Optional last-range stress test

After making the three meshes, run `python high.py "<empty test folder>/assets"`. In the sim hook replace the list of counts with `{65536,131072,16809984}`. The third ring uses 32,768 vertices. It draws the first half, repeats a single triangle 16,744,448 times, then draws the missing half. Only the final 32,768 triangles complete the ring. Expect a larger index buffer and additional GPU work. This deliberately exercises the draw range, not scene complexity or frame rate.

| Original Steam game, x86 D3D9 | Patched RE, x64 D3D12 |
|---|---|
| ![Two rings](stock-257.jpg) | ![Three rings](large-x64.jpg) |

The Steam original did not display the final ring on the test PC. The same result occurred with and without a graphics trace. The screenshot here uses the uninstrumented game. The patched renderer displayed the final half on draw 257. This comparison does not establish an absolute engine limit.

## D3D11 at index 65535

These two screenshots compare the same three variants of the **131,072-triangle** ring. Each has 65,536 vertices. The left ring moves the last 16,384 triangles to the front. The middle ring keeps the original order and uses constant UVs. The right ring uses the same constant UVs and swaps the two halves of the triangle list. The left ring shows why a seam is easy to miss when checking only one triangle order.

| x64 D3D11 with draw splitting and 16-bit GPU indices | Same scene with 32-bit GPU indices |
|---|---|
| ![The left ring has a missing sector. Thin gaps cut across the other two.](d11-before.jpg) | ![All three rings are complete.](d11-after.jpg) |

Both runs use the same 16-bit indices on disk. Only the D3D11 upload format changes for meshes that can reach vertex 65,535.
