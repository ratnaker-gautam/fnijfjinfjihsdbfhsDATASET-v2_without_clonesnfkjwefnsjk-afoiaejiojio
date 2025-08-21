//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
  int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
  pid_t pid, ppid;

  pid = getpid();
  ppid = getppid();

  printf("I am process %d, child of process %d.\n", pid, ppid);

  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      for (k = 0; k < 10; k++) {
        for (l = 0; l < 10; l++) {
          for (m = 0; m < 10; m++) {
            for (n = 0; n < 10; n++) {
              for (o = 0; o < 10; o++) {
                for (p = 0; p < 10; p++) {
                  for (q = 0; q < 10; q++) {
                    for (r = 0; r < 10; r++) {
                      for (s = 0; s < 10; s++) {
                        for (t = 0; t < 10; t++) {
                          for (u = 0; u < 10; u++) {
                            for (v = 0; v < 10; v++) {
                              for (w = 0; w < 10; w++) {
                                for (x = 0; x < 10; x++) {
                                  for (y = 0; y < 10; y++) {
                                    for (z = 0; z < 10; z++) {
                                      printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
                                             i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z, pid);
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

  return 0;
}