//Falcon-180B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10

// Function to generate random data
void generate_data(int data[][NUM_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            data[i][j] = rand() % 100;
        }
    }
}

// Function to print the data
void print_data(int data[][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", data[i][j]);
        }
        printf("\n");
    }
}

// Function to calculate the mean of a column
double calculate_mean(int data[][NUM_COLS], int col) {
    double sum = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        sum += data[i][col];
    }
    return sum / NUM_ROWS;
}

int main() {
    int data[NUM_ROWS][NUM_COLS];
    generate_data(data);
    printf("Original Data:\n");
    print_data(data);

    double mean1 = calculate_mean(data, 0);
    double mean2 = calculate_mean(data, 1);

    printf("Mean of Column 1: %.2f\n", mean1);
    printf("Mean of Column 2: %.2f\n", mean2);

    return 0;
}