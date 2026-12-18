set encoding utf8
set terminal pngcairo size 1200,800 enhanced font 'Arial,12'
set output 'plot.png'
set title "f(x), Taylor 1, Taylor 2 (target)"
set xlabel 'x'
set ylabel 'y'
set grid
set zeroaxis linecolor rgb '#444444' linewidth 1.0
set key top left box opaque
set xrange [0.500000:1.500000]
set yrange [-1.881982:1.833374]
plot 'plot_data.dat' using 1:2 with lines linewidth 2.5 linecolor rgb '#1f77b4' title 'f(x)', \
     ''   using 1:3 with lines linewidth 2.0 linecolor rgb '#d62728' title 'Taylor 1', \
     ''   using 1:4 with lines linewidth 2.0 dashtype 2 linecolor rgb '#2ca02c' title 'Taylor 2'
unset output
