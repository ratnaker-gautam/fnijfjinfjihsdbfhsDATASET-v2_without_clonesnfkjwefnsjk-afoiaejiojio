//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Function prototypes
void generateRandomNumbers(int *array, int size);
void performArithmeticOperations(int *array, int size);
void displayResults(int sum, float average, int max, int min);

int main() {
    int numbers[ARRAY_SIZE];
    int sum = 0, max = 0, min = 0;
    float average = 0.0f;

    // Seed the random number generator
    srand(time(NULL));

    // Step lively, folks! Let's generate some random numbers!
    generateRandomNumbers(numbers, ARRAY_SIZE);
    
    // Time for some arithmetic mayhem!
    performArithmeticOperations(numbers, ARRAY_SIZE);

    // Calculate results and display
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += numbers[i];
        if (i == 0) {
            max = numbers[i];
            min = numbers[i];
        } else {
            if (numbers[i] > max) max = numbers[i];
            if (numbers[i] < min) min = numbers[i];
        }
    }
    
    average = (float)sum / ARRAY_SIZE;

    displayResults(sum, average, max, min);

    return 0;
}

// Function to generate random numbers in the range 0-100
void generateRandomNumbers(int *array, int size) {
    printf("Generating %d random numbers...\n", size);
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 101; // Random number between 0 and 100
        printf("Number %d: %d\n", i + 1, array[i]);
    }
}

// Function to perform arithmetic operations
void performArithmeticOperations(int *array, int size) {
    printf("\nTime for some arithmetic operations!\n");
    printf("Calculating the sum and average...\n");
}

// Function to display results
void displayResults(int sum, float average, int max, int min) {
    printf("\n*** Results Summary ***\n");
    printf("Total Sum: %d\n", sum);
    printf("Average: %.2f\n", average);
    printf("Maximum Number: %d\n", max);
    printf("Minimum Number: %d\n", min);
    printf("End of calculations! Keep coding like a rockstar!\n");
}