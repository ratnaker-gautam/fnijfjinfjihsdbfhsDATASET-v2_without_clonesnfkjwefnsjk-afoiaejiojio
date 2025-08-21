//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main() {
  int n, m, i, j, k, l;
  scanf("Enter the dimensions of the matrix (n x m): ", &n, &m);
  printf("Enter the elements of the matrix (n x m): ");
  int **a = (int **)malloc(n * sizeof(int *)), *b = (int *)malloc(m * sizeof(int));
  for (i = 0; i < n; i++) {
    a[i] = (int *)malloc(m * sizeof(int));
  }
  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      scanf("%d ", &a[i][j]);
    }
  }

  printf("Enter the number of operations: ");
  scanf("%d ", &k);
  for (i = 0; i < k; i++) {
    printf("Enter the operation type (add, subtract, multiply, divide): ");
    char op;
    scanf(" %c ", &op);
    switch (op) {
      case 'a':
        printf("Enter the matrix b (m x 1): ");
        for (j = 0; j < m; j++) {
          scanf("%d ", &b[j]);
        }
        for (l = 0; l < n; l++) {
          for (j = 0; j < m; j++) {
            a[l][j] += b[j];
          }
        }
        break;
      case 's':
        printf("Enter the matrix b (m x 1): ");
        for (j = 0; j < m; j++) {
          scanf("%d ", &b[j]);
        }
        for (l = 0; l < n; l++) {
          for (j = 0; j < m; j++) {
            a[l][j] -= b[j];
          }
        }
        break;
      case 'm':
        printf("Enter the matrix b (m x 1): ");
        for (j = 0; j < m; j++) {
          scanf("%d ", &b[j]);
        }
        for (l = 0; l < n; l++) {
          for (j = 0; j < m; j++) {
            a[l][j] *= b[j];
          }
        }
        break;
      case 'd':
        printf("Enter the matrix b (m x 1): ");
        for (j = 0; j < m; j++) {
          scanf("%d ", &b[j]);
        }
        for (l = 0; l < n; l++) {
          for (j = 0; j < m; j++) {
            a[l][j] /= b[j];
          }
        }
        break;
    }
  }

  printf("The resulting matrix is: ");
  for (i = 0; i < n; i++) {
    for (j = 0; j < m; j++) {
      printf("%d ", a[i][j]);
    }
    printf("\n");
  }

  free(a);
  free(b);

  return 0;
}