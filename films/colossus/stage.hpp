#pragma once
// COLOSSUS. Y = 0 is the cliff top. The valley floor is at -300.
// The knight faces -Z. All side angles stay on his right.
constexpr double floorY = -300, edgeZ = -4.8, bearing = .146;
constexpr V fire{-1.43,0,.97}, standard{-1.58,0,-3.78};
constexpr V lookout{2.5,1.6,edgeZ+2};
constexpr C flat(C c) { return 0x1000000u | c; }
C tint(C a, C b, double u) {
    V v=mix(rgb(a),rgb(b),sat(u));
    return (C(v.x+.5)<<16)|(C(v.y+.5)<<8)|C(v.z+.5);
}
V view(double yaw, double tilt) {
    return {sin(yaw)*cos(tilt),sin(tilt),-cos(yaw)*cos(tilt)};
}
double wave(double x) {return sin(2*pi*x);}
double rnd(int i) {return noise(unsigned(i)*12347u+93u);}
double ramp(int f,int first,int last) {return smooth(first,last,f);}

struct Action {
    int f;
    double t; // Only wind, flying debris and wing beats use elapsed time.
    double rise, unfold, step, bow, reach, dark, gust;
    Frame giant; // local +Z points at the knight
    explicit Action(int frame) : f(frame), t(min(f,581)/24.) {
        rise=ramp(f,180,252);
        unfold=ramp(f,239,318);
        step=ramp(f,426,461);
        bow=ramp(f,504,576);
        reach=ramp(f,511,565);
        dark=f>=504 ? .78 : ramp(f,479,491);
        gust=f>=504 ? .42 : f>=468 ? .75 : f>=426 ? ramp(f,429,440) : .04;
        // Each cut splices out travel. Distances are measured to the stance.
        double d=f<426 ? 4000 : f<468 ? mix(2040,1960,step) : f<504 ? 400 : 340;
        giant={view(bearing,0)*d + Y*floorY, ry(-bearing)};
    }
    double shadowAt(double z) const {
        if(f<468||f>=504) return dark;
        return 1-smooth(-.7,.7,z-mix(-5.,5.,(f-470)/23.));
    }
};

// Irregular octagonal cross sections with a bevel on top and bottom.
// Dimensions are full widths, heights and depths, never radii.
void block(Scene& s, Frame frame, V p, V size, C c, Basis r={}, double taper=.90) {
    Frame b=frame.at(p,r);
    auto ring=[&](int i,double y,double w) {
        double a=(i+.5)*pi/4;
        return b(V{.541196*w*sin(a),y,.541196*w*cos(a)}.times(size));
    };
    for(int i=0;i<8;i++) {
        V a=ring(i,-.5,.75),d=ring(i,-.30,1),g=ring(i,.28,taper),j=ring(i,.50,.73*taper);
        V b0=ring(i+1,-.5,.75),e=ring(i+1,-.30,1),h=ring(i+1,.28,taper),k=ring(i+1,.50,.73*taper);
        s.tri(a,b0,b({0,-.5*size.y,0}),c);
        s.quad(a,d,e,b0,c); s.quad(d,g,h,e,c); s.quad(g,j,k,h,c);
        s.tri(j,b({0,.5*size.y,0}),k,c);
    }
}
void pine(Scene& s,Frame p,double h,double lean,C c=0x233e49) {
    Frame b=p.at({},rz(lean));
    s.beam(b,O,Y*(h*.60),h*.022,h*.013,0x504944,5);
    for(int i=0;i<3;i++)
        s.beam(b,Y*(h*(.14+.20*i)),Y*(h*(.64+.18*i)),h*(.17-.031*i),0,c,6);
}
void oval(Scene& s,V p,double w,double d,C c) {
    for(int i=0;i<14;i++) {
        auto rim=[&](int j){ double a=j*pi/7;return p+V{w*cos(a),0,d*sin(a)}; };
        s.tri(p,rim(i),rim(i+1),flat(c));
    }
}
