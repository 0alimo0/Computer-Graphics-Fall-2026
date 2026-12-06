# team26 - Wind Farm - Phase 1

Prepared locally on 2026-11-27. This is a static C++17 scene using classic OpenGL.

## Team and assignment

- Team: `team26`
- Theme: Wind Farm / مزرعه‌ی بادی
- Assigned plot: `EN-2` (energy district, 80 x 100 m)

| Member | Name | Student ID | GitHub |
|---|---|---|---|
| 1 | Hossein Goodarzi | 40131041 | amoogoodarz |
| 2 | Mobin Kabiri | 40131037 | Mobin-Kabiri |

Hossein Goodarzi and Mobin Kabiri share the plot, the report, and the delivery. Both can explain any part of the scene.

## Plot idea

This is a compact wind-energy demonstration and service site. Five static turbines make the theme visible from the street; the tallest turbine anchors the entrance axis. A two-storey operations building and visitor centre frame the public approach, while a maintenance garage and substation occupy the service area behind them. Connected cross roads serve every turbine and support structure. A blade exhibit and tilted solar demonstrator bring the geometry down to eye level. Pale turbines, teal accents, dark roads, light paving, trees, lamps, and benches create a coherent modern appearance. The turbines are scaled for the assignment's height limit rather than representing a full-size utility wind farm.

## Plan and scale

The plot frame is `+x` to the right when viewed from the street, `+y` upwards, and `+z` towards the gate. The origin is the ground-level plot centre. `init()` obtains half-width, half-depth, and gate width from `ctx.plot()` rather than encoding fixed plot edges.

```text
                         -z / BACK
       -x                                      +x
        +---------------------------------------+
        |===== rear cross road =================|
        |   T4                          T5      |
        | |                                   | |
        |===== cross road ======================|
        |   T2                          T3      |
        |                 T1                    |
        |              landmark                 |
        |===== cross road ======================|
        | | GARAGE       ||     SUBSTATION   | |
        | |              ||  solar exhibit   | |
        |===== cross road ======================|
        | | OPERATIONS   ||     VISITORS     | |
        | | (2 floors)   || blade exhibit    | |
        |===== front cross road ================|
        |                ||                     |
        +----------------  ---------------------+
                     clear 10 m gate
                       +z / STREET

        || entrance axis; | outer service roads
        paved spurs connect every structure
```

In the standard 80 x 100 m preview, support-building roots are operations `(-22.4,0,31)`, garage `(-22.4,0,6)`, visitors `(22.4,0,31)`, and substation `(22.4,0,6)`. The centre turbine root is `(0,0,-12)`; outer turbines use `x=+/-24.8`, `z=-18 or -37`. These positions are results of layout rules, not coordinates baked into geometry.

Cross roads are 4 m wide and spaced 22 m apart, leaving grass bands only 18 m deep. A clear 20 x 20 m empty patch cannot fit between them, even on a double-width plot. Building spurs are 3 m wide; outer turbine spurs are 2 m wide. Pads connect the spurs to the doors, and turbine approaches extend 0.2 m beneath the pedestal edge to leave no grass gap. Doors are about 2.2 m high, control storeys are 3.5 m each, and all main facades face `+z`.

Grass, roads, and paving have different colours and heights (`0.01`, `0.025`, `0.035` m). Boxes are lifted by half their height; cylinders begin at their bases. Separate colliders for pads, bodies, columns, turbine bases, and benches allow visitors to approach the closed doors without an invisible porch-sized obstacle.

## Requirements and evidence

A component means one `shapes::` call or one custom shape call. Triangles inside a custom shape are faces, not separate components. No `props::` objects contribute to these counts.

| Requirement | Value in this plot | File and function |
|---|---|---|
| Full ground and connected paths | Full ground; five cross roads, two outer roads, entrance axis, four building spurs, and four outer turbine spurs | `src/MyZone.cpp`: `buildGroundLayout()`, `buildSites()`, `buildTurbineLayout()`, `drawGroundAndPaths()` |
| At least 3 main structures; 4 on a double plot | Four support structures on either width: operations, garage, visitor centre, substation | `src/Structures.h`: `drawControlBuilding()`, `drawMaintenanceGarage()`, `drawVisitorCenter()`, `drawSubstation()` |
| At least 8 components per main structure | Support structures have 62 / 31 / 29 / 76 components; each turbine has 28 including its hatch | Same four functions; `src/Turbine.h`: `drawTurbine()` |
| At least 2 floors or height above 8 m | Operations has two 3.5 m storeys; turbine hub heights are 18-24 m | `drawControlBuilding()`; `src/MyZone.cpp`: `buildTurbineLayout()` |
| Landmark at least 4 m tall and 5 components | Central turbine: 28 components, 24 m hub height, 8 m blades, approximately 32.40 m total height; on the entrance axis | `src/Turbine.h`: `drawTurbine()`; `buildTurbineLayout()` |
| Repeated translate, rotate, scale | Data-driven roots, varied furniture rotations/scales, turbine yaw/rotor angles, geometry leaf dimensions | `src/MyZone.cpp`: `applyPlacement()`, `buildFurnitureLayout()`; `src/Turbine.h`: `drawTurbine()`, `drawRotor()` |
| Non-uniform scale in at least 3 parts | Blade sections, structure boxes, roofs, solar panel, and ground patches | `src/Turbine.h`: `drawRotor()`; `src/Structures.h`: `structureBox()`, `structureRoof()`; `src/MyZone.cpp`: `drawSurface()` |
| Rotation around an axis other than y | Rotor/blades and hatch use z; solar panel and horizontal shafts use x | `src/Turbine.h`: `drawRotor()`, `drawNacelleHatch()`; `src/Mechanisms.h`: `applySolarPivot()` |
| At least 2 pivot-rotation components | One solar panel about its lower edge plus five nacelle covers about their hinges; `T(p)`, `R`, `T(-p)` marked in code | `src/Mechanisms.h`: `applySolarPivot()`, `drawSolarStation()`; `src/Turbine.h`: `drawNacelleHatch()` |
| At least 3 composite geometries reused 5 times | Trees: 10 x 3 parts; lamps: 10 x 4; benches: 6 x 8. Extra reuse: 5 turbines and 24 three-part windows | `src/Furniture.h`: `drawTree()`, `drawLamp()`, `drawBench()`; `src/MyZone.cpp`: `buildFurnitureLayout()`, `drawFurniture()`; `src/Structures.h`: `structureWindow()` |
| Two closed custom shapes, one at least 10 faces | Blade section: 28 triangles, 84 emitted vertices. Shed roof: 6 quads, 24 emitted vertices. Both used in the scene | `src/CustomGeometry.h`: `drawBladeSection()`, `drawShedRoof()` |
| Outward winding and custom-shape normal | Closed indexed meshes, counter-clockwise faces outside; one `glNormal3f(0,1,0)` before each `glBegin` | `src/CustomGeometry.h`: vertex/face arrays and both draw functions |
| At least 3 nested levels, 12 final leaves | Farm -> turbine -> rotor -> blade -> segment; 3 blades x 4 section leaves per turbine | `src/MyZone.cpp`: `drawFarm()`; `src/Turbine.h`: `drawTurbine()`, `drawRotor()` |
| Changing only the root moves children | `farmRoot_` moves all complete turbines; turbine position/yaw moves one turbine. Collider transforms share those roots | `src/MyZone.cpp`: `farmRoot_`, `drawFarm()`, `registerColliders()`, `addLocalCollider()` |
| Static scene; const draw only draws | Layout/derived dimensions/colliders prepared in `init()`; no animation override or display lists | `src/MyZone.cpp`: `WindFarmZone::init()`, `draw()`; `src/Turbine.h`: `prepareTurbine()` |
| City compatibility | C++17; SDK graphics; balanced matrices; no camera/projection/fog changes; no models or textures | All `src/` files; official `check` and `lint` below |
| Human-scale details and whole-site design | Six benches, ten lamps, ten trees, front canopies, a clear entrance fence, meadow beds, road markings, and two learning exhibits | `src/Furniture.h`; `src/MyZone.cpp`: `buildSiteDetails()`, `drawSiteDetails()`, `drawLearningExhibits()` |
| Report and understanding | Matrix calculation, order experiment, hierarchy, screenshot slots | This report |

## Geometry and counts

The blade is a tapered, bevelled eight-sided prism. Eight side patches become 16 triangles; each closed end uses 6 triangles. It therefore has 28 triangular faces and 10 underlying surface patches, satisfying the minimum either way. Four sections form a blade. Each successive section scales its width by `0.72` and thickness by `2/3`, matching the previous tapered end. Section lengths are one quarter of blade length. The mesh appears 60 times in the five turbine rotors and once in the ground-level exhibit.

The roof is a closed wedge: bottom, sloping top, front, back, left, and right. Its local footprint is `[-0.5,0.5]` in x and z, bottom y=0, and top y=0.25 at the front / 0.75 at the back. It forms the garage roof, visitor roof, and solar demonstrator. Lighting follows the assignment's single-normal convention.

Component arithmetic:

- Operations: `1 pad + 2 x 26 floor parts + 1 roof + 2 strips + 3 door parts + 3 canopy parts = 62`.
- Garage: `3 pad/body/roof + 2 x 10 door parts + 2 lamps + 6 window parts = 31`.
- Visitors: `3 pad/body/roof + 12 front-window parts + 6 side-window parts + 3 door parts + 3 canopy parts + 2 strips = 29`.
- Substation: `1 pad + 2 x 24 transformer parts + 3 gantry parts + 12 terminal parts + 3 cabinet parts + 3 rails + 6 posts = 76`.

Additional site details use the same geometry at data-driven positions. On the standard plot there are 6 five-part meadow beds, 60 three-part fence posts, and 118 individual rails. On a double-width plot the placement rules produce 32 meadow beds, 88 posts, and 174 rails. The meadow beds alternate `-8/+8` degree yaw and vary their uniform scale. The fence leaves more than the full gate width open.

## Math in code: solar panel about an edge

Code locations: `src/MyZone.cpp::drawLearningExhibits()` supplies the solar root transform; `src/Mechanisms.h::applySolarPivot()` supplies `T(p) * R * T(-p)`; `drawSolarSurface()` supplies the leaf scale and custom roof mesh. The following derivation was independently checked against emitted geometry.

Use column vectors. A point `(x,y,z)` becomes the homogeneous vector `(x,y,z,1)`. For the default and double-width layouts:

```text
q = (gateWidth/2 + 7, 1.4, 9) = (12, 1.4, 9)
p = (0, 0, 2)             lower/front edge in physical panel-local coordinates
S = S(2, 0.1, 4)
M = T(q) * T(p) * Rx(30 degrees) * T(-p) * S
```

`S` sizes the custom mesh. `T(-p)` takes the hinge to the origin; `Rx(30)` tilts the panel; `T(p)` returns the hinge; `T(q)` places the demonstrator in the plot. The pivot is defined after sizing: unit-mesh bottom-front point `(0,0,0.5)` becomes `p=(0,0,2)`.

OpenGL post-multiplies the current matrix. Code follows the product left-to-right, while a vertex experiences it right-to-left: size, shift hinge to zero, rotate, restore hinge, place in plot. The city's existing modelview remains on the left and is never reset.

With `c=cos(30 degrees)=0.866025404`, `s=sin(30 degrees)=0.5`:

```text
Rx(30) = [ 1   0   0   0 ]
         [ 0   c  -s   0 ]
         [ 0   s   c   0 ]
         [ 0   0   0   1 ]

M = [ 2      0            0            12          ]
    [ 0      0.086602540 -2             2.4        ]
    [ 0      0.05         3.464101615   9.267949192 ]
    [ 0      0            0             1          ]
```

This is a mathematical derivation; the source uses basic transform calls, without the optional `glMultMatrixf` bonus.

### Hand calculation and verification sphere

Choose vertex 5 from `custom_detail::kRoofVertices`:

```text
v                       = (0.5, 0.75, -0.5, 1)
S*v                     = (1,   0.075, -2,   1)
T(-p)*S*v               = (1,   0.075, -4,   1)
Rx(30)*T(-p)*S*v        = (1,   0.075*c + 4*s,
                                0.075*s - 4*c, 1)
                         = (1,   2.064951906, -3.426601615, 1)
T(p)*...                = (1,   2.064951906, -1.426601615, 1)
T(q)*...                = (13,  3.464951906,  7.573398385, 1)
```

The source includes a small verification sphere controlled by `kShowVertexMarker` in `src/Mechanisms.h`. Enable it, rebuild, and inspect the solar exhibit close up. In `init()`, `vertexMarker_` is obtained by applying the root transform to the independently hand-calculated local result `(1,2.064951906,-1.426601615)`. A separate emitted-geometry audit verified that this equals the transformed mesh vertex. The marker is drawn after restoring the panel matrix; applying that matrix again would transform the point twice. Restore the switch to `false` after the capture.

The implemented marker code is in `drawVertexMarker()`; `WindFarmZone::draw()` calls it with `vertexMarker_`:

```cpp
if constexpr (kShowVertexMarker) {
    glPushMatrix();
    glTranslatef(point.x, point.y, point.z);
    glColor3f(0.95f, 0.05f, 0.65f);
    citylab::shapes::sphere(0.085f, 12, 8);
    glPopMatrix();
}
```

![vertex verification](report/vertex_verification.png)

### Order-swap experiment

In `src/Mechanisms.h`, change only `kSwapSolarOrder=false` to `true`. The two branches in `applySolarPivot()` exchange the first local translation `T(p)` and `Rx(30)`, keeping the root, inverse translation, and size unchanged:

```text
Normal:  T(q) * T(p) * Rx(30) * T(-p) * S
Swapped: T(q) * Rx(30) * T(p) * T(-p) * S
       = T(q) * Rx(30) * S
```

Normally the panel rotates around its lower edge. Swapping makes the two translations cancel, so rotation occurs around the local origin. Translation and rotation generally do not commute. The same vertex now gives:

```text
S*v      = (1, 0.075, -2)
Rx*S*v   = (1, 1.064951906, -1.694550808)
T(q)*... = (13, 2.464951906, 7.305449192)
Swapped - normal = (0, -1, -0.267949193)
```

The normal hinge stays at `(12,1.4,11)`. The swapped hinge moves to `(12,0.4,10.732050808)`, losing alignment with its support. This deliberately incorrect experiment is static. Keep the same camera for both images; restore `kSwapSolarOrder=false` afterwards.

![normal order](report/order_before.png)

![swapped order](report/order_after.png)

The other pivot example is the nacelle cover: `p=(-0.6,0,0)` in the cover's local frame, fixed `Rz(35 degrees)`. Its parent frame belongs to the nacelle roof, so moving/yawing the turbine also carries the hatch and hinge.

## Coordinate tree and root-change demonstration

```text
plot frame (set by the city)
|
+-- farmRoot_: T(farm.position) * Ry(farm.yaw) * S(uniform)
    +-- turbine: T(turbine.position) * Ry(turbine.yaw)
        +-- tower leaves: local T * S where needed
        +-- nacelle: T(0,towerHeight,0)
        |   +-- casing, band, vents, shaft
        |   +-- hatch frame: T(0,0.75,-0.8)
        |       +-- cover: T(p)*Rz(35)*T(-p)*S(1.2,0.08,1.4)
        +-- rotor: T(0,towerHeight,2.7) * Rz(rotorAngle)
            +-- blade: Rz(0/120/240) * T(0,0.55,0)
                +-- segment: T(segment.position) * S(segment.size)
                    +-- drawBladeSection()

3 blades x 4 segments = 12 final leaves per rotor

Mleaf = Tfarm * Ryfarm * Suniform
      * Tturbine * Ryturbine
      * Trotor * Rzrotor
      * Rzblade * Tblade
      * Tsegment * Ssegment
```

Non-uniform scale is confined to leaves; a non-uniform parent would distort rotated children. `Placement` exposes only one uniform scale scalar.

For the live demonstration, make a small change to `farmRoot_.position` or `farmRoot_.yaw` in `src/MyZone.cpp`: all five complete turbines and their colliders move together. To move one turbine, change its root data in `buildTurbineLayout()`. Rebuild and check bounds. Fixed roads are not children of the turbine group. Restore the original root afterwards.

## Validation and limitations

The official `check team26` on plot EN-2 returns **PASS**, with **zero FAIL rows** and **zero check warnings**. It measures 46,620 vertices of 100,000 and 30 colliders. On this computer `draw()` averaged 2.23 ms and peaked at 9.99 ms. Lint reports no rule errors. The team folder stays under the 15 MB limit.

| Verification | Standard 80 x 100 m | Double 160 x 100 m |
|---|---:|---:|
| Emitted vertices, normal scene | 46,620 | 75,996 |
| Emitted vertices with verification marker | 47,196 | 76,572 |
| Colliders | 30 | 30 |
| Maximum emitted height | 32.399483 m | 32.399483 m |
| Out-of-plot vertices | 0 | 0 |
| Full 10 m gate corridor | Clear | Clear |

The double-width figures come from an independent audit that ran the same initialization/draw functions with a 160 m plot, without changing the shared city registry. That audit checked emitted vertices, begin/end and matrix-stack balance, and static repeated drawing after a time update. The hierarchy had 12 blade-section leaves per turbine; maximum nested stack depth was 7. Moving/turning a turbine or farm root moved every descendant with numerical error below 0.00002 m. Independent scalar calculations also matched the solar vertex and swapped-order result. Both experiment switches are `false` in the normal deliverable.

The zone is registered as team26 on plot EN-2. Automatic checks test runtime and compatibility; component counts, custom faces, hierarchy, and meaningful design need the evidence in this report too.

All authored source stays inside this team folder. Original engine/SDK source files are unchanged. No bonus is claimed: no display lists, custom `glMultMatrixf`, recursive plants, or hand-computed surfaces of revolution.

## Required presentation screenshots

Use `F12` and place PNG/JPG copies in `report/`. The host normally saves captures under the repository's `screenshots/`. Keep the complete team folder below 15 MB, resizing report images if needed. Automatic checker captures support verification; these six report slots remain for the students' selected F12 images.

![gate view](report/gate_view.png)

![top view](report/top_view.png)

![landmark close-up](report/landmark_closeup.png)

The other three slots are vertex verification and normal/swapped order above.

## Running and submission

Run from the repository root containing `tools/citylab.py`. On this Windows installation, `py -3` selects installed Python instead of the Microsoft Store alias:

```powershell
py -3 tools\citylab.py run team26
py -3 tools\citylab.py check team26
py -3 tools\citylab.py lint team26
```

There are no team-specific runtime keys or animation controls. Host controls include `F9` for camera mode, `F11` for collision, `F12` for screenshots, and `F3` for statistics. Marker and order experiments are compile-time switches.

After completing student fields/screenshots, restoring experiment switches, and confirming the team ID, use the requested official submission command:

```powershell
py -3 tools\citylab.py pack team26 --phase 1
```

Linux/macOS equivalent:

```bash
python3 tools/citylab.py pack team26 --phase 1
```

It writes `dist/CG_PROJ_P1_team26.zip` and records the Git commit of this folder. Run it after the member records are filled in.

## Sources

- Assignment: phase 1 document, CityLab: Build the Plot.
- [CityLab repository](https://github.com/MajidNami/Computer-Graphics-Fall-2026): SDK geometry helpers, zone interface, original template, city application, and verification tools.
- Geometry, layout, custom blade and roof meshes, and explanations were prepared for this project. No downloaded models, external textures, or external graphics library are used.
