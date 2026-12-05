# Team 21 · Tabriz Municipality Palace and Sa’at Tower

| Member | Student ID | GitHub |
|---|---|---|
| Amirreza Daneshvar | 40231017 | AmirrezaDaneshvar |
| Amin Rezaeeyan | 40231023 | AminRezaeeyan |

## Phase 1 · Build the Plot

On CityLab plot **SV-3** (`city-hall`, 80 × 100 m), the tram boulevard opens onto a paved civic square. The main axis leads to a simplified model of Tabriz Municipality Palace. Four clock faces, the square stone tower, the tiered crown, and rows of arched windows identify the landmark. The smaller museum pavilion and citizen services office frame the entry, and the outdoor display, fountain, benches, and garden loop give visitors places to stop. Visitors explore the grounds and approach each building from outside.

```sh
python3 tools/citylab.py run team21
python3 tools/citylab.py lint team21
python3 tools/citylab.py check team21
python3 tools/citylab.py pack team21 --phase 1
```

The phase is static and uses the city’s standard controls. The clocks show 10:10.

![Labeled site plan from directly above](report/site.png)

## Phase 1 requirements

| Requirement | What the plot demonstrates | Code |
|---|---|---|
| Ground and paths | Full ground plane, a gate axis to the palace, a transverse walk to both pavilions, a garden loop, and 14 planted beds that divide the open ground. | `drawSquare` in [MyZone.cpp](src/MyZone.cpp) and `drawSquareGarden` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Main structures | Three buildings with more than eight drawn parts each. The palace wings have three levels, and the tower crown reaches 30.35 m above grade. | `drawPalace` in [Palace.cpp](src/Palace.cpp) and `pavilion` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Landmark | The tower has a shaft, cornices, a crown, four faces with separate hands and markers, and a flagpole. It is visible from the boulevard at an angle and directly ahead as visitors pass under the city’s sign. | `tower` and `clockFace` in [Palace.cpp](src/Palace.cpp) |
| Basic transforms | Translation and rotation place openings and lights. Wall, trim, and post boxes use nonuniform scaling. The display lid and clock disks rotate about x. | `box` in [Geometry.h](src/Geometry.h), `opening` and `clockFace` in [Palace.cpp](src/Palace.cpp), and `outdoorDisplay` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Off-center pivots | The display lid tilts 30° at its front hinge. A services door leaf swings 35° about its side hinge. Each pivot has explicit `T(p)`, `R`, and `T(−p)` calls. | `outdoorDisplay` and `serviceDoor` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Geometry reuse | 94 arched window assemblies, 12 pilasters, and 6 custom lamps. Loops place them with different positions, orientations, and scales where appropriate. | `wing` and `tower` in [Palace.cpp](src/Palace.cpp), and `drawSquareGarden` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Hand-built meshes | The extruded arch head has 50 quads, the chamfered crown has eight side quads and two caps, and the museum lid has six closed faces. All are used in the scene. | `archCap` and `crownCap` in [Palace.cpp](src/Palace.cpp), and `museumLid` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Hierarchy | The palace, tower, and dial frames each inherit the preceding transform. Each of the four dials has 12 independently oriented tick marks, two hands, and a hub. | `drawPalace`, `tower`, and `clockFace` in [Palace.cpp](src/Palace.cpp) |

## Math in code

In `outdoorDisplay`, the lid’s pivot is (p=(0,0,0.5)) in its own frame. For column vectors, the plot-space transform is

```text
M = T(-17, 0, 35.5) · T(0, 1.13, 0) · T(p) · Rx(30°) · T(-p)
```

The leftmost two factors place the display and raise the lid to its pedestal. The rightmost three shift the hinge to the origin, tilt the lid, and return the hinge to its original position. OpenGL builds the product in the order shown. The vertex experiences the factors from right to left.

For the upper back corner `v = (-1, 0.1, -0.5, 1)` in `museumLid`, the intermediate coordinates are:

| Operation | Position (m) |
|---|---|
| (T(-p)v) | ((-1, 0.1, -1)) |
| (R_x(30°)T(-p)v) | ((-1, 0.1cos30° + sin30°, 0.1sin30° - cos30°) = (-1, 0.58660, -0.81603)) |
| Translate back from the origin | ((-1, 0.58660, -0.31603)) |
| Raise to the pedestal and place the display | ((-18, 1.71660, 35.18397)) |

The red sphere in [the vertex check](report/vertex-check.png) is centered at that calculated point independently of the lid transform. It overlaps the upper back corner. For the order experiment, swap (R_x(30°)) and (T(-p)). The pivot translations then cancel, so the lid tilts about its origin and drops past the original hinge, and the rear supports protrude. The same corner moves to ((-18, 1.46660, 35.11699)). The report images use identical camera parameters. The marker and swapped transform were temporary and the final build uses the hinge sequence above.

| Correct hinge order | Swapped order |
|---|---|
| ![Lid tilts about the front hinge and meets its supports](report/order-before.png) | ![Lid shifts when the transform order is swapped](report/order-after.png) |

### Tower hierarchy

```text
Plot
└── Palace · translate (0, 0, -13)
    ├── Wings · translate (±16.5, 0, -1.2)
    └── Tower · translate (0, 0, 2.25)
        └── Dial i · rotate Y by 90° × i, then local translation (0, 24.7, 3.52)
            ├── Rim and disk · rotate X by 90°, with a 0.03 m face offset for the disk
            ├── Tick j · rotate Z by -30° × j, then local translation to its radius
            ├── Hands · rotate Z, then local translation to each hand’s center
            └── Hub · local translation (0, 0, 0.17)
```

Moving the `drawPalace` root translation in a demo moves the entire drawn palace, including the clock details. The production collision boxes use the same palace z origin.

## Display list bonus

`CivicSquareZone::init` in [MyZone.cpp](src/MyZone.cpp) compiles the complete static scene once. `draw` calls the list if allocation succeeded. On the same Linux Mesa software renderer, CityLab’s 90-frame check measured 4.84 ms average and 16.38 ms maximum with direct draws, and 4.56 ms average and 13.79 ms maximum with the display list. Both runs submitted 83,322 vertices per frame.

## Site views

| At the gate, from visitor height | Close to the landmark |
|---|---|
| ![Main axis, plaza and palace from just inside the gate](report/gate.png) | ![Two clock faces, the tower crown and the arched facade](report/landmark.png) |

The gate, landmark, and overhead views were captured with F12 from fixed camera poses. The overhead view is cropped and labeled.

## Sources

- [Tabriz Municipality Palace, Contemporary Architecture of Iran](https://www.caoi.ir/en/projects/item/940) supplied the architectural reference and tower height. The photographs on that page were used as reference.
- [Sa’at Tower photograph by Milad Farshbaf](https://commons.wikimedia.org/wiki/File:Sa%27at_Tower_also_known_as_Tabriz_Municipality_Palace.jpg), CC BY-SA 4.0, supplied a façade reference.
- All submitted images are renders of our CityLab scene. The geometry is hand-built or drawn with the course SDK primitives and bench prop.
