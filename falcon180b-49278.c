//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the maximum size of the matrix
#define MAX_SIZE 100

// Function to generate a random matrix
void generate_matrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    srand(time(NULL)); // Seed the random number generator with the current time

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            matrix[i][j] = rand() % 100; // Generate a random number between 0 and 99
        }
    }
}

// Function to print a matrix
void print_matrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to calculate the sum of all elements in a matrix
int sum_matrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    int sum = 0;

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            sum += matrix[i][j];
        }
    }

    return sum;
}

// Function to calculate the average of all elements in a matrix
double avg_matrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    int sum = sum_matrix(matrix);
    double avg = (double) sum / (MAX_SIZE * MAX_SIZE);

    return avg;
}

int main() {
    int matrix[MAX_SIZE][MAX_SIZE];

    // Generate a random matrix
    generate_matrix(matrix);

    // Print the matrix
    printf("Random Matrix:\n");
    print_matrix(matrix);

    // Calculate the sum of all elements in the matrix
    int sum = sum_matrix(matrix);
    printf("\nSum of all elements: %d\n", sum);

    // Calculate the average of all elements in the matrix
    double avg = avg_matrix(matrix);
    printf("Average of all elements: %.2f\n", avg);

    return 0;
}