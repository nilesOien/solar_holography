#!/usr/bin/env Rscript
#
# Plot a data file from the C program to a png image file.
# Usage is :
# ./plot.R data_file title min_value max_value
# So this :
# ./plot.R outputs/data/disturbance_00099.dat Disturbance 0 10
# would create the file outputs/plots/disturbance_00099.png with data values ranging from 0 to 10,
# and the main title would be "Disturbance".
#

args <- commandArgs(trailingOnly = TRUE)
datafile <- args[1]
main_lab <- args[2]
min_val <- as.numeric(args[3])
max_val <- as.numeric(args[4])

pngfile <- sub('data', 'plots', datafile)
pngfile <- gsub('.dat', '.png', pngfile)

data <- read.table(datafile, header=TRUE) 
png(pngfile, width=500, height=1000)
depthKM <- data$X / 1000.0
plot(data$Y, depthKM, type='l', col='red', ylim=rev(range(depthKM)),
     xlim=c(min_val, max_val), ylab="Depth (Km)", xlab=main_lab, main=main_lab)
q(save='no')

