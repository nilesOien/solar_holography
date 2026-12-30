#!/bin/bash

rm -f stop.flag
rm -rf outputs
mkdir -p outputs/data
mkdir -p outputs/plots

make clean
make
if [ ! -f one_dimensional_sim ]
then
 echo Make failed
 exit -1
fi

./one_dimensional_sim

for file in outputs/data/disturbance_*.dat
do
 echo Plotting $file
 base=`basename "$file" .dat`
 ./plot.R "$file" "$base" 0 10
done 

echo Making movie
rm disturbance.gif
convert outputs/plots/disturbance_*.png -loop 0 -delay 5 disturbance.gif 2> /dev/null 

exit 0

