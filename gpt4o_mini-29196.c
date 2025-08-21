//GPT-4o-mini DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5

void initialize_matrix(int matrix[SIZE][SIZE]);
void print_matrix(int matrix[SIZE][SIZE]);
void rotate_matrix(int matrix[SIZE][SIZE]);
void swap_corner_elements(int matrix[SIZE][SIZE]);
void perform_exit_sequence(int num);

int main() {
    srand(time(NULL)); // Seed for randomness
    int matrix[SIZE][SIZE];

    initialize_matrix(matrix);
    printf("Original Matrix:\n");
    print_matrix(matrix);

    rotate_matrix(matrix);
    printf("\nRotated Matrix:\n");
    print_matrix(matrix);

    swap_corner_elements(matrix);
    printf("\nMatrix after swapping corners:\n");
    print_matrix(matrix);

    printf("\nMind-bending sequence initiated...\n");
    perform_exit_sequence(5); // Initiate the mind-bending exit sequence

    return 0;
}

void initialize_matrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 100; // Fill with random numbers 0-99
        }
    }
}

void print_matrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void rotate_matrix(int matrix[SIZE][SIZE]) {
    int temp[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            temp[j][SIZE - 1 - i] = matrix[i][j]; // Rotate 90 degrees
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = temp[i][j];
        }
    }
}

void swap_corner_elements(int matrix[SIZE][SIZE]) {
    int temp = matrix[0][0];
    matrix[0][0] = matrix[SIZE - 1][SIZE - 1];
    matrix[SIZE - 1][SIZE - 1] = temp;

    temp = matrix[0][SIZE - 1];
    matrix[0][SIZE - 1] = matrix[SIZE - 1][0];
    matrix[SIZE - 1][0] = temp;
}

void perform_exit_sequence(int num) {
    for (int i = 1; i <= num; i++) {
        printf("Sequence part %d: ", i);
        for (int j = 0; j < 10; j++) {
            printf("%d ", (i * j) % 7); // A bizarre number sequence
        }
        printf("|\n");
        for (volatile int k = 0; k < 100000000; k++); // Delay
    }

    printf("Matrix reset begins...\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i == j) {
                printf("Reset %d at [%d][%d]\n", i + j, i, j);
            }
        }
    }
    printf("Ending sequence...\n");
    exit(0); // Leave this reality
}