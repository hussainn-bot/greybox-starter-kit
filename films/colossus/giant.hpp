#pragma once
// Coordinates inside the rig are metres above the valley floor. The two
// feet stay planted during the rise. The head and wrists have independent
// follow-through, so the whole mountain doesn't pivot like one block.
struct Pose {
    Frame pelvis, chest, face;
    double spread;
    Pose(const Action& a) {
        bool approach=a.f>=426;
        bool last=a.f>=504;
        double h=216+56*a.rise+160*a.unfold;
        double pitch=1.05-.38*a.rise-.67*a.unfold;
        double offset=0, roll=0;
        if(approach) {
            h=416-19*sin(pi*a.step);
            pitch=.12+.06*a.step;
            roll=.05*sin(pi*a.step);
        }
        if(last) {
            h=mix(394,290,a.bow)-4*sin(pi*ramp(a.f,561,581));
            pitch=mix(.60,1.15,a.bow);
            offset=mix(-76,-144,a.bow);
        }
        pelvis=a.giant.at({0,h,offset});
        chest=pelvis.at({},rz(roll)*rx(pitch));
        double nod=1.46*(1-ramp(a.f,249,316))+.126*ramp(a.f,342,371);
        if(approach) nod=.24;
        if(last) nod=.33+.42*ramp(a.f,515,577);
        face={chest({0,376,13}),a.giant.b*rx(nod)};
        spread=ramp(a.f,235,294)-.24*ramp(a.f,295,323);
    }
    Frame shoulder(int side,const Action& a) const {
        return {chest({side*198.,239,0}),
                a.giant.b*rz(side*(.38*a.rise-.25*a.unfold))*rx(.12*a.rise)};
    }
};

void stoneHead(Scene& s,const Action& a,Frame head) {
    s.group=SECOND;
    // The top plane at +92 puts the unfolded crown at 432+376+92 = 900.
    block(s,head,{0,22,-9},{161,140,151},0x717d83);
    block(s,head,{0,-38,18},{121,82,110},0x69767b,{},1.1);
    block(s,head,{0,-60,57},{99,33,57},0x818b89);
    block(s,head,{0,30,50},{131,83,51},0x949b95);
    block(s,head,{-26,75,-10},{62,34,77},0x959e99);
    block(s,head,{30,71,10},{51,39,57},0x89918c);
    // Angular nose, a continuous lip seam and broken jaw planes also read
    // from the promontory, where the eye sockets are almost edge-on.
    block(s,head,{0,0,76},{25,56,46},0x9ca29b,rx(-.23),.63);
    block(s,head,{0,-19,85},{34,16,38},0xa3a59a);
    s.box(head,{0,-43,78},{81,5,9},0x233344);
    block(s,head,{0,-34,69},{89,17,30},0x818c8c);
    double scan= -8+15*ramp(a.f,329,346)-7*ramp(a.f,350,368);
    double down= 2-5*ramp(a.f,343,360)+2*ramp(a.f,361,371);
    if(a.f>=384) {scan=0;down=-1;}
    for(int i:{-1,1}) {
        block(s,head,{i*70.,-8,-4},{27,59,57},0x52626b,rx(-.13));
        block(s,head,{i*48.,-15,56},{47,35,46},0x879397,rz(i*.35));
        block(s,head,{i*51.,-46,34},{26,51,56},0x657780,rz(-i*.39));
        block(s,head,{i*35.,12,75},{48,24,16},0x192b39,rz(i*.10));
        s.ball(head,{i*34.,11,83},{16,7.4,4},flat(0xcededc),{},12);
        s.ball(head,{i*34.+scan,11+down,86.5},{5.9,6,2},flat(0x122433),{},12);
        s.ball(head,{i*34.+scan-1,13+down,88.4},{1.6,1.6,.65},flat(0xffefc7),{},8);
        block(s,head,{i*38.,29,78},{67,22,34},0x889591,rz(i*.16));
        s.beam(head,{i*53.,68,57},{i*44.,54,77},1.4,.45,0x34464e,4);
    }
}

// The pines belong to the shoulder. They keep their roots as the ridge rolls.
void ridge(Scene& s,const Action& a,Frame q,int side) {
    s.group=SECOND;
    block(s,q,{0,8,0},{178,160,182},0x677981);
    block(s,q,{side*53.,-7,25},{105,131,124},0x536875,rz(side*.16));
    double shake=sin(pi*ramp(a.f,136,197))*sin(2.28*a.f);
    for(int j=-6;j<=6;j++) {
        double x=j*10., top=103-.27*abs(x)+rnd(j+62)*10;
        C col=tint(0x617581,0xa1a8a2,rnd(j+155));
        block(s,q,{x,top-22,17},{26,44,86},col,ry((rnd(j+72)-.5)*.25));
        C dawn=tint(0x89989d,0xeac28b,ramp(a.f,5,68)*sat(1.-abs(x)/74));
        block(s,q,{x,top-3,19},{21,9,54},dawn);
        for(int k=0;k<6;k++) {
            int id=200+j*11+k;
            double z=-6+11*k+rnd(id)*4;
            Frame root=q.at({x+8*(rnd(id+289)-.5),top,z});
            pine(s,root,15+10*rnd(id+2),.11*(rnd(id+1)-.5)+shake*(.08+.15*rnd(id+4)));
        }
    }
    // Slabs with delayed release times, each starting on its own earlier pose.
    if(a.f<181||a.f>316)return;
    s.group=FX;
    for(int i=0;i<78;i++) {
        int release=181+int(53*rnd(i+201));
        if(a.f<release)continue;
        Action then(release);
        Frame source=Pose(then).shoulder(side,then);
        double t=(a.f-release)/24., x=145*rnd(i+673)-72;
        double d=2+12*pow(rnd(i+131),2);
        V p=source({x,91-abs(x)*.31,64})+
            a.giant.b*V{x*.18*t,-(13+22*rnd(i+211))*t-4.905*t*t,(19+21*rnd(i+712))*t};
        block(s,{p},{},{d,d*1.4,d*.90},0x677580,rx(t+i)*rz(t*1.7));
    }
}

void limbs(Scene& s,V a,V b,double r1,double r2,C c) {
    s.tube(a,b,r1,r2,c,8,.92);
    s.tube(mix(a,b,.16),mix(a,b,.22),r1*1.07,r1*1.04,0x768489,8,.95);
    s.tube(mix(a,b,.69),mix(a,b,.72),r2*1.18,r2*1.12,0x3c505d,8,.94);
}
void stoneLeg(Scene& s,const Action& a,const Pose& p,int side) {
    double stride=a.f>=426 && a.f<468 ? a.step : 0;
    double lift=side==1 ? 112*sin(pi*stride) : 0;
    double z=side==1 ? -89+220*stride : 68-80*stride;
    if(a.f<426) z=side*40.;
    if(a.f>=468) z=side*82.;
    Frame foot=a.giant.at({side*116.,lift,z},rx(-.31*sin(pi*stride)*(side==1)));
    V hip=p.pelvis({side*80.,0,0}), ankle=foot({0,42,0});
    V axis=ankle-hip;
    V out=a.giant.b*V{side*.33,0,1};
    out=(out-axis.unit()*out.dot(axis.unit())).unit();
    V knee=mix(hip,ankle,.49)+out*sqrt(max(120.,205*205-.25*axis.dot(axis)));
    limbs(s,hip,knee,80,56,0x526573);
    limbs(s,knee,ankle,60,43,0x62737a);
    block(s,{knee,a.giant.b},{0,1,22},{125,117,111},0x798789);
    block(s,foot,{0,35,26},{118,70,191},0x586976);
    for(int j=-1;j<=1;j++)block(s,foot,{j*35.,20,105},{35,40,58},0x718185);
}
void hangingHand(Scene& s,Frame w,int side) {
    block(s,w,{0,-29,0},{65,85,85},0x596a75);
    for(int j=0;j<4;j++) {
        V knuckle{0,-54,22.*j-33};
        V joint=knuckle+V{-side*5.,-34.,7};
        s.beam(w,knuckle,joint,11,10,0x74828a,6);
        s.beam(w,joint,joint+V{-side*14.,-27.+4*abs(j-1.),-2},10,8,0x627581,6);
    }
    s.beam(w,{0,-9,34},{-side*19.,-47,62},14,9,0x748289);
}

// The far hand meets the projecting shelf on the opposite side of the cleft.
// The four fingertips settle a few frames apart on y = 0.
Frame bracingHand(Scene& s,const Action& a) {
    V wrist=mix(V{-174,183,-250},V{-155,53,-199},a.reach);
    Frame hand{wrist,ry(.20)*rx(-.28*(1-a.reach))};
    block(s,hand,{0,-9,27},{105,60,90},0x728289,rx(.25));
    for(int j=0;j<4;j++) {
        double x=24.*j-36, curl=ramp(a.f,526+j*3,560+j*3);
        V knuckle=hand({x,-18,50});
        V joint=hand({x*1.13,-20,84-5*abs(j-1.)});
        V tip=hand({x*1.22,-30,113-7*abs(j-1.)});
        tip.y=mix(tip.y+15,10.,curl);
        joint.y=mix(joint.y+6,26.,curl);
        s.tube(knuckle,joint,13,11,0x8a9899,7);
        s.tube(joint,tip,11,9,0x718187,7);
        block(s,{tip},{},{21,20,26},0x839297);
    }
    s.beam(hand,{40,-13,24},{77,-24,43},18,14,0x7c898c,7);
    s.beam(hand,{77,-24,43},{90,-41,69},14,10,0x8e9999,7);
    return hand;
}
void stoneArm(Scene& s,const Action& a,const Pose& p,int side) {
    Frame q=p.shoulder(side,a);
    V shoulder=q.o;
    double spread=sin(pi*.83*p.spread), swing=0;
    if(a.f>=426) {spread=.18; swing=-side*97*(2*a.step-1);}
    V elbow=q.o+a.giant.b*V{side*(91+94*spread),-124+48*spread,24+swing*.54};
    V wrist=elbow+a.giant.b*V{side*(-24+48*spread),-141+21*spread,49+swing*.55};
    if(a.f>=504 && side==-1) {
        wrist=bracingHand(s,a).o;
        V axis=(wrist-shoulder).unit(),out=V{-.4,-1,-.5};
        elbow=mix(shoulder,wrist,.48)+(out-axis*axis.dot(out)).unit()*
            sqrt(max(625.,170*170-.25*pow((wrist-shoulder).len(),2)));
    } else {
        if(a.f>=504) {
            elbow=a.giant({286,317,-66});
            wrist=a.giant({299,167,19});
        }
        hangingHand(s,{wrist,a.giant.b},side);
    }
    limbs(s,shoulder,elbow,78,54,0x5b6d78);
    limbs(s,elbow,wrist,65,41,0x66777e);
    block(s,{elbow,a.giant.b},{},{119,123,124},0x536775);
    ridge(s,a,q,side);
}

void colossus(Scene& s,const Action& a,const Pose& p) {
    s.group=SECOND;
    block(s,p.pelvis,{0,0,0},{271,145,173},0x455967);
    block(s,p.chest,{0,112,0},{232,270,160},0x536774,{},1.41);
    block(s,p.chest,{0,229,0},{418,183,210},0x657881,{},.95);
    block(s,p.chest,{0,302,0},{144,119,139},0x495e6a);
    for(int i:{-1,1}) {
        s.group=SECOND;
        block(s,p.chest,{i*93.,238,86},{185,111,73},0x788889,rz(i*.13));
        for(int j=0;j<3;j++)
            block(s,p.chest,{i*67.,167-j*41.,78},{124-j*9.,47,49},
                  j%2 ? 0x5a6b72 : 0x637780,rz(i*.18));
        stoneLeg(s,a,p,i);
        stoneArm(s,a,p,i);
    }
    stoneHead(s,a,p.face);
}
