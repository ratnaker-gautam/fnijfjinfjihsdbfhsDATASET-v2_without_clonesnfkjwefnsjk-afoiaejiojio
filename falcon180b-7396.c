//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 100

int main() {
    int i, j, n, sum = 0;
    float avg, deviation;
    double variance;
    char choice;

    // Generating a random array of integers
    srand(time(NULL));
    int arr[MAX];
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    // Displaying the array
    printf("Random array of integers:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    // Calculating the sum of the array
    for (i = 0; i < MAX; i++) {
        sum += arr[i];
    }
    avg = (float) sum / MAX;

    // Calculating the deviation of the array
    for (i = 0; i < MAX; i++) {
        deviation += pow((arr[i] - avg), 2);
    }
    deviation = sqrt(deviation / MAX);

    // Displaying the results
    printf("Sum of the array: %d\n", sum);
    printf("Average of the array: %.2f\n", avg);
    printf("Deviation of the array: %.2f\n", deviation);

    // Asking the user if they want to calculate the variance
    printf("Do you want to calculate the variance? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        variance = deviation * deviation;
        printf("Variance of the array: %.2f\n", variance);
    }

    return 0;
}