#!/usr/bin/env Rscript

# Small R script to interpolate the CD_ATMOSPHERE on to
# a regular grid and write it to a file.
# Niles Oien November 2026

args <- commandArgs(trailingOnly = TRUE)

# Validate argument count
if (length(args) < 2) {
  stop("Usage: interp.R <input_file> <output_dir>", call. = FALSE)
}

input_file <- args[1]
output_dir <- args[2]

if (!file.exists(input_file)){
  stop(paste("Input file", input_file,"not found"))
}

if (!dir.exists(output_dir)) {
  dir.create(output_dir, recursive = TRUE)
}

x <- read.table(input_file, header=TRUE)

plot_size_x <- 1000
plot_size_y <- 600

depth_step <- (x$depth[2]-x$depth[1])/1000.0

# Pressure
output_file <- paste(sep='', output_dir, "/", "pressure.png")
png(output_file, height=plot_size_y, width=plot_size_x)
plot(x$depth/1000.0, x$pressure, type='l', col='red', xlab="Depth (Km)", ylab="Pressure",
     main=paste(input_file, "pressure"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"))

# Rho 
output_file <- paste(sep='', output_dir, "/", "rho.png")
png(output_file, height=plot_size_y, width=plot_size_x)
plot(x$depth/1000.0, x$rho, type='l', col='red', xlab="Depth (Km)", ylab="rho",
     main=paste(input_file, "rho"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"))

# Temperature
output_file <- paste(sep='', output_dir, "/", "temperature.png")
png(output_file, height=plot_size_y, width=plot_size_x)
plot(x$depth/1000.0, x$temperature, type='l', col='red', xlab="Depth (Km)", ylab="Temperature",
     main=paste(input_file, "temperature"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"))

# Soundspeed
output_file <- paste(sep='', output_dir, "/", "soundspeed.png")
png(output_file, height=plot_size_y, width=plot_size_x)
plot(x$depth/1000.0, x$soundspeed, type='l', col='red', xlab="Depth (Km)", ylab="Soundspeed",
     main=paste(input_file, "soundspeed"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"))

# Gravity
output_file <- paste(sep='', output_dir, "/", "gravity.png")
png(output_file, height=plot_size_y, width=plot_size_x)
plot(x$depth/1000.0, x$gravity, type='l', col='red', xlab="Depth (Km)", ylab="Gravity",
     main=paste(input_file, "gravity"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"))

q(save='no')

