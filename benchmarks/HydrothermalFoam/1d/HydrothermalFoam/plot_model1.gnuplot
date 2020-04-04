set terminal qt size 900,400
# set terminal pdf size 10,6
# set output "sales_data.pdf"

set multiplot layout 1, 2 
# set bmargin 20
set xlabel "X (km)" font ",15"
set yrange [149:350]
set ytics 150, 50
set tics font ",15"
set ytics textcolor "red"
set ytics nomirror
set title font ",15"
set ylabel "Temperature (℃)" offset -2.5 font ",15"
unset key
set lmargin 10
set title "Horizontal"
set label "(A)" at graph 0.02, 0.9 font ", 15"
set label "250 years" at graph 0.7, 0.9 font ", 15"
plot  "<awk 'NR>0 {print $1/1000,$2-273.15}' h1/postProcessing/linesample/7884000000/data_T_p.xy" with lines lw 2 lc "red" axis x1y1 , \
      "<awk 'NR>0 {print $1/1000,$3/1e6}' h1/postProcessing/linesample/7884000000/data_T_p.xy" with lines lw 2 lc "blue" notitle axis x1y2


set title "Vertical"
unset ylabel
unset ytics
set lmargin 0
set y2label "Pressure (MPa)" offset 2.5 font ",15"
set y2range [25:50]
set y2tics 25, 5
set y2tics textcolor "blue"
unset label
set label "(B)" at graph 0.02, 0.9 font ", 15"
set label "750 years" at graph 0.7, 0.9 font ", 15"
plot  "<awk 'NR>0 {print $1/1000,$2-273.15}' v1/postProcessing/linesample/23652000000/data_T_p.xy" with lines lw 2 lc "red" axis x1y1 , \
      "<awk 'NR>0 {print $1/1000,$3/1e6}' v1/postProcessing/linesample/23652000000/data_T_p.xy" with lines lw 2 lc "blue" notitle axis x1y2 ,\
    