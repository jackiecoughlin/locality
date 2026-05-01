/**************************************************************
*
*                      ppmtrans.c
*
*     Assignment: locality
*     Authors:  Bryan Cho, Jackie Coughlin
*     Date:     2/20/2025
*     
*
*     Summary: this program allows users to rotate, flip, and transpose
*              (transpose across the upper left to the bottom right)
*              an image of their choice and also time how long it takes
*              for a transformation by roughly following this format:
*
*              ./ppmtrans [{-rotate <angle>}, {-flip {horizontal, vertical}},
*              {-transpose}] [-{row, col, block}-major] [-time time_file]
*              [filename]
*
*              not all of these arguments are needed to run the program
*              however, you can run the program with just ./ppmtrans if
*              you provide a file through standard input; additionally, if
*              no other arguments are provided, the program defaults to a 0
*              degree rotation and if no mapping is provided, the program
*              defaults to a row-major mapping; if the -time flag isn't
*              used, then the program does not time the duration of the
*              transformation
*
*              the program should print out an error message in the instances
*              where an invalid rotation is provided (not 0, 90, 180, or 270),
*              unexpected use of '-' flag, invalid mapping algorithm, the
*              -time flag is used but no timing file is provided, or
*              invalid or incomplete input after -flip
*             
*         
*    
*
**************************************************************/


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "cputiming.h"
// #include "cputiming_impl.h"
#include "assert.h"
#include "a2methods.h"
#include "a2plain.h"
#include "a2blocked.h"
#include "pnm.h"


#define SET_METHODS(METHODS, MAP, WHAT) do {                    \
        methods = (METHODS);                                    \
        assert(methods != NULL);                                \
        map = methods->MAP;                                     \
        if (map == NULL) {                                      \
                fprintf(stderr, "%s does not support "          \
                                WHAT "mapping\n",               \
                                argv[0]);                       \
                exit(1);                                        \
        }                                                       \
} while (false)

static void
usage(const char *progname)
{
        fprintf(stderr, "Usage: %s [-rotate <angle>] "
                        "[-{row,col,block}-major] "
                        "[-time time_file] "
                        "[filename]\n",                        
                        progname);
        exit(1);
}

/* ********** open_input_file ********
 * Description: Opens the input file specified by the command-line arguments.
 *      If no file is specified, it returns stdin. If the file cannot be 
 *      opened, it prints stderr and exits.
 * 
 * Parameters:
 *   - int argc: The number of command-line arguments.
 *   - char *argv[]: The array of command-line arguments.
 *   - int i: The current index in the command-line arguments.
 * 
 * Returns: FILE*: A pointer to the opened file or stdin if no file is 
 *      specified.
 * 
 * Expects: argc, argv, and i should be properly initialized 
 * 
 * Notes: None
 */
FILE *open_input_file(int argc, char *argv[], int i) {
    FILE *input_file;
    if (i == argc) {
        input_file = stdin;
    } else if (i == argc - 1) {
        input_file = fopen(argv[i], "r");
        if (input_file == NULL) {
            /* Error check for if file exists */
            fprintf(stderr, "Error: Could not open file %s\n", argv[i]);
            exit(EXIT_FAILURE);
        }
    } else {
        fprintf(stderr, "Error: Invalid argument index %d\n", i);
        exit(EXIT_FAILURE);
    }
    return input_file;
}

/* ********** rotate_0 ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image with a 90 degree rotation
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: none
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 * 
 * Notes: None 
*/
void rotate_0(int col, int row, A2Methods_UArray2 pixels, void *elem,
                                                                void *closure) 
{
        (void) pixels; 
        /* Get methods and destination image from closure */
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        /* Copy the pixel from the source image to the destination 
        image at the same coordinates */
        *(Pnm_rgb)(methods->at(dest, col, row)) = *(Pnm_rgb)elem;
}

/* ********** rotate_90 ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image with a 90 degree rotation
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: none
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 *   - The pixels of the original image shouldn't be NULL, otherwise CRE occurs
 * 
 * Notes: None 
*/
void rotate_90(int col, int row, A2Methods_UArray2 pixels, void *elem, 
                                                                void *closure)
{
        assert(pixels != NULL);
        /* Get methods and destination image from closure */
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        /* Get height of source image */
        int height = methods->height(pixels);
        
        /* Calculate new column and row indices for rotated image */
        int newColumn = height - row - 1;
        int newRow = col;
        
        /* Copy the pixel from source image to destination image 
        with newly calculated indices */
        *(Pnm_rgb)(methods->at(dest, newColumn, newRow)) = *(Pnm_rgb)elem;
}

/* ********** rotate_180 ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image with a 180 degree rotation
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: none
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 *   - The pixels of the original image shouldn't be NULL, otherwise CRE occurs
 * 
 * Notes: None 
*/
void rotate_180(int col, int row, A2Methods_UArray2 pixels, void *elem, 
                                                                void *closure)
{
        assert(pixels != NULL);
        /* Get methods and destination image from closure */
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        /* Get width and height of source image */
        int width = methods->width(pixels);
        int height = methods->height(pixels);

        /* Calculate new column and row indices for rotated image */
        int newColumn = width - col - 1;
        int newRow = height - row - 1;

        /* Copy the pixel from source image to destination image 
        with newly calculated indices */
        *(Pnm_rgb)methods->at(dest, newColumn, newRow) = *(Pnm_rgb)elem;
}

/* ********** rotate_270 ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image with a 270 degree rotation
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: none
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 *   - The pixels of the original image shouldn't be NULL, otherwise CRE occurs
 * 
 * Notes: None 
*/
void rotate_270(int col, int row, A2Methods_UArray2 pixels, void *elem, 
                                                                void *closure)
{
        assert(pixels != NULL);
        /* Get methods and destination image from closure */
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        /* Get width of source image */
        int width = methods->width(pixels);

        /* Calculate new column and row indices for rotated image */
        int newColumn = row;
        int newRow = width - col - 1;

        /* Copy the pixel from source image to destination image 
        with newly calculated indices */
        *(Pnm_rgb)(methods->at(dest, newColumn, newRow)) = *(Pnm_rgb)elem;
}


/* ********** flip_horizontal ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image through mirroring image 
 *      horizontally (left to right)
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: none
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 *   - The pixels of the original image shouldn't be NULL, otherwise CRE occurs
 * 
 * Notes: None 
*/
void flip_horizontal(int col, int row, A2Methods_UArray2 pixels, void *elem, 
                                                                void *closure)
{
        assert(pixels != NULL);
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        int width = methods->width(pixels);

        int newColumn = width - col - 1;
        int newRow = row;

        *(Pnm_rgb)(methods->at(dest, newColumn, newRow)) = *(Pnm_rgb)elem;
}

/* ********** flip_vertical ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image through mirroring image 
 *      vertically (top to bottom)
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: void
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 *   - The pixels of the original image shouldn't be NULL, otherwise CRE occurs
 * 
 * Notes: None 
*/
void flip_vertical(int col, int row, A2Methods_UArray2 pixels, void *elem, 
                                                                void *closure)
{
        assert(pixels != NULL);
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        int height = methods->height(pixels);

        int newColumn = col;
        int newRow = height - row - 1;

        *(Pnm_rgb)(methods->at(dest, newColumn, newRow)) = *(Pnm_rgb)elem;
}

/* ********** flip_horizontal ********
 * Description: Copies the pixel at the specified column and row from the 
 *      source image to the destination image through transposing the image
 *      across the upper left to the lower right axis 
 * 
 * Parameters:
 *   - int col: The column index of the pixel in the source image.
 *   - int row: The row index of the pixel in the source image.
 *   - A2Methods_UArray2 pixels: The source image (unused).
 *   - void *elem: A pointer to the pixel in the source image.
 *   - void *closure: A closure containing the methods and the destination 
 *     image.
 * 
 * Returns: void
 * 
 * Expects:
 *   - The closure parameter should be a valid array with the methods and 
 *     the destination image.
 *   - The pixels of the original image shouldn't be NULL, otherwise CRE occurs
 * 
 * Notes: None 
*/
void transpose(int col, int row, A2Methods_UArray2 pixels, void *elem, 
                                                                void *closure)
{
        assert(pixels != NULL);
        A2Methods_T methods = ((A2Methods_T *)closure)[0];
        A2Methods_UArray2 dest = ((A2Methods_UArray2 *)closure)[1];
        int width = methods->width(pixels);
        int height = methods->height(pixels);

        int newColumn = height - row;
        int newRow = width - col;

        *(Pnm_rgb)(methods->at(dest, newColumn, newRow)) = *(Pnm_rgb)elem;
}

                                                                          

/* ********** main ********
 * 
 * Description: The entry point of the program. Parses command-line arguments,
 *      opens the input file or uses stdin, reads the input PPM image, 
 *      performs the specified image transformation, writes the transformed 
 *      image to stdout, and frees allocated memory and resources.
 * 
 * Parameters:
 *   - int argc: The number of command-line arguments.
 *   - char *argv[]: The array of command-line arguments.
 * 
 * Returns:
 *   - int: Returns EXIT_SUCCESS on successful execution, or EXIT_FAILURE on 
 *                                                                      error.
 * 
 * Expects:
 *   - The argc parameter should be greater than 0.
 *   - The argv parameter should be a valid array of command-line arguments.
 * 
 * Notes: None
 * 
 */
int main(int argc, char *argv[])
{
        char *time_file_name = NULL;
        int   rotation = 0;
        int   i;
        char *flipDirection = ""; /* for flip direction and transpose */
        
        /* default to UArray2 methods */
        A2Methods_T methods = uarray2_methods_plain; 
        assert(methods != NULL);
        

        /* default to best map */
        A2Methods_mapfun *map = methods->map_default; 
        assert(map != NULL);

        for (i = 1; i < argc; i++) {
                if (strcmp(argv[i], "-row-major") == 0) {
                        SET_METHODS(uarray2_methods_plain, map_row_major, 
                                    "row-major");
                } else if (strcmp(argv[i], "-col-major") == 0) {
                        SET_METHODS(uarray2_methods_plain, map_col_major, 
                                    "column-major");
                } else if (strcmp(argv[i], "-block-major") == 0) {
                        SET_METHODS(uarray2_methods_blocked, map_block_major,
                                    "block-major");
                } else if (strcmp(argv[i], "-rotate") == 0) {
                        if (!(i + 1 < argc)) {      /* no rotate value */
                                usage(argv[0]);
                        }
                        char *endptr;
                        rotation = strtol(argv[++i], &endptr, 10);
                        if (!(rotation == 0 || rotation == 90 ||
                            rotation == 180 || rotation == 270)) {
                                fprintf(stderr, 
                                        "Rotation must be 0, 90 180 or 270\n");
                                usage(argv[0]);
                        }
                        if (!(*endptr == '\0')) {    /* Not a number */
                                usage(argv[0]);
                        }
                } else if (strcmp(argv[i], "-time") == 0) {
                        if (!(i + 1 < argc)) {      /* no time file */
                                usage(argv[0]);
                        }
                        time_file_name = argv[++i];
                } else if (strcmp(argv[i], "-flip") == 0) {
                        if (!(i + 1 < argc)) {  /* no flip direction */
                                usage(argv[0]);
                        }
                        i++;
                        if (strcmp(argv[i], "horizontal") == 0) {
                                flipDirection = "horizontal";
                        } else if (strcmp(argv[i], "vertical") == 0){
                                flipDirection = "vertical";
                        } else {
                                usage(argv[0]);
                        }

                } else if (strcmp(argv[i], "-transpose") == 0){
                        flipDirection = "transpose";
                }
                else if (*argv[i] == '-') {
                        fprintf(stderr, "%s: unknown option '%s'\n", argv[0],
                                argv[i]);
                        usage(argv[0]);
                } else if (argc - i > 1) {
                        fprintf(stderr, "Too many arguments\n");
                        usage(argv[0]);
                } else {
                        break;
                }
        }

        if (strcmp(flipDirection, "")) { /* if flipDirection is not initialized 
                                        to a valid input */
                (void) flipDirection; /* void to not get any warnings */
        }

        /* Open input file */
        FILE *input_file = open_input_file(argc, argv, i); 

        /* read a single ppm image either from standard input or from a file 
                named on the command line */
        Pnm_ppm image = Pnm_ppmread(input_file, methods); 
        if (input_file != stdin) {
                fclose(input_file);
        }

        /* declare new */
        A2Methods_UArray2 destination;   
        
        /* create copy, A2 UArray2 */
        if (rotation == 90 || rotation == 270 || 
                                strcmp(flipDirection, "transpose") == 0) {
                destination = methods->new(image->height, 
                        image->width, sizeof(struct Pnm_rgb));
                        /* height and width flipped for when "-rotate 90", 
                        "- rotate 270, and "-transpose is called*/
        } else {
                destination = methods->new(image->width, 
                image->height, sizeof(struct Pnm_rgb));
                /* every other instance/user call will make an A2 array 
                that maintains its original dimensions, meaning the original
                width and height does not switch */
        }

        /* store the A2 UArray2 along with the mods inside an A2 array*/
        A2Methods_T closure[2] = {methods, destination}; 
        
        double time_elapsed; 
        CPUTime_T timer = CPUTime_New(); 
        if (time_file_name != NULL) {
                CPUTime_Start(timer); 
                if (strcmp(flipDirection, "transpose") == 0) {
                        map(image->pixels, transpose, closure);

                }
                else if (strcmp(flipDirection, "horizontal") == 0) {
                        map(image->pixels, flip_horizontal, closure);

                } else if (strcmp(flipDirection, "vertical") == 0) {
                        map(image->pixels, flip_vertical, closure);

                }
                else if (rotation == 0) {                         
                        map(image->pixels, rotate_0, closure);
                } 
                else if (rotation == 90) {
                        map(image->pixels, rotate_90, closure);    
                } else if (rotation == 180) {
                        map(image->pixels, rotate_180, closure); 

                } else if (rotation == 270) {
                        map(image->pixels, rotate_270, closure);

                } 
                else {
                        fprintf(stderr, 
                                "Rotation must be 0, 90, 180, or 270\n");
                        exit(EXIT_FAILURE);     
                } 
                time_elapsed = CPUTime_Stop(timer); 
        } else {
                if (strcmp(flipDirection, "transpose") == 0) {
                        map(image->pixels, transpose, closure);
                }
                else if (strcmp(flipDirection, "horizontal") == 0){
                        map(image->pixels, flip_horizontal, closure);
                } else if (strcmp(flipDirection, "vertical") == 0){
                        map(image->pixels, flip_vertical, closure);
                }
                else if (rotation == 0) {
                        map(image->pixels, rotate_0, closure);
                } 
                else if (rotation == 90) {
                        map(image->pixels, rotate_90, closure);    
                } else if (rotation == 180) {
                        map(image->pixels, rotate_180, closure); 

                } else if (rotation == 270) {
                        map(image->pixels, rotate_270, closure);

                } 
                else {
                        fprintf(stderr, 
                                "Rotation must be 0, 90, 180, or 270\n");
                        exit(EXIT_FAILURE);     
                }
        }
        
        
        if (time_file_name != NULL) {
                FILE *time_file = fopen(time_file_name, "a");
                if (time_file == NULL) {
                        fprintf(stderr, 
                                "Error: Could not open file %s\n", 
                                        time_file_name);
                        exit(EXIT_FAILURE);
                } else {
                        unsigned int total_pixels = 
                                                image->width * image->height;
                        double time_per_pixel = time_elapsed / total_pixels;
                        fprintf(time_file, 
                                "Total time per rotation: %.0f nanoseconds\n",
                                                        time_elapsed); 
                        fprintf(time_file, "Time per pixel %.0f nanoseconds\n",
                                time_per_pixel);
                        fclose(time_file);
                }
        }

        CPUTime_Free(&timer);

        /* probably make this into a function*/
        Pnm_ppm output_image = malloc(sizeof(*output_image));
        assert(image != NULL);                                  
        output_image->width = methods->width(destination); 
        output_image->height = methods->height(destination); 
        output_image->denominator = image->denominator; 
        output_image->pixels = destination; 
        output_image->methods = methods;

        
        Pnm_ppmwrite(stdout, output_image);

        Pnm_ppmfree(&output_image);
        Pnm_ppmfree(&image);

        /* successful completion -> EXIT_SUCCESS */
        return EXIT_SUCCESS; 
}
