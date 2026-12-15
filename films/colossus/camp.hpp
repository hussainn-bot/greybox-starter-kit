#pragma once
// Close inserts and long shots share the same boots, visor and campsite.
constexpr V boot{.146,0,-.018};
constexpr V stones[]={{.202,.011,-.206},{.196,.014,-.247},{.168,.009,-.286}};
double hop(const Action& a) {
    auto arc=[&](int lo,int hi) {
        double u=sat(double(a.f-lo)/(hi-lo));
        return 4*u*(1-u);
    };
    return .025*arc(79,85)+.064*arc(89,100)+.010*arc(100,105);
}
void gravel(Scene& s,const Action& a) {
    s.group=PROP;
    for(int i=0;i<3;i++) {
        double y=i==1 ? hop(a) : 0;
        double k=a.f>=72 && a.f<108 ? sin((a.f*2.4)+i*1.6) : 0;
        V p=stones[i]+V{.002*k,y+.001*abs(k),.0027*k};
        oval(s,{p.x,.0007,p.z},.016,.017,0x475968);
        double r=stones[i].y;
        s.ball({},p,{1.18*r,r,1.28*r},i==1?0x455666:0x677683,
               rx(k*.13+15*y)*ry(i*2.),6);
    }
}
double glance(const Action& a) {
    return -.53*ramp(a.f,101,113)+.64*ramp(a.f,119,128)
           -.045*ramp(a.f,129,137)+.075*ramp(a.f,244,318)
           +.24*ramp(a.f,426,467)+.27*ramp(a.f,468,499);
}
Frame helmFrame(const Action& a) {
    return {{0,1.634,-.036},ry(-bearing-.23*(1-ramp(a.f,119,130))*ramp(a.f,96,115))*rx(glance(a))};
}
void helm(Scene& s,const Action& a,double shade) {
    Frame h=helmFrame(a);
    auto metal=[&](C k){return tint(k,0x263446,shade*.88);};
    C steel=metal(0x8299aa),rim=metal(0xc5d9db),dark=metal(0x3a4d60);
    // Arched sallet, flared nape, raised central ridge and a long visor.
    s.ball(h,{0,.018,.013},{.134,.136,.148},steel,{},16);
    s.beam(h,{0,-.129,.039},{0,-.004,.014},.145,.132,dark,12,1.13);
    s.beam(h,{0,-.132,.046},{0,-.119,.042},.15,.148,steel,12,1.18);
    s.beam(h,{0,-.025,0},{0,.019,0},.137,.137,0x142535,14,1.24);
    s.beam(h,{0,.018,0},{0,.04,0},.144,.138,rim,14,1.24);
    for(int i:{-1,1}) {
        double x=i*.132;
        V hinge{x,-.021,-.034}, cheek{x*.76,-.119,-.052};
        V beak{0,-.052,-.215},chin{0,-.143,-.133};
        s.quad(h(hinge),h(beak),h(chin),h(cheek),metal(0x6a849b));
        s.beam(h,hinge,beak,.008,.006,rim,5);
        s.beam(h,cheek,chin,.006,.006,rim,5);
        s.beam(h,{x*.90,0,0},{x*1.12,0,0},.031,.029,dark,10);
        s.beam(h,{x*1.10,0,0},{x*1.16,0,0},.016,.016,metal(0xd2a160),8);
        for(int k=0;k<3;k++) {
            double u=.33+.14*k;
            V b=mix(hinge,beak,u),c=mix(cheek,chin,u);
            s.beam(h,mix(b,c,.28)+X*(i*.005),mix(b,c,.70)+X*(i*.005),.004,.004,0x142535,5);
        }
    }
    V prev;
    for(int i=0;i<=10;i++) {
        double b=mix(-1.45,1.76,i*.1);
        V p{0,.016+.14*cos(b),.008+.155*sin(b)};
        if(i)s.beam(h,prev,p,.01,.01,rim,6);
        prev=p;
    }
}

V grip(const Action& a) {
    double draw=ramp(a.f,388,406), lift=ramp(a.f,405,421);
    return mix(mix(V{.235,.87,-.065},V{.35,1.055,-.24},draw),V{.355,.827,-.295},lift);
}
void swordShape(Scene& s,const Action& a) {
    // This is one flat tapered silhouette with a separate cold highlight.
    double draw=ramp(a.f,388,408), lift=ramp(a.f,404,422);
    double angle=mix(1.08,1.42,draw)-.94*lift;
    Frame item{grip(a),rx(-angle)};
    C edge=tint(0xbfd9df,0x647788,a.dark),gold=tint(0xdba356,0x725944,a.dark);
    s.beam(item,{0,-.128,0},{0,.115,0},.022,.021,0x402b29);
    s.ball(item,{0,-.127,0},{.037,.034,.037},gold,{},8);
    s.beam(item,{0,.103,-.129},{0,.103,.129},.016,.017,gold,6);
    double len=.14+.85*draw;
    V tip=item({0,len,0}),base=item({.015,.12,0}),end=item({.01,len-.09,0});
    for(int side:{-1,1}) {
        V b=item({0,.12,.036*side}),d=item({0,len-.09,.021*side});
        C col=side==1?edge:0x62879a;
        s.quad(base,b,d,end,col);
        s.tri(end,d,tip,col);
        s.tube(b,d,.004,.003,flat(edge),4);
    }
    if(a.f>=400 && a.f<=414) {
        double y=mix(.14,.79,ramp(a.f,400,414));
        s.beam(item,{.018,y-.037,.03},{.018,y+.038,-.03},.014,.008,flat(0xf1ffff),5);
    }
}
void knight(Scene& s,const Action& a) {
    s.group=LEAD;
    double shade=a.shadowAt(0);
    auto metal=[&](C c){return tint(c,0x1f3042,shade*.85);};
    C steel=metal(0x768ea0),rim=metal(0xb5c8ce),mail=metal(0x354758),leather=metal(0x4a3831);
    for(int i:{-1,1}) {
        Frame foot{{i*boot.x,0,i==1?boot.z:.108},ry(-.07*i)};
        // Stepped toe and sole; the footprint never follows the tremor.
        s.box(foot,{0,.014,-.041},{.138,.028,.248},0x1f2730);
        s.box(foot,{0,.049,-.048},{.138,.053,.241},leather,{}, {.92,1,.91});
        s.box(foot,{0,.078,-.096},{.142,.052,.148},steel,rx(-.16),{.79,1,.91});
        for(int k=0;k<3;k++)
            s.box(foot,{0,.087+k*.006,-.137+.033*k},{.145,.024,.009},rim,rx(-.14));
        V ankle=foot({0,.082,.006}),knee{i*.159,.535,foot.o.z-.042},hip{i*.105,.898,.015};
        s.tube(ankle,knee,.062,.089,steel,8);
        s.beam(foot,{0,.101,0},{0,.14,0},.081,.077,mail,8);
        block(s,{knee},{0,0,-.028},{.185,.17,.19},rim);
        s.tube(knee,hip,.09,.12,mail,9);
    }
    s.tube({0,.687,0},{0,1.01,0},.28,.178,mail,10,.72);
    s.tube({0,.928,0},{0,1.35,0},.175,.262,steel,10,.71);
    s.tube({0,1.313,0},{0,1.482,0},.262,.105,steel,10,.76);
    s.tube({0,.916,0},{0,.993,0},.209,.208,leather,10,.82);
    s.tube({0,1.415,0},{0,1.499,0},.199,.131,rim,10,.87);
    s.beam({}, {-.162,.86,.03},{-.225,.24,.48},.044,.031,leather);
    for(int i:{-1,1}) {
        V shoulder{i*.238,1.349,0}, hand=i==1?grip(a):V{-.294,.91,-.141};
        V elbow=mix(shoulder,hand,.57)+V{i*.071,-.051,.106};
        s.tube(shoulder,elbow,.10,.071,mail);
        s.tube(elbow,hand,.089,.059,steel);
        s.ball({},shoulder,{.149,.112,.159},steel,{},10);
        s.tube(shoulder-Y*.062,shoulder-Y*.041,.148,.154,rim,10);
        block(s,{hand},{},{.127,.139,.131},mail);
    }
    // Cloth shares a fixed collar. Only its lower corners catch the wind.
    for(int i=0;i<7;i++) {
        auto hem=[&](int k) {
            double u=k/7.;
            return V{(u-.5)*.68-.24*a.gust,.36+.05*(k%2)+.15*a.gust,
                     .26+.07*(k%2)+a.gust*(.27+.065*sin(8*a.t+k))};
        };
        auto neck=[&](int k){return V{(k/7.-.5)*.49,1.41,.119};};
        s.quad(neck(i),neck(i+1),hem(i+1),hem(i),metal(i%2?0x783637:0x612f39));
    }
    swordShape(s,a);
    helm(s,a,shade);
}

void banner(Scene& s,const Action& a) {
    s.group=PROP;
    double shadow=a.shadowAt(standard.z);
    Frame pole{standard};
    s.beam(pole,O,Y*2.81,.033,.025,tint(0x573f33,0x232934,shadow));
    s.beam(pole,Y*2.78,Y*3.,.07,0,tint(0xe9b565,0x8e724f,shadow),6);
    auto sail=[&](int k,double v) {
        double u=k/12.,g=a.gust;
        double whip=(1+.77*g)*sin(7*u-5*a.t-9*g);
        return pole({-u*(1.11+.22*g),2.73-.69*v+u*(.076*whip-.15+.17*g),
                     u*(.24+.23*whip+.63*g)});
    };
    for(int i=0;i<12;i++) {
        for(int j=0;j<4;j++) {
            double v=j*.25;
            auto strip=[&](int k,double y) {
                double cut=1-.19*max(0.,(k-8.)/4.)*(1-abs(y*2-1));
                V p=sail(k,y);p.x*=cut;return p;
            };
            C c=i==2?0xf3be73:(j==0||j==3?0x983d32:0xb54735);
            s.quad(strip(i,v),strip(i+1,v),strip(i+1,v+.25),strip(i,v+.25),tint(c,0x532434,shadow*.77));
        }
    }
}
void watchFire(Scene& s,const Action& a) {
    s.group=PROP;
    Frame pit{fire};
    double wind=a.gust+.84*ramp(a.f,384,403)*(1-ramp(a.f,415,426));
    for(int i=0;i<10;i++) {
        double b=i*pi/5;
        s.ball(pit,{.407*cos(b),.072,.407*sin(b)},{.14,.096,.124},0x586369,ry(b),6);
    }
    for(int i=0;i<5;i++) {
        double b=2*pi*i/5;
        s.beam(pit,{.34*cos(b),.082,.34*sin(b)},{-.08*cos(b),.495,-.08*sin(b)},.075,.053,0x49352d,6);
    }
    s.group=FX;
    s.ball(pit,{0,.254,0},{.355,.238,.355},flat(0xff6812),{},10);
    for(int i=0;i<9;i++) {
        double b=i*pi/4, flicker=sin(12*a.t+2*i+wind*sin(27*a.t));
        V p=i==8?V{}:V{cos(b)*.187,0,sin(b)*.187};
        V tip=p+V{.062*flicker-.12*wind,i==8?1.:.621+.153*flicker,.38*wind+.051*flicker};
        V mid=mix(p+Y*.17,tip,.48)+X*.053*sin(i+a.t*14);
        C flame=flat(i%3==0?0xffb120:0xff5408);
        s.beam(pit,p+Y*.17,mid,.168,.121,flame,6);
        s.beam(pit,mid,tip,.121,0,flame,6);
        s.beam(pit,p+Y*.25,mix(mid,tip,.34),.123,0,flat(0xffde57),5);
    }
    if(a.f>=504)return;
    for(int i=0;i<16;i++) {
        double u=fmod(.74*a.t+rnd(i+213),1.);
        V p=fire+V{-.39*u+.16*wave(i*.2+u),.29+1.27*u,.19*wave(u+i*.17)+u*wind};
        s.tube(p,p+Y*.026,.009,0,flat(0xffac50),4);
    }
}
