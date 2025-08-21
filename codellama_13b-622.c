//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: single-threaded
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>

  #define N 10

  void print_matrix(int A[N][N]) {
      for (int i = 0; i < N; i++) {
          for (int j = 0; j < N; j++) {
              printf("%d ", A[i][j]);
          }
          printf("\n");
      }
  }

  void matrix_add(int A[N][N], int B[N][N], int C[N][N]) {
      for (int i = 0; i < N; i++) {
          for (int j = 0; j < N; j++) {
              C[i][j] = A[i][j] + B[i][j];
          }
      }
  }

  void matrix_sub(int A[N][N], int B[N][N], int C[N][N]) {
      for (int i = 0; i < N; i++) {
          for (int j = 0; j < N; j++) {
              C[i][j] = A[i][j] - B[i][j];
          }
      }
  }

  void matrix_mul(int A[N][N], int B[N][N], int C[N][N]) {
      for (int i = 0; i < N; i++) {
          for (int j = 0; j < N; j++) {
              C[i][j] = 0;
              for (int k = 0; k < N; k++) {
                  C[i][j] += A[i][k] * B[k][j];
              }
          }
      }
  }

  int main() {
      int A[N][N];
      int B[N][N];
      int C[N][N];

      srand(time(NULL));

      for (int i = 0; i < N; i++) {
          for (int j = 0; j < N; j++) {
              A[i][j] = rand() % 10;
              B[i][j] = rand() % 10;
          }
      }

      printf("Matrix A:\n");
      print_matrix(A);
      printf("Matrix B:\n");
      print_matrix(B);

      matrix_add(A, B, C);
      printf("Matrix C (A + B):\n");
      print_matrix(C);

      matrix_sub(A, B, C);
      printf("Matrix C (A - B):\n");
      print_matrix(C);

      matrix_mul(A, B, C);
      printf("Matrix C (A * B):\n");
      print_matrix(C);

      return 0;
  }