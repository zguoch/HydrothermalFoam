
# 1. change core number on colima
awk '{gsub(/numberOfSubdomains 4;/, "numberOfSubdomains 16;"); print }' system/decomposeParDict.orig > tmp 
mv tmp system/decomposeParDict

awk '{gsub(/2 2 1/, "4 4 1"); print }' system/decomposeParDict > tmp

mv tmp system/decomposeParDict
