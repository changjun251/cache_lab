/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int tp_arr[8];
    if (M == 32 && N == 32) {
        for (int i = 0; i < 32; i += 8) {
	    for (int j = 0; j < 32; j+= 8) {
	        for (int r = 0; r < 8; r++) {
		    for (int k = 0; k < 8; k++) {
		        tp_arr[k] = A[i + r][j + k];
		    }
		    for (int k = 0; k < 8; k++) {
		        B[j + k][i + r] = tp_arr[k];
		    }
		}
	    }
	} 
    }

    if (M == 64 && N == 64) {
        for (int i = 0; i < 64; i += 8) {
	    for (int j = 0; j < 64; j += 8) {
	        //从(i,j)开始转置。
		for (int r = 0; r < 4; r++) {
		    for (int k = 0; k < 8; k++) {
		        tp_arr[k] = A[i + r][j + k];
		    }
		    for (int k = 0; k < 4; k++) {
		        B[j + k][i + r] = tp_arr[k];
		    }
		    for (int k = 0; k < 4; k++) {
		        B[j + k][i + 4 + r] = tp_arr[k + 4];
		    }
		}

		for (int r = 0; r < 4; r++) {
		    for (int k = 0; k < 4;k++) {
		        tp_arr[k] = B[j + r][i + 4 + k];	
		    }
		    for (int k = 0; k < 4; k++) {
		        B[j + r][i + 4 + k] = A[i + 4 + k][j + r];
		    }
		    for (int k = 0; k < 4; k++) {
		        B[j + 4 + r][i + k] = tp_arr[k];
		    }
		}

		for (int r = 0; r < 4; r++) {
		    for (int k = 0; k < 4; k++) {
		        B[j + 4 + k][i + 4 + r] = A[i + 4 + r][j + 4 + k];
		    }
		}
	    }
	} 
    }

    if (M == 61 && N == 67) {
        for (int i = 0; i < 67; i += 8) {
	    for (int j = 0; j < 61; j += 8) {
	        int r, c;
		r = 8; 
		c = 8;
		if (i == 64) r = 3;
		if (j == 56) c = 5;

		for (int k = 0; k < r; k++) {
		    for (int l = 0; l < c; l++) {
		        tp_arr[l] = A[i + k][j + l];
		    }
		    for (int l = 0; l < c; l++) {
		        B[j + l][i + k] = tp_arr[l];
		    }
		}
	    }
	}
    
    }
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

