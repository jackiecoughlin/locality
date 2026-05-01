#ifndef UARRAY2_H
#define UARRAY2_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <uarray.h>

#define T UArray2_T
typedef struct T *T;

/* Creates a new 2D array with the given dimensions and element size */
extern T UArray2_new(int width, int height, int size);

/* Frees the memory associated with the 2D array */
extern void UArray2_free(T *array);

/* Returns the width of the 2D array */
extern int UArray2_width(T array);

/* Returns the height of the 2D array */
extern int UArray2_height(T array);

/* Returns the size of the elements in the 2D array */
extern int UArray2_size(T array);

/* Returns a pointer to the element at the given position in the 2D array */
extern void *UArray2_at(T array, int row, int col);

/* Applies the given function to each element in 
        the 2D array in column-major order */
extern void UArray2_map_col_major(T array, void apply(int row, int col, 
        T array, void *elem, void *cl), void *cl);

/* Applies the given function to each element in 
        the 2D array in row-major order */
extern void UArray2_map_row_major(T array, void apply(int row, int col, 
        T array, void *elem, void *cl), void *cl);

#undef T

#endif 