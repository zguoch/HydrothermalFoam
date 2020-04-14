xmin=0;
xmax=600;
ymin=-200;
ymax=0;
zmin=0;
zmax=100;
lc=10;

Point(1) = {xmin, ymax, zmin, lc};
Point(2) = {xmax, ymax, zmin, lc};
Point(3) = {xmax, ymin, zmin, lc};
Point(4) = {xmin, ymin, zmin, lc};
Line(1) = {1, 2};
Line(2) = {2, 3};
Line(3) = {3, 4};
Line(4) = {4, 1};
Point(5) = {xmin+(xmax-xmin)/3, ymax-(ymax-ymin)/4, zmin, lc};
Point(6) = {xmax-(xmax-xmin)/3, ymax-(ymax-ymin)/4, zmin, lc};
Point(7) = {xmax-(xmax-xmin)/3, ymin+(ymax-ymin)/4, zmin, lc};
Point(8) = {xmin+(xmax-xmin)/3, ymin+(ymax-ymin)/4, zmin, lc};
Line(5) = {5, 8};
//+
Line(6) = {8, 7};
//+
Line(7) = {7, 6};
//+
Line(8) = {6, 5};
//+
Curve Loop(1) = {8, 5, 6, 7};
//+
Curve Loop(2) = {1, 2, 3, 4};
//+
Plane Surface(1) = {1, 2};
//+
Plane Surface(2) = {1};

Extrude {0, 0, zmax} {
Surface{1,2};
Layers{1};
Recombine;
}
Physical Volume("internal") = {1};
Physical Volume("hole") = {2};
Physical Surface("frontAndBack") = {50, 72, 1, 2};
// // Physical Surface("back") = {6};
Physical Surface("bottom") = {41};
Physical Surface("left") = {37};
Physical Surface("top") = {49};
Physical Surface("right") = {45};//+



Color Grey{Surface{50, 72, 1, 2};}
Color Red{Surface{41};}
Color Purple{Surface{37};}
Color Green{Surface{49};}
Color Yellow{Surface{45};}

// Color Blue{Volume{2};}
// Color Yellow{Volume{1};}