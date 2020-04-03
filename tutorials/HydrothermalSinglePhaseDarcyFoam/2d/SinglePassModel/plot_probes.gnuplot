set key font ",15"
set tics font ",15"
set title font ",15"
set ylabel "Temperature (C)" offset -2 font ",15"
set xlabel "Time (year)" font ",15"


plot "postProcessing/plumeTemperature/plumtTemperature.txt" using ($1):($2-273.15) with lines lw 4 title "Plume"