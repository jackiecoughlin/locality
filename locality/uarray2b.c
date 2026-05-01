/**************************************************************
*
*                      uarray2b.c
*
*     Assignment: locality
*     Authors:  Bryan Cho, Jackie Coughlin
*     Date:     2/20/2025
*     
*     Interfaces: uses the interface of uarray2b.h
*
*     Summary: implementation of blocked 2D array data structure; this file
*              allows users to create a blocked 2D array, access its elements,
*              get its properties such as its dimensiosn, and map
*              block-by-block.
*     
*     Invariants:  
*    
*
*************************************************************
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>
#include "uarray2b.h" 
#include "uarray.h"
#include "uarray2.h"
#include <math.h>

#define T UArray2b_T

/* struct T defines structure for a blocked 2D array with fields int width
(total number of columns in 2D array), int height (total number of rows in 
2D array), int size (size in bytes of each element in array), int blocksize
(width and height of each block), UArray2_T rowOfBlocks (2D array of blocks; 
each element is a block which is a UArray_T)*/
struct T {
        int width;
        int height;
        int size;
        int blocksize;
        UArray2_T rowOfBlocks;
};


/* ********** UArray2b_new ********
 * Description: Initializes a new blocked 2D array with the specified width, 
 *   height, element size, and block size. The array is represented as a 2D 
 *   array of blocks, where each block is a UArray_T containing elements.
 * 
 * Parameters: 
 *   width: The width of the 2D array (total number of columns, must be greater
 *   than 0)
 *   height: The height of the 2D array (total number of rows, must be greater
 *   than 0)
 *   size: size (in bytes) of each element in 2D array (must be greater than 0)
 *   blocksize: width/height of each block in 2D array (must be greater than 0)
 * 
 * Return: Returns a new blocked 2D array with proper dimensions and blocksize
 * data
 * 
 * Expects: Width, height, size, and blocksize should be > 0 - CRE results 
 * otherwise
 * 
 * Notes: The caller is responsible for freeing the allocated memory by calling
 *   UArray2b_free
*/
T
UArray2b_new(int width, int height, int size, int blocksize)
{
        assert(width > 0 && height > 0 && size > 0 && blocksize > 0);
        
        /* Allocate memory for UArray2b_T structure*/
        T array2b = malloc(sizeof(*array2b));
        assert(array2b != NULL);
        /* Set width, height, size, and blocksize of 2D array */
        array2b->width = width;
        array2b->height = height;
        array2b->size = size;
        array2b->blocksize = blocksize;
        
        /* Calculating proper block index within 2D array */
        int num_blocks_x_axis = width / blocksize; 
        int num_blocks_y_axis = height / blocksize; 
        if (width % blocksize != 0) {
                num_blocks_x_axis++; 
        } 
        if (height % blocksize != 0) {
                num_blocks_y_axis++; 
        }
        
        /* Create a 2D array of blocks, where each block is a UArray_T */
        array2b->rowOfBlocks = UArray2_new(num_blocks_x_axis, 
                                        num_blocks_y_axis, sizeof(UArray_T));
        
        /* Initialize each block in 2D array */
        for (int i = 0; i < num_blocks_y_axis; i++) {
                for (int j = 0; j < num_blocks_x_axis; j++) {
                        /* Create new Uarray_T for each block */
                        UArray_T block = UArray_new
                                                (blocksize * blocksize, size);
                        /* Set each block in the 2D array */
                        *(UArray_T *)UArray2_at(array2b->rowOfBlocks, j, i) 
                                                                = block;
                }
        }
       
        /* Return new 2D array created */
        return array2b;
}

/* ********** UArray2b_new_64K_block ********
 * 
 * Description:
 *   Initializes a new blocked 2D array with the specified width, height, 
 *   and element size. The block size is automatically calculated to fit 
 *   within 64KB. If a single element does not fit within 64KB, the block 
 *   size is set to 1.
 * 
 * Parameters:
 *   - int width: The total number of columns in the 2D array. Must be greater 
 *     than 0.
 *   - int height: The total number of rows in the 2D array. Must be greater 
 *     than 0.
 *   - int size: The size (in bytes) of each element in the 2D array. Must be 
 *     greater than 0.
 * 
 * Returns:
 *   - UArray2b_T: A new blocked 2D array with the specified dimensions and a 
 *     block size that fits within 64KB.
 * 
 * Expects:
 *   - width, height, and size should all be greater than 0 - CRE results 
 *     otherwise
 *   - The function will terminate with an assertion failure if memory 
 *     allocation for the array or any of its blocks fails.
 * 
 * Notes:
 *   - The caller is responsible for freeing the allocated memory by calling 
 *     UArray2b_free.
 *   - The block size is calculated to fit within 64KB. If the calculated block 
 *     size is less than 1, it is set to 1.
 */
T    
UArray2b_new_64K_block(int width, int height, int size)
{
        assert(width > 0 && height > 0 && size > 0);
        /* Calculate the blocksize to fit within 64KB */
        int blocksize = (int)sqrt((64 * 1024) / size); 
        /* if single cell does not fit in 64 KB, set blocksize go 1 */
        if (blocksize < 1) {
                blocksize = 1; 
        }
        /* created new blocked 2D array with calculated blocksize */
        return UArray2b_new(width, height, size, blocksize); 
}

/* ********** UArray2b_free ********
 * Description: Frees the memory allocated for the blocked 2D array, 
 *      including all its blocks.  
 * 
 * Parameters: T *array2b: A pointer to the blocked 2D array to be freed. 
 *      Must be initialized and not NULL.
 * 
 * Return: none
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise
 * 
 * Notes: None
*/
void
UArray2b_free(T *array2b)
{       assert(*array2b != NULL);

        /* Get the width, height, and block size of the blocked 2D array */
        int width = UArray2b_width(*array2b);
        int height = UArray2b_height(*array2b); 
        int blocksize = UArray2b_blocksize(*array2b); 
        /* calculate proper index for block within 2D array */
        int num_blocks_x_axis = width / blocksize; 
        int num_blocks_y_axis = height / blocksize; 
        if (width % blocksize != 0) {
                num_blocks_x_axis++; 
        } 
        if (height % blocksize != 0) {
                num_blocks_y_axis++; 
        }

        /* Iterate through each block of type UArray_T */
        for (int i = 0; i < num_blocks_y_axis; i++) {
                for (int j = 0; j < num_blocks_x_axis; j++) {
                        /* free each block */
                        UArray_T *block = UArray2_at
                                        ((*array2b)->rowOfBlocks, j, i);
                        UArray_free(block);
                }
        }
          
        /* Free the 2D array of blocks */
        UArray2_free(&(*array2b)->rowOfBlocks); 
        /* Free the blocked 2D array structure itself */
        free(*array2b); 
        
}

/* ********** UArray2b_width ********
 * Description: Tells user what the width (number of columns) is 
 *      of blocked 2D array  
 * 
 * Parameters: T array2b: The blocked 2D array whose width is to be returned. 
 *      Must be initialized.
 * 
 * Return: (int) width/number of columns of blocked 2D array
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise
 * 
 * Notes: None
*/
int
UArray2b_width(T array2b)
{
        assert(array2b != NULL); 
        return array2b->width;
}

/* ********** UArray2b_height ********
 * Description: Tells user what the height (number of rows) is 
 *      of blocked 2D array  
 * 
 * Parameters: T array2b: The blocked 2D array whose height is to be returned. 
 *      Must be initialized.
 * 
 * Return: (int) height/number of rows of blocked 2D array
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise
 * 
 * Notes: None
*/
int
UArray2b_height(T array2b)
{
        assert(array2b != NULL); 
        return array2b->height;
}

/* ********** UArray2b_size ********
 * Description: Tells user what the size (in bytes) is each element in the
 *      blocked 2D array  
 * 
 * Parameters: T array2b: The blocked 2D array whose element size is to be 
 *      returned. Must be initialized.
 * 
 * Return: (int) size (in bytes) of each element in blocked 2D array
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise
 * 
 * Notes: None
*/
int
UArray2b_size(T array2b)
{
        assert(array2b != NULL); 
        return array2b->size;
}

/* ********** UArray2b_blocksize ********
 * Description: Tells user what the blocksize (height and width of each block) 
 *      is in the blocked 2D array
 * 
 * Parameters: T array2b: The blocked 2D array whose blocksize is to be 
 *      returned. Must be initialized.
 * 
 * Return: (int) blocksize (width and height of each block) of the blocked 
 *      2D array 
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise
 * 
 * Notes: None
*/
int
UArray2b_blocksize(T array2b)
{
        assert(array2b != NULL); 
        return array2b->blocksize;
}

/* ********** UArray2b_at ********
 * Description: Returns a pointer to the element at the specified column and
 *      row in the blocked 2D array.
 * 
 * Parameters: 
 *      - T array2b: The blocked 2D array from which to retrieve the
 *      element (must be intialized and not null)
 *      - int column: The column index of the element to retrieve 
 *      (must be within bounds of array)
 *      - int row: The row index of the element to retrieve 
 *      (must be within bounds of array)
 * 
 * Return: void*: A pointer to the element at the specified column and row
 *      in the blocked 2D array.
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise. The column and row indices should be within the bounds 
 *      of the array.
 * 
 * Notes: None
*/
void
*UArray2b_at(T array2b, int column, int row)
{
        assert(array2b != NULL);
        /* Get blocksize of blocked 2D array array2b */
        int block_size = array2b->blocksize; 
        /* Calculate block column and block row indices */
        int block_col = column / block_size; 
        int block_row = row / block_size; 
        /* Calculate the element column and element row indices within block */
        int elem_col = column % block_size; 
        int elem_row = row % block_size; 
        /* Get block at specified block column and block row */
        UArray_T *block = UArray2_at
                                (array2b->rowOfBlocks, block_col, block_row); 
        /* Return pointer to element at proper specified indices */
        return UArray_at(*block, elem_row * block_size + elem_col); 
}

/* ********** UArray2b_map ********
 * Description: Applies a given function to each element in blocked 2D array
 * 
 * Parameters: 
 *      - T array2b: The blocked 2D array whose elements the function 
 *      will be applied to (must be intialized and not null)
 *      - void apply(int col, int row, T array2b, void *elem, void *cl): 
 *      The function to apply to each element. The function takes the 
 *      column and row indices, the blocked 2D array, a pointer to the 
 *      element, and a closure pointer.
 *      - void *cl: A closure pointer that can be used to pass additional 
 *      information to the apply function.
 * 
 * Return: void
 * 
 * Expects: The array2b should be initialized and not NULL - CRE results
 *      otherwise. The apply function should be valid. 
 * 
 * Notes: None
*/
void  
UArray2b_map(T array2b, void apply(int col, int row, T array2b, 
                                        void *elem, void *cl), void *cl)
{
        assert(array2b != NULL);
        /* Get width, height, and blocksize of blocked 2D array */
        int width = UArray2b_width(array2b);
        int height = UArray2b_height(array2b); 
        int blocksize = UArray2b_blocksize(array2b); 
        /* calculate proper index for block within 2D array */
        int num_blocks_x_axis = width / blocksize; 
        int num_blocks_y_axis = height / blocksize; 
        if (width % blocksize != 0) {
                num_blocks_x_axis++; 
        } 
        if (height % blocksize != 0) {
                num_blocks_y_axis++; 
        }

        /* Iterate over each block in 2D array */
        for (int block_row = 0; block_row < num_blocks_y_axis; block_row++) {
                for (int block_col = 0; block_col < num_blocks_x_axis; 
                                                                block_col++) {
                        /* Get current block at specified block column
                        and block row */
                        UArray_T currblock = *(UArray_T *)
                                (UArray2_at
                                (array2b->rowOfBlocks, block_col, block_row)); 
                        for (int cell_row = 0; cell_row < blocksize; 
                                                                cell_row++) {
                                for (int cell_col = 0; cell_col < blocksize; 
                                                                cell_col++) {
                                        /* Calculate the global column and 
                                        row indices */
                                        int col = 
                                        cell_col + block_col * blocksize; 
                                        int row = 
                                        cell_row + block_row * blocksize; 
                                        /* Ensure the indices are within the 
                                        bounds of the array */
                                        if (col < width && row < height) {
                                                /* Get the element at the 
                                                specified indices within 
                                                the block */
                                                void *elem = 
                                                UArray_at(currblock, 
                                                cell_row * blocksize 
                                                        + cell_col); 
                                                /* Apply the function to the 
                                                element */
                                                apply(col, row, array2b, 
                                                                elem, cl);  
                                        }
                                }
                        } 
                }
        }     
}

