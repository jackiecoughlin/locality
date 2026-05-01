#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <uarray.h>
#include "uarray2b.h"

void fill(UArray_T array);

typedef long number;

const int DIM1 = 5;
const int DIM2 = 7;
const int ELEMENT_SIZE = sizeof(number);
const int MARKER = 99;

// void
// check_and_print(int i, int j, UArray2_T a, void *p1, void *p2) 
// {
//         number *entry_p = p1;

//         *((bool *)p2) &= UArray2_at(a, i, j) == entry_p;

//         if ( (i == (DIM1 - 1) ) && (j == (DIM2 - 1) ) ) {
//                 /* we got the corner */
//                 *((bool *)p2) &= (*entry_p == MARKER);
//         }

//         printf("ar[%d,%d]\n", i, j);
// }
// void fill(UArray_T array){
//         for (int i = 0; i < UArray_length(array); i++){
//                 UArray_T curr = UArray2b_at(arra)
//                 *elem = i;
//         }
// }


// void
// check_and_print(int i, int j, UArray2b_T a, void *p1, void *p2) 
// {
//         number *entry_p = p1;

//         *((bool *)p2) &= UArray2b_at(a, i, j) == entry_p;

//         if ( (i == (DIM1 - 1) ) && (j == (DIM2 - 1) ) ) {
//                 /* we got the corner */
//                 *((bool *)p2) &= (*entry_p == MARKER);
//         }

//         printf("ar[%d,%d]\n", i, j);
// }

void printIteration(int i, int j, UArray2b_T a, void *p1, void *p2){
        (void) a; (void) p1; (void) p2;
        
        printf("x: %i  y: %i\n", i, j);
}

int
main(int argc, char *argv[])
{
        (void)argc;
        (void)argv;

        UArray2b_T array;

        bool OK = true;

        array = UArray2b_new(10, 10, sizeof(int), 4);

        printf("This is the height: %i\n", UArray2b_height(array));
        printf("This is the width: %i\n", UArray2b_width(array));
        printf("This is the size: %i\n", UArray2b_size(array));
        printf("This is the blocksize: %i\n", UArray2b_blocksize(array));

        
        UArray2b_map(array, printIteration, &OK);

        /* testing 64 k*/
        UArray2b_new_64K_block(10, 10, 0.1);
        
        // int iteration = UArray2b_blocksize(array);

        /* checking the contents of the block */
        // UArray_T thisArray = UArray2b_at(array, 0, 0);
        // for (int i = 0; i < iteration * iteration; i++){
        //         int *num = (int *)UArray_at(thisArray, i);
        //         *num = 1;
        //         int *currNum = UArray_at(thisArray, i);
        //         printf("%i\n", *currNum);
        // }

        // (void) OK;

        UArray2b_free(&array);

        // UArray2_T test_array;
        // bool OK = true;

        // test_array = UArray2_new(DIM1, DIM2, ELEMENT_SIZE);

        // /* testing to make sure width, height, and size work */
        // OK = (UArray2_width(test_array) == DIM1) &&
        //      (UArray2_height(test_array) == DIM2) &&
        //      (UArray2_size(test_array) == ELEMENT_SIZE);

        // /* Note: we are only setting a value on the corner of the array */
        // *((number *)UArray2_at(test_array, DIM1 - 1, DIM2 - 1)) = MARKER;

        // printf("Trying column major\n");
        // UArray2_map_col_major(test_array, check_and_print, &OK);

        // printf("Trying row major\n");
        // UArray2_map_row_major(test_array, check_and_print, &OK);

        // UArray2_free(&test_array);

        // printf("The array is %sOK!\n", (OK ? "" : "NOT "));

        return 0;

}