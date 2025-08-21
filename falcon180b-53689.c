//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIMENSION 100
#define MAX_PROBABILITY 100

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a 2D array
void print_array(int arr[MAX_DIMENSION][MAX_DIMENSION]) {
    int i, j;
    for (i = 0; i < MAX_DIMENSION; i++) {
        for (j = 0; j < MAX_DIMENSION; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

// Function to calculate the probability of an alien invasion
int calculate_probability(int arr[MAX_DIMENSION][MAX_DIMENSION]) {
    int i, j;
    int count = 0;

    for (i = 0; i < MAX_DIMENSION; i++) {
        for (j = 0; j < MAX_DIMENSION; j++) {
            if (arr[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

// Function to initialize the 2D array with random numbers between 0 and 1
void initialize_array(int arr[MAX_DIMENSION][MAX_DIMENSION]) {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < MAX_DIMENSION; i++) {
        for (j = 0; j < MAX_DIMENSION; j++) {
            arr[i][j] = rand_range(0, 1);
        }
    }
}

// Main function
int main() {
    int arr[MAX_DIMENSION][MAX_DIMENSION];
    int probability;

    initialize_array(arr); // Initialize the array with random numbers

    print_array(arr); // Print the array

    probability = calculate_probability(arr); // Calculate the probability of an alien invasion

    printf("The probability of an alien invasion is %d\n", probability);

    return 0;
}