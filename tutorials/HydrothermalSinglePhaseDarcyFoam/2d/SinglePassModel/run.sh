#!/bin/sh
cd ${0%/*} || exit 1    # Run from this directory

# Source tutorial run functions
. $WM_PROJECT_DIR/bin/tools/RunFunctions

application=`getApplication`

./clean.sh
# gmsh -3 mesh.geo
cp system/controlDict.orig system/controlDict
cp system/decomposeParDict.orig system/decomposeParDict
gmshToFoam gmsh/twopass_hole.msh
python setEmptyPatch.py frontAndBack
runApplication setFields

runApplication $application

# runApplication decomposePar
# runParallel $application
# runApplication reconstructPar

# paraFoam 