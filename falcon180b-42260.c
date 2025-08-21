//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the matrix
#define SIZE 10

// Function to generate a random matrix
void generate_matrix(double matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

// Function to print a matrix
void print_matrix(double matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to calculate the sum of all elements in a matrix
double sum_matrix(double matrix[SIZE][SIZE]) {
    double sum = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

// Function to calculate the mean of all elements in a matrix
double mean_matrix(double matrix[SIZE][SIZE]) {
    double sum = sum_matrix(matrix);
    return sum / (SIZE * SIZE);
}

// Function to calculate the standard deviation of a matrix
double std_dev_matrix(double matrix[SIZE][SIZE]) {
    double mean = mean_matrix(matrix);
    double sum_squares = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            sum_squares += pow((matrix[i][j] - mean), 2);
        }
    }
    return sqrt(sum_squares / (SIZE * SIZE));
}

int main() {
    double matrix[SIZE][SIZE];
    generate_matrix(matrix);
    printf("Generated matrix:\n");
    print_matrix(matrix);
    printf("Sum of elements in the matrix: %lf\n", sum_matrix(matrix));
    printf("Mean of elements in the matrix: %lf\n", mean_matrix(matrix));
    printf("Standard deviation of elements in the matrix: %lf\n", std_dev_matrix(matrix));
    return 0;
}