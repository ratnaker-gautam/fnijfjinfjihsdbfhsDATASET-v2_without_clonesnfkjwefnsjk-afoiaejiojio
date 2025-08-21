//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 4
#define M 4

int main() {
  int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
  int a[N][M];
  int b[N][M];
  int c[N][M];
  int d[N][M];
  int e[N][M];
  int f[N][M];
  int g[N][M];
  int h[N][M];
  int A[N][M];
  int B[N][M];
  int C[N][M];
  int D[N][M];
  int E[N][M];
  int F[N][M];
  int G[N][M];
  int H[N][M];

  srand(time(NULL));

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      a[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      b[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      c[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      d[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      e[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      f[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      g[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      h[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      A[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      B[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      C[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      D[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      E[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      F[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      G[i][j] = rand() % 100;
    }
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      H[i][j] = rand() % 100;
    }
  }

  printf("The memory game is as follows:\n");

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", a[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", b[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", d[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", e[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", f[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", g[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", h[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", A[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", B[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", C[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", D[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", E[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", F[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", G[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      printf("%d ", H[i][j]);
    }
    printf("\n");
  }

  return 0;
}