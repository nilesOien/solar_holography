#!/usr/bin/env Rscript

x <- read.table('rate_of_change_1d_const_step.csv', sep=',', header=TRUE)
png('rate_of_change_1d_const_step.png', height=800, width=800)
par(mfrow = c(2, 1))
plot(x$x, x$y, type='l', col='red', main='rate_of_change_1d_const_step (red) and derivative (green)', xlab='X', ylab='Y')
plot(x$x, x$dydx, type='l', col='green', main='', xlab='X', ylab='DYDX')

x <- read.table('rate_of_change_1d_varied_step.csv', sep=',', header=TRUE)
png('rate_of_change_1d_varied_step.png', height=800, width=800)
par(mfrow = c(2, 1))
plot(x$x, x$y, type='l', col='red', main='rate_of_change_1d_varied_step (red) and derivative (green)', xlab='X', ylab='Y')
plot(x$x, x$dydx, type='l', col='green', main='', xlab='X', ylab='DYDX')

q(save='no')

