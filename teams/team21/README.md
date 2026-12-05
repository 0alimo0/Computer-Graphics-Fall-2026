# Team 21 · Tabriz Municipality Palace and Sa’at Tower

| Member | Student ID | GitHub |
|---|---|---|
| Amirreza Daneshvar | 40231017 | AmirrezaDaneshvar |
| Amin Rezaeeyan | 40231023 | AminRezaeeyan |

## Phase 1 · Build the Plot

On CityLab plot **SV-3** (`city-hall`, 80 × 100 m), the tram boulevard opens onto a paved civic square. The main axis leads to Tabriz Municipality Palace, whose straight wings turn at distinct corners to frame the forecourt. The roof silhouettes break at low connecting sections, with raised sheet-metal seams, ridge caps, and rooftop vents. Four clock faces under curved brows, a tall arched window gallery, corner urns, a balustrade, and an octagonal lantern identify the landmark. The smaller museum pavilion and citizen services office frame the entry, and the outdoor display, two-tier fountain, bronze sundial, mature trees, and paved seating bays give visitors places to stop. Visitors explore the grounds and approach each building from outside.

```sh
python3 tools/citylab.py run team21
python3 tools/citylab.py lint team21
python3 tools/citylab.py check team21
python3 tools/citylab.py pack team21 --phase 1
```

All geometry is static and the clocks show 10:10. The optional night presentation switches on automatically with the city clock. Three plot-local floods and an overhead fill use one warm-white tint on the tower, palace wings, and grounds. The pavilion eaves, clock details, bollards, and path lamp lenses use that same tint. Soft ground pools show where the path fixtures and fountain lights reach the paving. The night presentation uses classic OpenGL and stays within CityLab’s four team-light slots.

![Labeled site plan from directly above](report/site.png)

## Phase 1 requirements

| Requirement | What the plot demonstrates | Code |
|---|---|---|
| Ground and paths | Full ground plane, a gate axis to the palace, a transverse walk to both pavilions, a garden loop, 14 planted beds, 12 mature trees, six cypresses, two paved seating bays, two octagonal flower islands, a sundial, ten bollards, and railings clear of the main gate. | `drawSquare` in [MyZone.cpp](src/MyZone.cpp) and `drawSquareGarden` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Main structures | Three buildings with more than eight drawn parts each. The three-storey palace wings frame the forecourt with an angular turn on each side. The tower roof reaches 34.95 m above grade, and the larger three-stripe flagpole reaches 39.60 m within the 40 m height limit. | `drawPalace` in [Palace.cpp](src/Palace.cpp) and `pavilion` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Landmark | The tower has a tiered shaft, a four-window gallery on each side, four clock faces with Roman numerals, 60 minute marks, and custom hands, and a roof lantern with a three-stripe flag. It is visible from the boulevard at an angle and directly ahead as visitors pass under the city’s sign. | `tower` and `clockFace` in [Palace.cpp](src/Palace.cpp) |
| Basic transforms | Translation and rotation place openings and lights. Wall, trim, and post boxes use nonuniform scaling. The display lid and clock disks rotate about x. | `box` in [Geometry.h](src/Geometry.h), `opening` and `clockFace` in [Palace.cpp](src/Palace.cpp), and `outdoorDisplay` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Off-center pivots | The display lid tilts 30° at its front hinge. A services door leaf swings 35° about its side hinge. Each pivot has explicit `T(p)`, `R`, and `T(−p)` calls. | `outdoorDisplay` and `serviceDoor` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Geometry reuse | 126 arched window assemblies, 10 pilasters, and 6 custom lamps. Loops place them with different positions, orientations, and scales where appropriate. | `wing` and `tower` in [Palace.cpp](src/Palace.cpp), and `drawSquareGarden` in [SquareGarden.cpp](src/SquareGarden.cpp) |
| Hand-built meshes | Each closed clock brow has 66 quads. The window trim enters the wall and uses only its exposed faces. The museum lid has six closed faces. The wing shells follow six cross-sections, and the lantern roof has an eight-sided curved profile. All are used in the scene. | `archCap` and `lanternRoof` in [Palace.cpp](src/Palace.cpp), and `museumLid` in [CivicBuildings.cpp](src/CivicBuildings.cpp) |
| Hierarchy | The palace, tower, and dial frames each inherit the preceding transform. Each of the four dials has 12 Roman numerals, 60 independently oriented minute marks, two hands, and a hub. | `drawPalace`, `tower`, and `clockFace` in [Palace.cpp](src/Palace.cpp) |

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
    ├── Wings · paired cross-sections in palace coordinates
    │   └── Window bays and pilasters · placed and turned along each facade segment
    └── Tower · translate (0, 0, 2.25)
        └── Dial i · rotate Y by 90° × i, then local translations to the face and dial at (0, 27.1, 3.615)
            ├── Rim and disk · rotate X by 90°, with a 0.03 m face offset for the disk
            ├── Numeral i · upright at (1.19 sin(30° × i), 1.19 cos(30° × i))
            ├── Minute mark j · radial stroke oriented at 6° × j
            ├── Hands · rotate Z about the dial center
            └── Hub · local translation (0, 0, 0.17)
```

Moving the `drawPalace` root translation in a demo moves the entire drawn palace, including the clock details. The production collision boxes follow the angled wing sections and use the same palace z origin.

## Display list bonus

`CivicSquareZone::init` in [MyZone.cpp](src/MyZone.cpp) compiles the day and night variants once. `draw` calls the matching display list when allocation succeeds. On the local Mesa software renderer, CityLab’s 90-frame check measured 6.64 ms average and 15.91 ms maximum with direct draws, and 6.14 ms average and 13.46 ms maximum with the display lists. Both captures reported 36,303 daytime triangle corners with back-face culling. The geometry check before enabling culling counted 87,510 by day. Night replaces 12 daytime shadow discs with 18 light pools, adding 288 triangle corners.

## Site views

| At the gate, from visitor height | Close to the landmark |
|---|---|
| ![Main axis, plaza and palace from just inside the gate](report/gate.png) | ![Two clock faces, the tower crown and the arched facade](report/landmark.png) |

| Civic square at night | Clock tower crown at night |
|---|---|
| ![Matching warm-white lighting on the tower and palace wings](report/night.png) | ![Illuminated clock brow, arched window gallery, and roof lantern](report/crown.png) |

The [oblique aerial view](report/wings.png) shows the roof seams and the turn in each wing. The [dial close-up](report/dial.png) shows the Roman numerals and carved surround. The [courtyard day view](report/yard.png) shows the sundial and flower islands. The [courtyard night view](report/courtyard.png) shows the illuminated route through the square. These site views use CityLab’s scripted PNG capture from fixed camera poses. The overhead view is cropped and labeled.

## Sources

- [Tabriz Municipality Palace, Contemporary Architecture of Iran](https://www.caoi.ir/en/projects/item/940) supplied the architectural reference and historical tower height. Its site plan helped establish the wing layout. The team’s overhead photo informed the planting and flag proportions.
- [Sa’at Tower photograph by Milad Farshbaf](https://commons.wikimedia.org/wiki/File:Sa%27at_Tower_also_known_as_Tabriz_Municipality_Palace.jpg), CC BY-SA 4.0, supplied a façade reference.
- The team supplied a separate nighttime reference photograph marked “hatif azimi ©”. It informed the tower crown and the placement of facade lighting.
- All submitted images are renders of our CityLab scene. The geometry is hand-built or drawn with the course SDK primitives and bench prop.
