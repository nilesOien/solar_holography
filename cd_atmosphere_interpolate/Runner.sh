#!/bin/bash

# Driving script. If you give this one argument on the command line,
# then it will display the plots on linux using "display". Two arguments will do the same
# on a Mac using "open"

# Build the C, if needed.
make

# Delete prior output.
rm -rf interpolated_atmosphere_top_5 top_5_plots

# Interpolate data onto a regular grid. Roughly top five percent of the sun.
./interp.R 0.0 35000000.0 10000.0 interpolated_atmosphere_top_5

# Run the C reading routines on the interpolated data, just to test.
./read_atmosphere_test interpolated_atmosphere_top_5

# Make plots of the interpolated data.
./plot.R interpolated_atmosphere_top_5 top_5_plots

if [ "$#" -gt 0 ]
then
 for plot in top_5_plots/*.png
 do
  echo $plot
  if [ "$#" -gt 1 ]
  then
   # Two args means using "open" on a mac
   open "$plot"
  else
   # Use "display" on linux
   display "$plot"
  fi
 done
fi

exit 0

