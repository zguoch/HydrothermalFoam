lc=400;
lcmax=300;
lcmin=50;
xmax=3000;
xmin=-3000;
ymax=-2500;
ymin=-5500;
zmin=-3000;
zmax=3000;
lx=xmax-xmin;
ly=ymax-ymin;
lz=zmax-zmin;
radius_pipe=200;
thick_df=400;
width_df=2000;
y0_heat=-2000;
width_heat=1000;
length_heat=2000;
r1_heatsource=350;
r2_heatsource=500;
y0_heatsource=ymin+400;
z0_heatsource=zmin+(zmax-zmin)/2;
x0_heatsource=xmin+(xmax-xmin)/2;
//+
SetFactory("OpenCASCADE");
Block(1) = {xmin,ymin,zmin, lx,ly,lz};

// add heat source ellipsoid
Sphere(10) = {x0_heatsource,y0_heatsource,z0_heatsource, r1_heatsource};
Dilate {{0, 0, 0}, {r2_heatsource/r1_heatsource,1,1}} { Volume{10}; }
Rotate {{0, 1, 0}, {x0_heatsource,y0_heatsource,z0_heatsource}, Pi/4} {
  Volume{10}; 
}
// refine detachment fault zone
s() = Unique(Abs(Boundary{ Volume{10}; }));
l() = Unique(Abs(Boundary{ Surface{s()}; }));
p() = Unique(Abs(Boundary{ Line{l()}; }));
Characteristic Length{p()} = lcmin;

// 0. remove heat source volume from domain
// BooleanIntersection(7) = { Volume{4};}{ Volume{6};};
BooleanDifference(100) = { Volume{1};Delete;}{ Volume{10};Delete;};

Block(2) = {xmax-1000,ymin-5000,zmax, 2000, 10000, thick_df};//+


Rotate {{0, 1, 0}, {xmax, ymax, zmax}, Pi/4} {
  Volume{2}; 
}
//+
Translate {-1000, 0, -1000} {
  Volume{2}; 
}
Rotate {{1, 0, -1}, {xmax, ymax, zmax}, Pi/3.5} {
    Volume{2}; 
  }

//   1. calculate intersection of detachment fault zone and domain
BooleanIntersection(4) = { Volume{100};}{ Volume{2}; Delete;};
BooleanDifference(1) = { Volume{100};Delete;}{ Volume{4};};


// 2. create pipe 
Cylinder(5) = {0, -4400, 0, 0, 4000, 0, radius_pipe, 2*Pi};
// 3. get intersection of pipe and domain
BooleanIntersection(6) = { Volume{1};}{ Volume{5}; Delete;};
// 4. remove intersection of pipe and detachment fault
// BooleanIntersection(7) = { Volume{4};}{ Volume{6};};
BooleanDifference(8) = { Volume{1};Delete;}{ Volume{6};};
// make intersect surface unique
v() = BooleanFragments{ Volume{8}; Delete; }{ Volume{4,6}; Delete; };
// // 
// // v() = BooleanFragments{ Volume{1}; Delete; }{ Volume{4,8}; Delete; };
// 
// v() = BooleanFragments{ Volume{5}; Delete; }{ Volume{8}; Delete; };
// v2() = BooleanFragments{ Volume{4}; Delete; }{ Volume{8}; Delete; };


// refine domain zone
s() = Unique(Abs(Boundary{ Volume{8}; }));
l() = Unique(Abs(Boundary{ Surface{s()}; }));
p() = Unique(Abs(Boundary{ Line{l()}; }));
Characteristic Length{p()} = lcmax;

// refine pipe zone
s() = Unique(Abs(Boundary{ Volume{6}; }));
l() = Unique(Abs(Boundary{ Surface{s()}; }));
p() = Unique(Abs(Boundary{ Line{l()}; }));
Characteristic Length{p()} = lcmin;

// refine detachment fault zone
s() = Unique(Abs(Boundary{ Volume{4}; }));
l() = Unique(Abs(Boundary{ Surface{s()}; }));
p() = Unique(Abs(Boundary{ Line{l()}; }));
Characteristic Length{p()} = lcmin;

// refine heat source surface 
l() = Unique(Abs(Boundary{ Surface{36}; }));
p() = Unique(Abs(Boundary{ Line{l()}; }));
Characteristic Length{p()} = lcmin;


// boundary surface
Physical Volume("faultzone") = {4};
Physical Volume("pipezone") = {6};
Physical Volume("internal") = {8};

Physical Surface("top") = {40, 31, 38};
Physical Surface("bottom") = {37, 29};
Physical Surface("heatsource") = {36};
Physical Surface("wall") = {32, 28, 30, 33};

Color Red{Surface{36};}
Color Pink{Surface{37, 29};}
Color Gray{Surface{32, 28, 30, 33};}
Color Blue{Surface{40, 31, 38};}

Color Green{Volume{4};}
Color Cyan{Volume{6};}
Color Purple{Volume{8};}
