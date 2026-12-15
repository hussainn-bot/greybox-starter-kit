#pragma once
// WORLD (written by Claude, after Astra was cut off). Astra's headers place
// the knight, the camp and the giant but nothing they stand on. This file adds
// the plateau and its cliff, the fog sea, the cloud ceiling, the far range and
// the birds. Every pose is computed from the frame number, never carried.
constexpr double fogY = floorY + 90;     // top of the fog sea (flat pale slab)
constexpr double cloudY = floorY + 700;  // cloud base (flat slab seen from below)
constexpr double backZ = 3000;           // the plateau runs inland this far

// The cliff edge seen from above, left to right (x must keep increasing).
// The notch left of the knight is the cleft; beyond it the shelf where the
// giant's left hand lands in shot 11. On the right, the promontory 260 m
// along the cliff (Astra's planned camera spot), and a second promontory
// 1.25 km along that carries the final shot-11 camera.
struct Rim { double x, z; };
constexpr Rim rim[] = {
    {-3000,-70},{-700,-40},{-268,-26},{-252,-150},{-215,-172},{-100,-165},
    {-45,-30},{-30,edgeZ},{30,edgeZ},{70,-9},{150,-20},{226,-24},
    {238,-74},{260,-90},{284,-80},{296,-26},{420,-34},
    {1170,-58},{1185,-250},{1290,-262},{1330,-66},{3000,-90}};
constexpr int rims = sizeof(rim)/sizeof(rim[0]);

C groundShade(double dark) { return tint(0x7d877c, 0x2a3138, dark); }

// One quad strip per rim segment, split along z where Astra's shadow front is.
void plateau(Scene& s, const Action& a) {
    s.group = GROUND;
    for (int i=0;i+1<rims;i++) {
        Rim p=rim[i], q=rim[i+1];
        auto strip=[&](double z0, double z1, C c) {
            double a0=max(z0,p.z), a1=max(z0,q.z);
            if (z1<=a0 && z1<=a1) return;
            s.quad({p.x,0,a0},{q.x,0,a1},{q.x,0,max(z1,a1)},{p.x,0,max(z1,a0)},c);
        };
        if (a.f>=468 && a.f<504) {
            double front=mix(-5.,5.,(a.f-470)/23.);
            strip(-1e4, front-.7, groundShade(1));
            for (int k=0;k<4;k++) {
                double z0=front-.7+.35*k;
                strip(z0, z0+.35, groundShade(a.shadowAt(z0+.175)));
            }
            strip(front+.7, backZ, groundShade(0));
        } else {
            strip(-1e4, backZ, groundShade(p.x<200 ? a.dark*.6 : a.dark*.3));
        }
    }
    // Weathered rocks around the camp so the plateau reads as ground.
    for (int i=0;i<26;i++) {
        double x=(rnd(i+500)-.5)*40, z=edgeZ+1+rnd(i+530)*30;
        if (abs(x)<2.5 && z<3) continue;
        if (abs(x-fire.x)<1.6 && abs(z-fire.z)<1.6) continue;
        double r=.2+.6*rnd(i+560);
        s.ball({}, {x,r*.3,z}, {r*1.3,r*.7,r}, tint(0x6c7470,0x22282e,a.dark*.8), ry(i), 7);
    }
}

// Rock face falls straight down from each rim point (never seen from above).
void cliff(Scene& s) {
    s.group = SET;
    for (int i=0;i+1<rims;i++) {
        Rim p=rim[i], q=rim[i+1];
        C c = i%2 ? 0x56616b : 0x4d5862;
        s.quad({p.x,0,p.z},{q.x,0,q.z},{q.x,floorY,q.z-45},{p.x,floorY,p.z-45},c);
    }
}

// Flat pale top of the fog sea. The renderer can't do volumes.
void fogSea(Scene& s) {
    s.group = BACKDROP;
    s.quad({-20000,fogY,4000},{20000,fogY,4000},{20000,fogY,-20000},{-20000,fogY,-20000},flat(0xd9dfe4));
}

// The cloud ceiling covers the whole sky. Around the giant's first position it
// is cut into 100 m tiles so a gap can open around the face in shot 7.
// gap = radius of the opening around the line from the lookout to the face.
void cloudLayer(Scene& s, V face, double gap, C tone=0xbcc3ca) {
    s.group = 12;
    const C k = flat(tone);
    const double X0=-300, X1=1500, Z0=-4600, Z1=-2200, far=60000, tile=100;
    auto slab=[&](double x0,double z0,double x1,double z1){
        s.quad({x0,cloudY,z0},{x1,cloudY,z0},{x1,cloudY,z1},{x0,cloudY,z1},k);
    };
    slab(-far,-far,X0,far); slab(X1,-far,far,far);
    slab(X0,Z1,X1,far); slab(X0,-far,X1,Z0);
    V eye{2.5,1.6,-2.8};
    // Where the line of sight to the face pierces the cloud base.
    V pierce = eye + (face-eye)*((cloudY-eye.y)/(face.y-eye.y));
    V a{pierce.x,0,pierce.z}, b{face.x,0,face.z};
    for (double x0=X0;x0<X1;x0+=tile) for (double z0=Z0;z0<Z1;z0+=tile) {
        if (gap>0) {
            V p{x0+tile/2,0,z0+tile/2};
            double u=sat((p-a).dot(b-a)/max(1.,(b-a).dot(b-a)));
            if ((p-mix(a,b,u)).len()<gap) continue;
        }
        slab(x0,z0,x0+tile,z0+tile);
    }
}

// A rough peak: irregular ring of facets around a summit.
void peakMass(Scene& s, V base, double h, double w, C c, unsigned seed) {
    V top=base+V{(rnd(seed)-.5)*w*.3,h,(rnd(seed+1)-.5)*w*.3};
    const int n=7;
    V prev{};
    for (int k=0;k<=n;k++) {
        double b=2*pi*k/n+rnd(seed+3);
        double r=w*(.75+.45*rnd(seed+10+k%n));
        V foot=base+V{cos(b)*r,0,sin(b)*r};
        V shoulder=mix(top,foot,.45)+V{0,-h*.05*rnd(seed+20+k%n),0};
        if (k) {
            s.tri(top,prev+(top-prev)*.55,shoulder,c);
            s.quad(prev+(top-prev)*.55,prev,foot,shoulder,c);
        }
        prev=foot;
    }
}
void cone(Scene& s, V root, double h, C c) {
    for (int k=0;k<4;k++) {
        double b=k*pi/2, e=(k+1)*pi/2, r=h*.22;
        s.tri(root+V{cos(b)*r,0,sin(b)*r}, root+V{cos(e)*r,0,sin(e)*r}, root+Y*h, c);
    }
}

// The far side of the valley: the mountainside the giant lies against,
// foothills with pines for scale, and a ring of higher peaks behind.
void farRange(Scene& s) {
    s.group = SET;
    V home = view(bearing,0)*4000 + Y*floorY;
    Basis b = ry(-bearing);             // same axes as the giant
    auto at=[&](double x,double y,double z){ return home + b*V{x,y,z}; };
    // The mountainside directly behind the crouched giant.
    peakMass(s, at(0,0,-1050), 470, 900, 0x52606c, 7);
    peakMass(s, at(-760,0,-800), 380, 520, 0x4b5966, 8);
    peakMass(s, at(820,0,-850), 400, 560, 0x56636e, 9);
    // Lower spurs either side, down to the fog.
    for (int i=0;i<10;i++) {
        double x=(i<5 ? -1 : 1)*(950+520*(i%5)) + (rnd(i+40)-.5)*260;
        peakMass(s, at(x,0,-250-300*rnd(i+41)), 220+330*rnd(i+42), 300+300*rnd(i+43), i%2?0x4f5c68:0x56626d, 60+i);
    }
    // Broader peaks further back, kept lower than the 900 m giant (round 3).
    for (int i=0;i<12;i++) {
        double yaw=-1.2+2.5*i/11+(rnd(i+89)-.5)*.12, d=6200+2400*rnd(i+90);
        V base=view(yaw,0)*d+Y*floorY;
        peakMass(s, base, 560+300*rnd(i+91), 1200+700*rnd(i+92), i%2?0x5c6874:0x66717c, 120+i);
    }
    // A low forested ridge in front of the sleeping giant. It hides the legs and
    // hands of the crouch, so only the shoulders, head and back read, as a mountain.
    for (int i=-11;i<11;i++) {
        double x0=i*100., x1=x0+100;
        auto crest=[&](double x){ int k=int(floor(x/100+.5)); return 285+45*rnd(k+300); };
        V f0=at(x0,fogY-floorY-30,580), f1=at(x1,fogY-floorY-30,580);
        V c0=at(x0,crest(x0),440), c1=at(x1,crest(x1),440);
        V b0=at(x0,0,300), b1=at(x1,0,300);
        s.quad(f0,f1,c1,c0,0x4a5863);
        s.quad(c0,c1,b1,b0,0x55636d);
        for (int k=0;k<4;k++) {
            double u=(k+rnd(i*4+k+320))/4, x=mix(x0,x1,u);
            cone(s, at(x,mix(crest(x0),crest(x1),u)-4,440+(rnd(i*4+k+330)-.5)*50), 15+10*rnd(i*4+k+340), 0x26393f);
        }
    }
    // Pine tops (15 to 25 m) standing out of the fog either side of the giant.
    for (int i=0;i<260;i++) {
        double x=(rnd(i+700)-.5)*2600, z=-150-400*rnd(i+701);
        if (abs(x)<360) continue;   // keep the giant's own outline clean
        cone(s, at(x,fogY-floorY-6,z), 15+10*rnd(i+703), 0x26393f);
    }
}

// Birds: two dark triangles each, wings beating from the clock.
void bird(Scene& s, V p, V dir, double span, double beat) {
    V side=dir.cross(Y).unit()*(span*.5), up=Y*(span*.32*sin(beat));
    V tail=p-dir*(span*.18), nose=p+dir*(span*.22);
    s.tri(tail,nose,p+side+up,flat(0x181d22));
    s.tri(tail,nose,p-side+up,flat(0x181d22));
}
// Shot 4 onward: the flock bursts off both shoulder ridges and fans out.
void flock(Scene& s, const Action& a) {
    if (a.f<138 || a.f>=324) return;
    s.group = CROWD;
    for (int i=0;i<320;i++) {
        int side = i&1 ? 1 : -1;
        int launch = 140+int(16*rnd(i*3+1));
        if (a.f<launch) continue;
        Action then(launch);
        Frame q = Pose(then).shoulder(side,then);
        double x=(rnd(i*3+2)-.5)*120;
        V start=q({x,104-.27*abs(x)+12,-6+60*rnd(i*5+3)});
        double t=(a.f-launch)/24.;
        V out=a.giant.b*V{side*(.35+.9*rnd(i+11)),0,.5+.8*rnd(i+12)};
        double speed=14+10*rnd(i+13), climb=9+9*rnd(i+14);
        V p=start+out.unit()*(speed*t)+Y*(climb*t-1.2*t*t);
        bird(s,p,out.unit(),3.4,2*pi*(4.5*t+rnd(i+15)));
    }
}
// Shot 7: a stream of birds crosses beneath the chin.
void chinFlock(Scene& s, const Action& a, Frame face) {
    if (a.f<324 || a.f>=384) return;
    s.group = CROWD;
    double t=(a.f-324)/24.;
    Basis b=a.giant.b;
    for (int i=0;i<150;i++) {
        double x=-330+420*rnd(i+900)+42*t;
        V p=face.o+b*V{x,-72-34*rnd(i+901)+3*sin(t*3+i),115+50*rnd(i+902)};
        bird(s,p,b*X,3.4,2*pi*(4*t+rnd(i+903)));
    }
}

// The mountain the giant wears. Rough rock cones grow out of its back:
// crouched (chest pitched forward) they point at the sky and read as the
// summit and its spurs; standing, they point backwards like a stone spine;
// bent over the cliff in shot 11 they point up again. Pines stand on them.
// A cap of loose boulders hides the crown of its bowed head until it rises:
// the boulders let go one after another early in shot 6 and drop into the fog.
void spire(Scene& s, Frame f, V centre, double rx_, double ry_, V apex, C c, unsigned seed, int pines) {
    const int n=9;
    V ring[n+1];
    for (int k=0;k<=n;k++) {
        double b=2*pi*k/n, r=.8+.35*rnd(seed+k%n);
        ring[k]=centre+V{cos(b)*rx_*r,sin(b)*ry_*r,0};
    }
    V tip=apex;
    for (int k=0;k<n;k++) {
        V mid=mix(mix(ring[k],ring[k+1],.5),tip,.5)+V{0,0,(rnd(seed+30+k)-.5)*40};
        s.tri(f(ring[k]),f(ring[k+1]),f(mid),c);
        s.tri(f(ring[k]),f(mid),f(tip),c);
        s.tri(f(mid),f(ring[k+1]),f(tip),c);
    }
    for (int i=0;i<pines;i++) {
        int k=int(n*rnd(seed+60+i))%n;
        double u=.1+.5*rnd(seed+90+i);
        V p=mix(mix(ring[k],ring[k+1],rnd(seed+120+i)),tip,u);
        pine(s,{f(p),f.b*rx(-pi/2)},15+10*rnd(seed+150+i),.2*(rnd(seed+180+i)-.5));
    }
}
void mountainBack(Scene& s, const Action& a, const Pose& p) {
    s.group = SECOND;
    // Main summit behind the shoulders and two lower spurs on the shoulder blades.
    spire(s,p.chest,{0,250,-70},210,250,{10,300,-370},0x5d6c75,11,28);
    spire(s,p.chest,{-150,170,-60},140,170,{-190,170,-260},0x56666f,12,16);
    spire(s,p.chest,{150,180,-60},140,170,{185,200,-250},0x5a6a73,13,16);
    // First light on the summit (Astra's dawn ramp on the shoulder ridges, reused).
    C dawn=tint(0x7d8a90,0xe9c28c,ramp(a.f,5,68)*(1-a.unfold));
    spire(s,p.chest,{10,298,-330},48,48,{10,300,-372},dawn,14,0);
}
void crownRubble(Scene& s, const Action& a) {
    s.group = SECOND;
    for (int i=0;i<9;i++) {
        int release=246+3*i+int(4*rnd(i+1400));
        int f=min(a.f,release);
        Action then(f);
        Frame head=Pose(then).face;
        V local{(rnd(i+1401)-.5)*150,95+40*rnd(i+1402),(rnd(i+1403)-.5)*130};
        V p=head(local);
        double t=max(0,a.f-release)/24.;
        p=p+then.giant.b*V{local.x*.3,0,25}*t+Y*(-30*t*t);
        if (p.y<fogY-80) continue;
        double r=55+40*rnd(i+1404);
        s.ball({p,head.b},{},{r,r*.75,r*.9},i%2?0x66757d:0x5b6a72,rx(t*.9+i)*rz(t*.6),6);
        if (a.f<release)
            for (int k=0;k<3;k++)
                pine(s,{p+Y*(r*.6)+V{(k-1)*r*.4,0,(rnd(i*3+k)-.5)*r*.5}},16+8*rnd(i+k+1450),0);
    }
}

// SHOT 11 ONLY: a scale-breaking marker. From 1.2 km a true 1 m fire is under
// one pixel, so an exaggerated orange spike (13 m) stands on the fire and a dark
// 4.5 m post stands where the knight is. Not true scale; for the video model only.
void campMarker(Scene& s) {
    s.group = FX;
    s.tube(fire, fire+Y*13, 3.4, 0, flat(0xff6a10), 8);
    s.tube(fire+Y*.2, fire+Y*5, 3.6, 1.4, flat(0xffa424), 8);
    s.group = LEAD;
    s.box({}, {-1.4,3,-3.2}, {1.6,6,1.6}, flat(0x14191e));
}

// SHOT 7 ONLY (round 3): two soft cloud banks hanging 500 m in front of the
// face, on the line of sight from the lookout. They start overlapped across the
// face and slide apart left and right, fully out of frame by frame 344. They
// never touch the head. Clouds everywhere else are left to the video model.
void partingClouds(Scene& s, const Action& a, V face) {
    if (a.f<324 || a.f>=345) return;
    s.group = 12;
    V eye{2.5,1.6,-2.8};
    V d=(eye-face).unit(), right=d.cross(Y).unit(), up=right.cross(d).unit()*-1;
    if (up.y<0) up=up*-1;
    V c=face+d*500;
    double open=smooth(324,344,a.f);
    for (int side:{-1,1}) for (int k=0;k<4;k++) {
        double lat=side*(70+90*k*.5+330*open);
        V p=c+right*lat+up*((rnd(k+side*7+40)-.5)*90-20)+d*(k*12.);
        double w=95+30*rnd(k+side*7+41);
        s.ball({}, p, {w,w*.62,40}, flat(k&1?0xd9dde1:0xcfd4d9), {}, 12);
    }
}
