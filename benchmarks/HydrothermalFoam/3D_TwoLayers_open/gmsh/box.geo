xmin=-4500;
xmax=4500;
ymin=-3000;
ymax=0;
zmin=-4500;
zmax=4500;
y_layer1=-1100;
lc=100;
lc_c=100;
Point(1) = {xmin, ymax, zmax, lc};
Point(2) = {xmax, ymax, zmax, lc};
Point(3) = {xmax, ymin, zmax, lc};
Point(4) = {xmin, ymin, zmax, lc};
Point(5) = {xmin, y_layer1,zmax,lc};
Point(6) = {xmax, y_layer1,zmax,lc};
//+
Line(1) = {1, 5};
//+
Line(2) = {5, 4};
//+
Line(3) = {4, 3};
//+
Line(4) = {3, 6};
//+
Line(5) = {6, 2};
//+
Line(6) = {2, 1};
//+
Line(7) = {5, 6};
//+
Line Loop(1) = {6, 1, 7, 5};
//+
Plane Surface(1) = {1};
//+
Line Loop(2) = {7, -4, -3, -2};
//+
Plane Surface(2) = {2};

Transfinite Surface {1,2};
Recombine Surface {1,2};

Extrude {0, 0, -zmax+zmin} {
Surface{1,2};
Layers{90};
Recombine;
}
Physical Volume("layer1") = {1};
Physical Volume("layer2") = {2};

Physical Surface("sides") = {1,2,20,50,29,51,28,42};
Physical Surface("bottom") = {46};
Physical Surface("top") = {16};
Color Red{Surface{46};}
Color Green{Surface{1,2,20,50,29,51,28,42};}
Color Blue{Surface{16};}
Color Yellow{Volume{1};}
Color Purple{Volume{2};}


