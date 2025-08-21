//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#ifdef _OPENMP
#include <omp.h>
#endif

int main() {

  #ifdef _OPENMP
  int num_procs;
  omp_get_num_procs(&num_procs);
  printf("Number of processes: %d\n", num_procs);
  #endif

  int n = 100000;
  double *a = (double *)malloc(n * sizeof(double));
  double *b = (double *)malloc(n * sizeof(double));

  // Fill the arrays with random numbers
  for (int i = 0; i < n; i++) {
    a[i] = rand() / (double)RAND_MAX;
    b[i] = rand() / (double)RAND_MAX;
  }

  // Perform the dot product using OpenMP
  #ifdef _OPENMP
  double dot_product_omp(double *a, double *b, int n) {
    double product = 0.0;
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
      product += a[i] * b[i];
    }
    return product;
  }
  #else
  double dot_product(double *a, double *b, int n) {
    double product = 0.0;
    for (int i = 0; i < n; i++) {
      product += a[i] * b[i];
    }
    return product;
  }
  #endif

  double product = dot_product(a, b, n);

  printf("The dot product is: %f\n", product);

  free(a);
  free(b);

  return 0;
}