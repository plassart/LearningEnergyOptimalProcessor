set terminal svg enhanced size 1000 1000 fname "Times" fsize 36
set output "plot.svg"
set title "For each state the evolution of the minimal computed Qvalue"
set xlabel "etat0 »
set ylabel "y"
#set terminal png small
#set output "filename.png"
plot "./MatriceQlearning.dat" using 1:2 title ""
