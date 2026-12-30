#!/bin/bash

rm -f stop.flag
rm -rf outputs
mkdir -p outputs/data 

make clean
make
if [ ! -f one_dimensional_sim ]
then
 echo Make failed
 exit -1
fi

./one_dimensional_sim 

exit 0

