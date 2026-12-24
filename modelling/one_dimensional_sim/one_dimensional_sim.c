
// One dimensional sim.

#include <stdio.h>
#include "../../cd_atmosphere_interpolate/read_atmosphere.h"
#include "../handy_routines/handy_routines.h"


int main(int argc, char *argv[]){

 atmosphere_t atmos;
 int ret = read_atmosphere("../../cd_atmosphere_interpolate/interpolated_atmosphere_top_5", &atmos);
 if (ret != 0){
  fprintf(stderr,"Read failed\n");
  return -1;
 }

 // print_atmosphere(atmos);

 free_atmosphere(atmos);

 return 0;

}
