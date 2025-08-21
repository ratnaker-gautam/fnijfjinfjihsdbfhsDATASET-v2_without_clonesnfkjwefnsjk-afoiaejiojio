//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: happy
#include <stdio.h>
#include <time.h>

int main() {
    srand(time(NULL));

    // Create a happy array of 100 random numbers
    int happyArray[100];
    for (int i = 0; i < 100; i++) {
        happyArray[i] = rand() % 100;
    }

    // Print the happy array
    printf("Here is a happy array of 100 random numbers:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", happyArray[i]);
    }
    printf("\n");

    // Calculate the sum of the happy array
    int happySum = 0;
    for (int i = 0; i < 100; i++) {
        happySum += happyArray[i];
    }

    // Print the happy sum
    printf("The sum of the happy array is: %d\n", happySum);

    // Calculate the average of the happy array
    double happyAverage = (double)happySum / 100;

    // Print the happy average
    printf("The average of the happy array is: %.2f\n", happyAverage);

    // Find the maximum value in the happy array
    int happyMax = happyArray[0];
    for (int i = 1; i < 100; i++) {
        if (happyArray[i] > happyMax) {
            happyMax = happyArray[i];
        }
    }

    // Print the happy maximum
    printf("The maximum value in the happy array is: %d\n", happyMax);

    // Find the minimum value in the happy array
    int happyMin = happyArray[0];
    for (int i = 1; i < 100; i++) {
        if (happyArray[i] < happyMin) {
            happyMin = happyArray[i];
        }
    }

    // Print the happy minimum
    printf("The minimum value in the happy array is: %d\n", happyMin);

    return 0;
}