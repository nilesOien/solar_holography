
// One dimensional sim.
#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../cd_atmosphere_interpolate/read_atmosphere.h"
#include "../handy_routines/handy_routines.h"

// Small routine to save data to a file. Returns 0 if OK.
// The directory outputs/data is prepared by the Runner.sh script.
int save_to_file(char *label, int iter, float *x, float *y, int num)
{

    char filename[1024];
    sprintf(filename, "outputs/data/%s_%05d.dat", label, iter);
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "Failed to open %s\n", filename);
        return -1;
    }
    fprintf(fp, "X Y\n");
    for (int i = 0; i < num; i++) {
        fprintf(fp, "%g %g\n", x[i], y[i]);
    }

    fclose(fp);

    return 0;

}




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

int main(int argc, char *argv[])
{

    // Read the solar atmosphere that has been interpolated onto a regular grid.
    atmosphere_t atmos;
    int ret =
        read_atmosphere("../../cd_atmosphere_interpolate/interpolated_atmosphere_top_5", &atmos);
    if (ret != 0) {
        fprintf(stderr, "Read failed\n");
        return -1;
    }
    // print_atmosphere(atmos);
    float dz = atmos.depth[1] - atmos.depth[0];
    fprintf(stdout, "Read %d items for atmosphere with depth spacing %gm\n", atmos.num_entries, dz);

    // Memory allocations.
    float *delta_pressure = (float *) calloc(atmos.num_entries, sizeof(float));
    float *disturbance;         // Allocated within loop.


    // Constants for disturbance
    float spatial_k = 1.0e-09 / dz;
    float temporal_k = 1.0;
    float central_depth = 25000000;
    float central_time = 10.0;
    float amp = 10.0;

    // Main iterative loop.
    int iter = 0;
    int max_iter = 200;
    float t = 0;
    float time_step = 0.1;
    while (iter < max_iter) {

        float pdone = (int) rint(10000.0 * (double) (iter + 1) / (double) (max_iter)) / 100.0;
        fprintf(stdout, "Starting iteration %05d of %d, %g percent done\n", iter, max_iter, pdone);

        disturbance = (float *) calloc(atmos.num_entries, sizeof(float));

        float del_t_sqrd = (t - central_time) * (t - central_time);
        if (exp(-temporal_k * del_t_sqrd) > 0.001) { // Only calculate and save disturbance if it's going to be significant.

            for (int i = 0; i < atmos.num_entries; i++) {
                float depth = atmos.depth[i];
                float del_d_sqrd = (depth - central_depth) * (depth - central_depth);
                disturbance[i] = amp * exp(-spatial_k * del_d_sqrd) * exp(-temporal_k * del_t_sqrd);
            }

            if (save_to_file("disturbance", iter, atmos.depth, disturbance, atmos.num_entries)) {
                fprintf(stderr, "Failed to save, exiting\n");
                return -1;
            }
        }
        free(disturbance);

        iter++;
        t = iter * time_step;

        // Exit the loop if the maximum number of iterations is exceeded.
        if (iter > max_iter) {
            fprintf(stdout, "Exiting as iteration limit of %d reached\n", max_iter);
            break;
        }
        // Exit the loop if a file named stop.flag exists.
        FILE *tfp = fopen("stop.flag", "r");
        if (tfp != NULL) {
            fclose(tfp);
            fprintf(stdout, "Exiting as stop.flag detected\n");
            break;
        }


    }

    // Free memory.
    free_atmosphere(atmos);
    free(delta_pressure);

    return 0;

}
