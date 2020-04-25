 #!/bin/sh
cd ${0%/*} || exit 1    # Run from this directory

# Source tutorial run functions
. $WM_PROJECT_DIR/bin/tools/RunFunctions

# clean
rm -rf VTK
rm log.foamToVTK

# convert
runApplication foamToVTK -fields '(p T U)' -noPointValues -useTimeName -time ':432000000'