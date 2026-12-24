
/* Allocate space for a two dimentional array. calloc() will
 * initialize to 0. */
float *allocate_2d_array(unsigned int nx, unsigned int ny);

/* Translate two dimensional indicies to a one dimensional one
 * for use in our arrays, which are one dimensional under the hood.
 * Array starts at top left with X changing fastest in memory. */
int indexof(unsigned int ix, unsigned int iy, unsigned int nx);

/* Calculate slope in the X direction by adjacent pixel subtraction.
 * It is assumed that arrays have already been allocated. */
void grad_x(float *field, unsigned int nx, unsigned int ny, float dx, float *output);

/* Similar, slope in the Y direction. */
void grad_y(float *field, unsigned int nx, unsigned int ny, float dy, float *output);

/* Save a PPM image.  Returns 0 if it went OK. Setting min=max=0.0 means take range from data. */
int savePPM(char *filename, float *field, unsigned int nx, unsigned int ny, float min, float max);

/* Smooth a 2D field by averaging over a centered window. width_index is half width
in pixels, setting it to 1 means smoothing will run over i-1 to 1+1, a 3x3 box. */
void smooth2D(float *field, unsigned int nx, unsigned int ny, int width_index);

/* Routine to return the rate of change of a one dimentional array. Space must be 
 * allocated by the caller for the result. The array is passed in in the y array. The
 * step in x is assumed constant and is passed in in the dx variable. The length
 * of the array is passed in in the n variable. The result is returned in the dydx variable.
 */
void rate_of_change_1d_const_step(float *y, float dx, int n, float *dydx);

/* Routine to return the rate of change given two one dimentional arrays for x and y. Space must be 
 * allocated by the caller for the result. The array is passed in in the y and x arrays. The
 * step in x can thus vary, but it is assumed that x is monotonic increasing with non-zero increment.
 * The length of both arrays is passed in in the n variable.
 * The result is returned in the dydx variable.
 */
void rate_of_change_1d_varied_step(float *y, float *x, int n, float *dydx);


/* Copy one array into another */
void copy_array(float *destination, float *source, int array_len);




