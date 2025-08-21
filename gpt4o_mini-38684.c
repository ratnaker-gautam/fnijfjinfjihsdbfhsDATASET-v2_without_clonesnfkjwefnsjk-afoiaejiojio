//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STRING_LENGTH 256
#define MAX_MATRIX_SIZE 10

// Function to calculate entropy of a string
double calculate_entropy(const char *str) {
    int char_count[256] = {0};
    double entropy = 0.0;
    int len = strlen(str);
    
    // Count occurrences of each character
    for (int i = 0; i < len; i++) {
        char_count[(unsigned char)str[i]]++;
    }

    // Calculate entropy
    for (int i = 0; i < 256; i++) {
        if (char_count[i] > 0) {
            double probability = (double)char_count[i] / len;
            entropy -= probability * log2(probability);
        }
    }

    return entropy;
}

// Function to create and fill a matrix
void fill_matrix(int matrix[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = rand() % 10; // Fill with random numbers 0-9
        }
    }
}

// Function to print a matrix
void print_matrix(int matrix[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to calculate the sum of two matrices
void sum_matrices(int A[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE], int B[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE], int result[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = A[i][j] + B[i][j];
        }
    }
}

int main() {
    // Demonstrating entropy calculation
    char input_string[MAX_STRING_LENGTH];
    printf("Enter a string to calculate its entropy: ");
    fgets(input_string, MAX_STRING_LENGTH, stdin);
    input_string[strcspn(input_string, "\n")] = 0; // Remove newline character

    double entropy = calculate_entropy(input_string);
    printf("Entropy of the string \"%s\": %.4f bits\n", input_string, entropy);

    // Working with matrices
    int size;
    printf("Enter the size of the matrix (max %d): ", MAX_MATRIX_SIZE);
    scanf("%d", &size);
    if (size > MAX_MATRIX_SIZE) {
        printf("Size exceeds maximum matrix size!\n");
        return 1;
    }

    int A[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE];
    int B[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE];
    int sum[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE];

    // Fill matrices A and B
    printf("Filling matrix A...\n");
    fill_matrix(A, size);
    print_matrix(A, size);

    printf("Filling matrix B...\n");
    fill_matrix(B, size);
    print_matrix(B, size);

    // Calculate the sum of matrices A and B
    sum_matrices(A, B, sum, size);
    printf("Sum of matrix A and B:\n");
    print_matrix(sum, size);

    return 0;
}