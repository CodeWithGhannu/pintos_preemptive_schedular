#ifndef THREADS_FIXED_POINT_H
#define THREADS_FIXED_POINT_H

#include <stdint.h>

/* Fixed-point arithmetic constants. 
   PintOS uses a 17.14 fixed-point number representation.
   f = 2^14 = 16384. */
#define F (1 << 14)

/* Convert integer to fixed-point */
#define INT_TO_FP(n) ((n) * F)

/* Convert fixed-point to integer (rounding toward zero) */
#define FP_TO_INT_ZERO(x) ((x) / F)

/* Convert fixed-point to integer (rounding to nearest) */
#define FP_TO_INT_ROUND(x) ((x) >= 0 ? ((x) + F / 2) / F : ((x) - F / 2) / F)

/* Add two fixed-point numbers */
#define FP_ADD(x, y) ((x) + (y))

/* Subtract two fixed-point numbers */
#define FP_SUB(x, y) ((x) - (y))

/* Add a fixed-point number and an integer */
#define FP_ADD_MIX(x, n) ((x) + (n) * F)

/* Subtract an integer from a fixed-point number */
#define FP_SUB_MIX(x, n) ((x) - (n) * F)

/* Multiply two fixed-point numbers 
   (Cast to int64_t to prevent overflow before dividing by F) */
#define FP_MULT(x, y) ((int32_t)(((int64_t)(x)) * (y) / F))

/* Multiply a fixed-point number by an integer */
#define FP_MULT_MIX(x, n) ((x) * (n))

/* Divide two fixed-point numbers 
   (Cast to int64_t to prevent overflow before dividing by y) */
#define FP_DIV(x, y) ((int32_t)((((int64_t)(x)) * F) / (y)))

/* Divide a fixed-point number by an integer */
#define FP_DIV_MIX(x, n) ((x) / (n))

#endif /* threads/fixed-point.h */