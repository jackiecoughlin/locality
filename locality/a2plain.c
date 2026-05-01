/**************************************************************
*
*                      a2plain.c
*
*     Assignment: locality
*     Authors:  Bryan Cho, Jackie Coughlin
*     Date:     2/20/2025
*     
*
*     Summary: this file provides an implementation for the 2D unblocked
*              array, allowing the user to create a new array, access its
*              elements, get its dimensional properties, and map defined as the
*              A2Methods_UArray2 data structure
*
*    
*
*************************************************************
*/



#include <string.h>

#include <a2plain.h>
#include "uarray2.h"

/************************************************/
/* Define a private version of each function in */
/* A2Methods_T that we implement.               */
/************************************************/
typedef A2Methods_UArray2 A2;

static A2 new(int width, int height, int size)
{
        //TODO: Implement this function and remove the dummy return statement.
        return UArray2_new(width, height, size);
}

static A2 new_with_blocksize(int width, int height, int size,
                                            int blocksize)
{
        //TODO: Implement this function and remove the dummy return statement.
        (void) blocksize;
        return UArray2_new(width, height, size);
}

/* ********** a2free ********
 * Description: frees the contents inside of the 2D unblocked array
 * Parameters: 
 *          array2: the 2D unblocked array 
 * Return: None
 * Expects: the array should not be NULL, otherwise it is a CRE
 * Notes: all memory allocated from this array should now be freed 
 */
static void a2free(A2 * array2p)
{
        UArray2_free((UArray2_T *) array2p); 
}

/* ********** width ********
 * Description: returnss the width of the 2D unblocked array (the x-axis)
 * Parameters: 
 *          array2L the 2D unblocked array 
 * Return: a static int (this value cannot manually be changed)
 * Expects: the array should not be NULL, otherwise it is a CRE
 * Notes: none 
 */
static int width(A2 array2)
{
        return UArray2_width(array2); 
}

/* ********** height ********
 * Description: returns the height of the 2D unblocked array (the y-axis)
 * Parameters: 
 *          array2: the 2D unblocked array 
 * Return: a static int (this value cannot manually be changed)
 * Expects: the array should not be NULL, otherwise it is a CRE
 * Notes: none 
 */
static int height(A2 array2)
{
        return UArray2_height(array2); 
}

/* ********** size ********
 * Description: returns the size of the contents the 2D unblocked array stores
 * Parameters: 
 *          array2: the 2D unblocked array 
 * Return: a static int (this value cannot manually be changed)
 * Expects: the array should not be NULL, otherwise it is a CRE
 * Notes: none 
 */
static int size(A2 array2)
{
        return UArray2_size(array2); 
}

/* ********** blocksize ********
 * Description: returns the 'blocksize' of the 2D unblocked array
 * Parameters: 
 *          array2: the 2D unblocked array 
 * Return: a static int (this value cannot manually be changed)
 * Expects: the array should not be NULL, otherwise it is a CRE
 * Notes: the blocksize will always be 1 for this file; we account the entire 
 *        array as one big block for the 2D unblocked array
 */
static int blocksize(A2 array2)
{
        (void)array2;
        return 1;
}

/* ********** at ********
 * Description: returns a pointer to the element at the indexed value
 * Parameters: 
 *          array2: the 2D unblocked array  
 *          col: the indexed column (the x-coordinate)
 *          row: the indexed row (the y-coordinate)
 * Return: a pointer to the value at (col, row)
 * Expects: the array2 should not be NULL, otherwise it is a CRE; it is a CRE
 *          if (col, row) goes out of bounds of the array
 * Notes: none 
 */
static A2Methods_Object *at(A2 array2, int col, int row)
{
        return UArray2_at(array2, col, row); 
}

typedef void applyfun(int i, int j, UArray2_T array2b, void *elem, void *cl);

static void map_row_major(A2Methods_UArray2 uarray2,
                          A2Methods_applyfun apply,
                          void *cl)
{
        UArray2_map_row_major(uarray2, (applyfun *) apply, cl);
}

static void map_col_major(A2Methods_UArray2 uarray2,
                          A2Methods_applyfun apply,
                          void *cl)
{
        UArray2_map_col_major(uarray2, (applyfun *) apply, cl);
}

struct small_closure {
        A2Methods_smallapplyfun *apply; 
        void                    *cl;
};

static void apply_small(int i, int j, UArray2_T uarray2,
                        void *elem, void *vcl)
{
        struct small_closure *cl = vcl;
        (void)i;
        (void)j;
        (void)uarray2;
        cl->apply(elem, cl->cl);
}

static void small_map_row_major(A2Methods_UArray2        a2,
                                A2Methods_smallapplyfun  apply,
                                void *cl)
{
        struct small_closure mycl = { apply, cl };
        UArray2_map_row_major(a2, apply_small, &mycl);
}

static void small_map_col_major(A2Methods_UArray2        a2,
                                A2Methods_smallapplyfun  apply,
                                void *cl)
{
        struct small_closure mycl = { apply, cl };
        UArray2_map_col_major(a2, apply_small, &mycl);
}


static struct A2Methods_T uarray2_methods_plain_struct = {
        new,
        new_with_blocksize,
        a2free,
        width,
        height,
        size,
        blocksize,                 
        at,
        map_row_major,
        map_col_major,
        NULL,                 /* map_block_major */
        map_row_major,        /* map_default */
        small_map_row_major, 
        small_map_col_major,
        NULL,                /* small_map_block_major */
        small_map_row_major, /* small_map_default */
        

};


A2Methods_T uarray2_methods_plain = &uarray2_methods_plain_struct;
