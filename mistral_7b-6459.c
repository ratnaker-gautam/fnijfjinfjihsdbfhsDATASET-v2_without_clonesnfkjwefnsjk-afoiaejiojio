//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE 50 // Maximum number of Fibonacci sequence elements to calculate and display
#define BUFFER_SIZE 1024 // Buffer size for input string

// Function to calculate nth Fibonacci number using matrix exponentiation method
long long fibonacci(int n) {
    long long matrix[2][2] = {{1, 1}, {1, 0}};
    long long result[2][2];

    if (n == 0)
        return 0;

    if (n == 1)
        return 1;

    pow_matrix(matrix, n - 1, result);
    return result[0][0];
}

// Recursive helper function for matrix power calculation
void pow_matrix(long long matrix[2][2], int n, long long result[2][2]) {
    if (n == 0) {
        result[0][0] = 1;
        result[0][1] = 0;
        result[1][0] = 0;
        result[1][1] = 1;
        return;
    }

    long long temp[2][2];

    pow_matrix(matrix, n / 2, temp);
    multiply_matrices(temp, temp, result);

    if (n % 2 == 1)
        multiply_matrices(matrix, result, result);
}

// Function to multiply two matrices
void multiply_matrices(long long a[2][2], long long b[2][2], long long c[2][2]) {
    long long sum = 0;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                sum += a[i][k] * b[k][j];
            }
            c[i][j] = sum;
            sum = 0;
        }
    }
}

// Function to read input number from user
void read_input(char str[BUFFER_SIZE], int* n) {
    printf("Enter the number of Fibonacci sequence elements to calculate: ");
    fgets(str, BUFFER_SIZE, stdin);
    str[strcspn(str, "\n")] = '\0';
    *n = atoi(str);
}

// Main function
int main() {
    char input_str[BUFFER_SIZE];
    int sequence_length;
    clock_t start, end;
    double elapsed_time;
    long long fib_sequence[MAX_SEQUENCE];
    long long total_sum = 0;

    start = clock();

    read_input(input_str, &sequence_length);

    if (sequence_length > MAX_SEQUENCE) {
        printf("Error: Number of sequence elements is too large.\n");
        return 1;
    }

    printf("Calculating Fibonacci sequence with %d elements:\n", sequence_length);

    fib_sequence[0] = 0;
    fib_sequence[1] = 1;

    for (int i = 2; i < sequence_length; i++) {
        fib_sequence[i] = fibonacci(i);
        total_sum += fib_sequence[i];
    }

    printf("Fibonacci sequence: ");
    for (int i = 0; i < sequence_length; i++) {
        printf("%lld ", fib_sequence[i]);
    }

    printf("\nTotal sum: %lld\n", total_sum);

    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Calculation time: %.9f seconds\n", elapsed_time);

    return 0;
}