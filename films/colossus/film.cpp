#include "film.hpp"
// COLOSSUS grey box. Astra's three headers hold the action; world.hpp (Claude)
// holds the ground, fog, shot-7 clouds, range and birds; this file holds the cameras.
// Every shot reads the absolute frame, so Astra's timings line up with the cuts:
//   01 0  02 72  03 108  04 138  05 180  06 240  07 324  08 384  09 426  10 468  11 504
#include "stage.hpp"
#include "giant.hpp"
#include "camp.hpp"
#include "world.hpp"

namespace {
const V lookoutCam{2.5,1.6,-2.8};       // 2 m back from the edge, on the knight's right

V aim(V cam, double yaw, double pitch) { return cam + view(yaw,pitch)*100; }
V face(int f, V local) { Action a(f); return Pose(a).face(local); }
V shoulderTop(int f, int side) { Action a(f); return Pose(a).shoulder(side,a)({0,95,20}); }

// Everything in the world for this frame. Clouds only in shot 7 (parting banks).
void world(Scene& s, Beat& t, const Action& a) {
    s.high={96,116,146}; s.low={226,214,196};
    s.sun={-.45,.42,.80};
    s.farFog=16000;
    fogSea(s);
    plateau(s,a);
    cliff(s);
    farRange(s);
    // Round 3: no cloud ceiling anywhere (the video model adds the clouds).
    banner(s,a);
    watchFire(s,a);
    gravel(s,a);
    if (s.empty) return;
    Pose p(a);
    colossus(s,a,p);
    if (t.shot!=10) mountainBack(s,a,p);   // hidden in shot 11 so the bowed head reads
    if (t.shot==6) partingClouds(s,a,p.face.o);
    crownRubble(s,a);
    knight(s,a);
    flock(s,a);
    chinFlock(s,a,p.face);
    (void)t;
}

// 01  Wide. 12 m behind him, 28 mm, slow 2 m push.
void s01(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    V cam{1.1,1.6,12-2*smooth(0,1,t.u)};
    s.camera(cam, aim(cam,.035,.012), 28);
}
// 02  Boots. 60 cm away, 12 cm high, 85 mm, locked.
void s02(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    s.camera({1.12,.12,-.12}, {.16,.075,-.13}, 85);
}
// 03  Head. 1.5 m to his right, 1.65 m high, 75 mm, pans a little with the helm.
void s03(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    Frame h=helmFrame(a);
    V gaze=h.b*V{0,0,-1};
    s.camera({1.25,1.65,-.85}, h.o+gaze*.12, 75);
}
// 04  Lookout, 800 mm, locked on the right shoulder ridge.
void s04(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    s.camera(lookoutCam, shoulderTop(138,1), 800);
}
// 05  Lookout, 200 mm, slow tilt up as the shoulder rises.
void s05(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    V target=shoulderTop(180,1)+Y*(170*smooth(0,1,t.u));
    s.camera(lookoutCam, target, 200);
}
// 06  8 m behind him past his shoulder, 65 mm, tilts up with the giant.
void s06(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    V cam{.85,1.5,8};
    s.camera(cam, aim(cam,.06,mix(-.045,.045,smooth(.25,1,t.u))), 65);
}
// 07  Lookout, 500 mm, locked on the face.
void s07(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    s.camera(lookoutCam, face(354,{0,-30,40}), 500);
}
// 08  2 m to his right, 90 cm high, 50 mm, 40 cm slide.
void s08(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    double z=mix(-.95,-.55,smooth(0,1,t.u));
    s.camera({2.2,.9,z}, {0,1.25,-.15}, 50);
}
// 09  15 m behind, 35 mm, locked. Giant halfway across.
void s09(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    V cam{.6,1.6,15};
    s.camera(cam, aim(cam,.05,.095), 35);
}
// 10  4 m behind and to his left, 1.2 m high, 24 mm, tilts up.
void s10(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    V cam{-.9,1.2,3.9};
    s.camera(cam, aim(cam,mix(.09,.145,smooth(0,1,t.u)),mix(.16,.94,smooth(0,1,t.u))), 24);
}
// 11  A promontory 1.25 km along the cliff, 24 mm, locked. Hold, then black.
void s11(Scene& s, Beat& t) {
    Action a(t.frame); world(s,t,a);
    // Departure from the shot list: 260 m is inside the giant's reach, so the
    // camera stands on a second promontory 1.19 km along the cliff, 6 m above
    // the plateau, 4 m back from its western lip, looking back along the cliff line at 24 mm for a near profile.
    // The giant's back cones are hidden here so the bowed head reads alone.
    campMarker(s);
    V cam{1189,6,-235};
    s.camera(cam, {0,85,-235}, 24);
    // Fade to black over the last 12 frames: the haze colour goes to black
    // and the haze distance collapses, so every surface sinks into it.
    double fade=sat((t.frame-587)/12.);
    if (fade>0) {
        s.low=s.low*(1-fade); s.high=s.high*(1-fade);
        s.farFog=16000*pow(1e-6,fade);
    }
}

} // namespace

const Film film{24,{
    {"01 Wide - knight, fire, banner, mountain",72,s01},
    {"02 Boots - stones jump",36,s02},
    {"03 Head - looks down then across",30,s03},
    {"04 800mm - birds burst off the ridge",42,s04},
    {"05 200mm - the ridge lifts into a shoulder",60,s05},
    {"06 Over shoulder - the giant stands",84,s06},
    {"07 500mm - the face finds him",60,s07},
    {"08 Side - he draws his sword",42,s08},
    {"09 Behind - the giant halfway across",42,s09},
    {"10 Low behind - chest fills, shadow lands",36,s10},
    {"11 Promontory - bent over the cliff, hold",96,s11}}};
