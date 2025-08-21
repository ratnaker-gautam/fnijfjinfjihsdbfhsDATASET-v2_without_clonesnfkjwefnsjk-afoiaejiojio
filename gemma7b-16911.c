//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  clock_t start, end;
  double duration;
  int n, i, j, k, l, m, o, p, q, r, s, t, u, v, w, x, y, z;

  start = clock();

  for (n = 0; n < 100000; n++) {
    for (i = 0; i < 1000; i++) {
      for (j = 0; j < 1000; j++) {
        for (k = 0; k < 1000; k++) {
          for (l = 0; l < 1000; l++) {
            for (m = 0; m < 1000; m++) {
              for (o = 0; o < 1000; o++) {
                for (p = 0; p < 1000; p++) {
                  for (q = 0; q < 1000; q++) {
                    for (r = 0; r < 1000; r++) {
                      for (s = 0; s < 1000; s++) {
                        for (t = 0; t < 1000; t++) {
                          for (u = 0; u < 1000; u++) {
                            for (v = 0; v < 1000; v++) {
                              for (w = 0; w < 1000; w++) {
                                for (x = 0; x < 1000; x++) {
                                  for (y = 0; y < 1000; y++) {
                                    for (z = 0; z < 1000; z++) {
                                      printf("Hello, world!");
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  end = clock();

  duration = (double)(end - start) / CLOCKS_PER_SEC;

  printf("Time taken: %.2lf seconds\n", duration);

  return 0;
}