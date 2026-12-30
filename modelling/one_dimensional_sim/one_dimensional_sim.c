
// One dimensional sim.
#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../cd_atmosphere_interpolate/read_atmosphere.h"
#include "../handy_routines/handy_routines.h"

/* Structure used to hold solar atmospheric data looks like this :
typedef struct {
 int num_entries;
 float *depth;
 float *m_on_M;
 float *pressure;
 float *rho;
 float *temperature;
 float *soundspeed;
 float *gravity;
 float *A;
 float *H_rho_on_R;
 float *N_squared;
} atmosphere_t;
*/

int main (int argc, char *argv[])
{

  // Read the solar atmosphere that has been interpolated onto a regular grid.
  atmosphere_t atmos;
  int ret =
    read_atmosphere
    ("../../cd_atmosphere_interpolate/interpolated_atmosphere_top_5", &atmos);
  if (ret != 0)
    {
      fprintf (stderr, "Read failed\n");
      return -1;
    }
  // print_atmosphere(atmos);
  float dz=atmos.depth[1]-atmos.depth[0];
  fprintf(stdout, "Read %d items for atmosphere with depth spacing %gm\n", atmos.num_entries, dz);

  // Memory allocations.
  float *delta_pressure = (float *)calloc(atmos.num_entries, sizeof(float));


  // Main iterative loop.
  int iter=0;
  int max_iter=1000;
  while (iter < max_iter){

    float pdone=(int)rint(10000.0*(double)(iter+1)/(double)(max_iter))/100.0;
    fprintf(stdout, "Starting iteration %05d of %d, %g percent done\n", iter, max_iter, pdone);

    iter++;

    // Exit the loop if the maximum number of iterations is exceeded.
    if (iter > max_iter){
      fprintf(stdout, "Exiting as iteration limit of %d reached\n", max_iter);
      break;
    }

    // Exit the loop if a file named stop.flag exists.
    FILE *tfp=fopen("stop.flag", "r");
    if (tfp != NULL){
      fclose(tfp);
      fprintf(stdout,"Exiting as stop.flag detected\n");
      break;
    }


  }

  // Free memory.
  free_atmosphere (atmos);
  free(delta_pressure);

  return 0;

}
