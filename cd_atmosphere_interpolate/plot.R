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
y <- read.table('edited_cd_atmosphere', header=TRUE)

# Solar radius in m
solar_radius <- 6.9599036e+08

# Move from one minus r on R to depth in cm for data in edited_cd_atmosphere
y$one_minus_r_on_R <- y$one_minus_r_on_R * solar_radius
colnames(y)[colnames(y) == "one_minus_r_on_R"] <- "depth"

plot_size_x <- 1000
plot_size_y <- 600

depth_step <- (x$depth[2]-x$depth[1])/1000.0
depth_min <- min(x$depth/1000.0)
depth_max <- max(x$depth/1000.0)

# Pressure
output_file <- paste(sep='', output_dir, "/", "pressure.png")
png(output_file, height=plot_size_y, width=plot_size_x)
data_min <- min(x$pressure)
data_max <- max(x$pressure)
plot(x$depth/1000.0, x$pressure, type='l', col='red', xlab="Depth (Km)", ylab="Pressure",
     main=paste(input_file, "pressure (red line) and every 30th point of original (green crosses)"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"),
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))
par(new=TRUE)
ind <- seq(1,length(x$pressure), by=30)
plot(y$depth[ind]/1000.0, y$pressure[ind], pch=3, col='green',
     main="", axes=FALSE, ann=FALSE,
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))



# Rho 
output_file <- paste(sep='', output_dir, "/", "rho.png")
png(output_file, height=plot_size_y, width=plot_size_x)
data_min <- min(x$rho)
data_max <- max(x$rho)
plot(x$depth/1000.0, x$rho, type='l', col='red', xlab="Depth (Km)", ylab="Rho",
     main=paste(input_file, "rho (red line) and every 30th point of original (green crosses)"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"),
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))
par(new=TRUE)
ind <- seq(1,length(x$rho), by=30)
plot(y$depth[ind]/1000.0, y$rho[ind], pch=3, col='green',
     main="", axes=FALSE, ann=FALSE,
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))

# Temperature
output_file <- paste(sep='', output_dir, "/", "temperature.png")
png(output_file, height=plot_size_y, width=plot_size_x)
data_min <- min(x$temperature)
data_max <- max(x$temperature)
plot(x$depth/1000.0, x$temperature, type='l', col='red', xlab="Depth (Km)", ylab="Temperature",
     main=paste(input_file, "temperature (red line) and every 30th point of original (green crosses)"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"),
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))
par(new=TRUE)
ind <- seq(1,length(x$temperature), by=30)
plot(y$depth[ind]/1000.0, y$temperature[ind], pch=3, col='green',
     main="", axes=FALSE, ann=FALSE,
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))


# Soundspeed
output_file <- paste(sep='', output_dir, "/", "soundspeed.png")
png(output_file, height=plot_size_y, width=plot_size_x)
data_min <- min(x$soundspeed)
data_max <- max(x$soundspeed)
plot(x$depth/1000.0, x$soundspeed, type='l', col='red', xlab="Depth (Km)", ylab="Sound speed",
     main=paste(input_file, "sound speed (red line) and every 30th point of original (green crosses)"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"),
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))
par(new=TRUE)
ind <- seq(1,length(x$soundspeed), by=30)
plot(y$depth[ind]/1000.0, y$soundspeed[ind], pch=3, col='green',
     main="", axes=FALSE, ann=FALSE,
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))

# Gravity
output_file <- paste(sep='', output_dir, "/", "gravity.png")
png(output_file, height=plot_size_y, width=plot_size_x)
data_min <- min(x$gravity)
data_max <- max(x$gravity)
plot(x$depth/1000.0, x$gravity, type='l', col='red', xlab="Depth (Km)", ylab="Gravity",
     main=paste(input_file, "gravity (red line) and every 30th point of original (green crosses)"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"),
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))
par(new=TRUE)
ind <- seq(1,length(x$gravity), by=30)
plot(y$depth[ind]/1000.0, y$gravity[ind], pch=3, col='green',
     main="", axes=FALSE, ann=FALSE,
     ylim=c(data_min, data_max), xlim=c(depth_min, depth_max))




#plot(x$depth/1000.0, x$gravity, type='l', col='red', xlab="Depth (Km)", ylab="Gravity",
#     main=paste(input_file, "gravity"), sub=paste(length(x$depth), "depth steps of", depth_step, "Km"))

q(save='no')

