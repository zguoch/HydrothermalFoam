#!/bin/sh
cd ${0%/*} || exit 1    # Run from this directory

# Source tutorial run functions
. $WM_PROJECT_DIR/bin/tools/RunFunctions

application=`getApplication`

./clean.sh
# 
system/controlDict.orig system/controlDict
gmshToFoam gmsh/mesh.msh
runApplication setFields

# parallel run
cp system/decomposeParDict.orig system/decomposeParDict
runApplication decomposePar
runParallel $application
runApplication reconstructPar
