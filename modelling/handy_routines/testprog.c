
/* Test the handy routines. */

#include <stdio.h>
#include "handy_routines.h"
#include <math.h>
#include <stdlib.h>

int main(int argc, char *argv[]){

  float *field;
  unsigned int nx=800;
  unsigned int ny=400;
  float dx=0.5;
  float dy=0.5;
  float *grad_x_field, *grad_y_field;
  float *grad2_x_field, *grad2_y_field;
  float *laplacian;
  unsigned int ix, iy;
  float pi=3.1415927;
  float distY;

  /* Stuff for one dimensional arrays */
  float *y;
  float *x;
  float *dydx;
  float x_step = 0.1;
  float k = 0.1;
  int arrsize=256;
  float x_center = arrsize * x_step / 2.0;
  float x_val;
  int nGood;

  fprintf(stdout, "Testing handy routines\n");

  field = allocate_2d_array(nx, ny);
  grad_x_field = allocate_2d_array(nx, ny);
  grad_y_field = allocate_2d_array(nx, ny);
  grad2_x_field = allocate_2d_array(nx, ny);
  grad2_y_field = allocate_2d_array(nx, ny);
  laplacian = allocate_2d_array(nx, ny);

  y = (float *)calloc(arrsize, sizeof(float));
  x = (float *)calloc(arrsize, sizeof(float));
  dydx = (float *)calloc(arrsize, sizeof(float));

  /* Set up a field that varies sinusoidally in X and exponentially in negative Y squared */
  for (ix=0; ix < nx; ix++){
    for (iy=0; iy < ny; iy++){
      distY=iy;
      distY = distY - ny/2;
      distY = distY / (ny/2); 
      field[indexof(ix,iy,nx)] = 5.0*cos(4.0*pi*ix/(nx-1)) + 5.0 * exp(-8.0*distY*distY);
    }
  }

  fprintf(stdout, "Saving field.ppm\n");
  if (savePPM("field.ppm", field, nx, ny, 0.0, 0.0)){
    fprintf(stderr,"Failed to save field.ppm");
  }

  fprintf(stdout, "Saving grad_x.ppm\n");
  grad_x(field, nx, ny, dx, grad_x_field);
  if (savePPM("grad_x.ppm", grad_x_field, nx, ny, 0.0, 0.0)){
    fprintf(stderr,"Failed to save grad_x.ppm");
  }

  fprintf(stdout, "Saving grad_y.ppm\n");
  grad_y(field, nx, ny, dy, grad_y_field);
  if (savePPM("grad_y.ppm", grad_y_field, nx, ny, 0.0, 0.0)){
    fprintf(stderr,"Failed to save grad_y.ppm");
  }

  /* Get second derivatives, and sum them. */
  grad_x(grad_x_field, nx, ny, dx, grad2_x_field);
  grad_y(grad_y_field, nx, ny, dy, grad2_y_field);
  for (ix=0; ix < nx*ny; ix++){
    laplacian[ix] = grad2_x_field[ix] + grad2_y_field[ix];
  }
  fprintf(stdout, "Saving laplacian.ppm\n");
  if (savePPM("laplacian.ppm", laplacian, nx, ny, 0.0, 0.0)){
    fprintf(stderr,"Failed to save laplacian.ppm");
  }


  /* Test the one dimentional derivative routines. */

  /* Set up a function between X and Y */
  for (int i=0; i < arrsize; i++){
    x_val = i*x_step - x_center;
    x[i] = x_val;
    y[i] = exp(-k*x_val*x_val);
  }

  rate_of_change_1d_const_step(y, x_step, arrsize, dydx);
  FILE *fp = fopen("rate_of_change_1d_const_step.csv", "w");
  fprintf(fp,"x,y,dydx\n");
  for(int i=0; i < arrsize; i++)
    fprintf(fp,"%g,%g,%g\n", x[i], y[i], dydx[i]);
  fclose(fp);

  for (int i=0; i < arrsize; i++)
    dydx[i]=-1000.0;

  rate_of_change_1d_varied_step(y, x, arrsize, dydx);
  fp = fopen("rate_of_change_1d_varied_step.csv", "w");
  fprintf(fp,"x,y,dydx\n");
  for(int i=0; i < arrsize; i++)
    fprintf(fp,"%g,%g,%g\n", x[i], y[i], dydx[i]);
  fclose(fp);

  /* Test array copy */

  for (int i=0; i < arrsize; i++){
    x[i]=i;
    y[i]=0.0;
  }

  copy_array(y,x,arrsize);

  nGood=0;
  for (int i=0; i < arrsize; i++){
    if (y[i] != i){
      fprintf(stderr,"Array copy error : expected %d got %g\n", i, y[i]);
    } else {
      nGood++;
    }
  }

  if (nGood == arrsize)
    fprintf(stdout, "Array copy OK\n");

  fprintf(stdout, "Finishing C program\n");
  free(field);     free(grad_x_field);  free(grad_y_field);
  free(laplacian); free(grad2_x_field); free(grad2_y_field);
  free(x);         free(y);             free(dydx);

  return 0;

}

