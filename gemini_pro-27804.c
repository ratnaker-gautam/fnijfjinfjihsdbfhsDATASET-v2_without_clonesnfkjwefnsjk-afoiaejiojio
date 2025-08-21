//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the nth Fibonacci number using a recursive approach
int fib_recursive(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fib_recursive(n - 1) + fib_recursive(n - 2);
    }
}

// Function to calculate the nth Fibonacci number using a dynamic programming approach
int fib_dp(int n) {
    int fib_seq[n + 1];
    fib_seq[0] = 0;
    fib_seq[1] = 1;
    for (int i = 2; i <= n; i++) {
        fib_seq[i] = fib_seq[i - 1] + fib_seq[i - 2];
    }
    return fib_seq[n];
}

// Function to calculate the nth Fibonacci number using a matrix exponentiation approach
int fib_matrix(int n) {
    int fib_matrix[2][2] = {{1, 1}, {1, 0}};
    int result_matrix[2][2] = {{1, 0}, {0, 1}};
    while (n > 0) {
        if (n % 2 == 1) {
            matrix_multiply(result_matrix, fib_matrix);
        }
        matrix_multiply(fib_matrix, fib_matrix);
        n /= 2;
    }
    return result_matrix[0][1];
}

// Function to multiply two 2x2 matrices
void matrix_multiply(int matrix1[2][2], int matrix2[2][2]) {
    int result_matrix[2][2];
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            result_matrix[i][j] = 0;
            for (int k = 0; k < 2; k++) {
                result_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            matrix1[i][j] = result_matrix[i][j];
        }
    }
}

int main() {
    int n;
    printf("Enter the nth Fibonacci number you want to calculate: ");
    scanf("%d", &n);

    printf("The %dth Fibonacci number using the recursive approach is: %d\n", n, fib_recursive(n));
    printf("The %dth Fibonacci number using the dynamic programming approach is: %d\n", n, fib_dp(n));
    printf("The %dth Fibonacci number using the matrix exponentiation approach is: %d\n", n, fib_matrix(n));

    return 0;
}