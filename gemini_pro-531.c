//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 100

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of random numbers
    int numbers[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        numbers[i] = rand() % 100;
    }

    // Print the array of random numbers
    printf("The original array of random numbers:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Calculate the sum of the numbers in the array
    int sum = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        sum += numbers[i];
    }

    // Calculate the average of the numbers in the array
    float average = (float)sum / MAX_SIZE;

    // Print the sum and average
    printf("The sum of the numbers in the array: %d\n", sum);
    printf("The average of the numbers in the array: %.2f\n", average);

    // Find the maximum and minimum numbers in the array
    int max = numbers[0];
    int min = numbers[0];
    for (int i = 1; i < MAX_SIZE; i++) {
        if (numbers[i] > max) {
            max = numbers[i];
        }
        if (numbers[i] < min) {
            min = numbers[i];
        }
    }

    // Print the maximum and minimum numbers
    printf("The maximum number in the array: %d\n", max);
    printf("The minimum number in the array: %d\n", min);

    return 0;
}