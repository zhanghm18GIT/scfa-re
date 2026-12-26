# Unit mesh draw test

This scene uses Open Palms and locally generated torus meshes. It needs no third-party mod. Screenshots use the same camera and map positions. The model order in the game is 65,536, 65,537 and 131,072 triangles from left to right.

1. With Python and NumPy, run `python rings.py "<Forged Alliance install>" "<empty test folder>/assets"`. This reads the local scout's SCM header and skeleton from the game's units archive and writes only to the test folder. No game files are included here.
2. In an isolated game setup, mount the generated assets directory at `/`. Mount a separate hook folder and put `simInit.lua` under its `lua` folder. Add the folder's mount point to the game hook list.
3. Start a sandbox game on Open Palms (SCMP_007) with army 1. Look at the centre of the map after three seconds. The camera position used here was `Vector(256,22,256)`, orientation `{0,1.5,0}`, zoom `100`.

The first two rings have 32,768 vertices each. Their vertex buffers are identical. An extra copy of the first triangle is appended to the second ring's index buffer. The last ring has 65,536 distinct vertices and 131,072 unique triangles. Both its halves must be present. A fourth mesh with 76,800 unique triangles is available for additional checks by substituting `76800` into the list of counts.

Only the game screenshots are needed to compare the results. The scripts are here to make the scene reproducible. They do not change the engine or the installed mod.
