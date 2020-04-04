set terminal qt size 900,400
# set terminal pdf size 10,6
# set output "sales_data.pdf"

set multiplot layout 1, 2 
# set bmargin 20
set xlabel "X (km)" font ",15"
set yrange [290:509]
set y2range [0:15]
set ytics 300, 50
set tics font ",15"
set ytics textcolor "red"
set ytics nomirror
set title font ",15"
set ylabel "Temperature (℃)" offset -2.5 font ",15"
unset key
set lmargin 10
set title "Horizontal"
set label "(A)" at graph 0.02, 0.9 font ", 15"
set label "1500 years" at graph 0.7, 0.9 font ", 15"
plot  "<awk 'NR>0 {print $1/1000,$2-273.15}' h3/postProcessing/linesample/47304000000/data_T_p.xy" with lines lw 2 lc "red" axis x1y1 , \
      "<awk 'NR>0 {print $1/1000,$3/1e6}' h3/postProcessing/linesample/47304000000/data_T_p.xy" with lines lw 2 lc "blue" notitle axis x1y2


set title "Vertical"
unset ylabel
unset ytics
set lmargin 0
set y2label "Pressure (MPa)" offset 2.5 font ",15"
set y2tics 0, 5
set y2tics textcolor "blue"
unset label
set label "(B)" at graph 0.02, 0.9 font ", 15"
set label "1500 years" at graph 0.7, 0.9 font ", 15"
plot  "<awk 'NR>0 {print $1/1000,$2-273.15}' v3/postProcessing/linesample/47304000000/data_T_p.xy" with lines lw 2 lc "red" axis x1y1 , \
      "<awk 'NR>0 {print $1/1000,$3/1e6}' v3/postProcessing/linesample/47304000000/data_T_p.xy" with lines lw 2 lc "blue" notitle axis x1y2 ,\
    