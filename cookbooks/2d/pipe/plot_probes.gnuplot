set key font ",15"
set tics font ",15"
set title font ",15"
set ylabel "Temperature (C)" offset -2 font ",15"
set xlabel "Time (year)" font ",15"


plot "postProcessing/probes/0/T" using ($1/86400/365):($2-273.15) with lines lw 4 title "Probe at z=-350" , \
    "postProcessing/probes/0/T" using ($1/86400/365):($3-273.15) with lines lw 4 title "Probe at z=-300" , \
    "postProcessing/probes/0/T" using ($1/86400/365):($4-273.15) with lines lw 4 title "Probe at z=-250" , \
    "postProcessing/probes/0/T" using ($1/86400/365):($5-273.15) with lines lw 4 title "Probe at z=-200" , \
    "postProcessing/probes/0/T" using ($1/86400/365):($6-273.15) with lines lw 4 title "Probe at z=-150" , \
    "postProcessing/probes/0/T" using ($1/86400/365):($7-273.15) with lines lw 4 title "Probe at z=-100" , \
    "postProcessing/probes/0/T" using ($1/86400/365):($8-273.15) with lines lw 4 title "Probe at z=-50" , \
    "postProcessing/plumeTemperature/plumtTemperature.txt" using ($1):($2-273.15) with lines lw 4 title "Plume", \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($2) with lines lw 4 dt ".." notitle , \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($3) with lines lw 4 dt ".." notitle , \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($4) with lines lw 4 dt ".." notitle , \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($5) with lines lw 4 dt ".." notitle , \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($6) with lines lw 4 dt ".." notitle , \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($7) with lines lw 4 dt ".." notitle , \
    "/Users/zguo/MyData/Research/2-Paper/2_Chimney/code/Chimney/run/Smoker_pipe/OUTPUT/ModelResults/Smoker_pipe/41_Perm4E-14_off_sw_feedback_off/Probe_T.txt" using ($1):($8) with lines lw 4 dt ".." notitle , \
