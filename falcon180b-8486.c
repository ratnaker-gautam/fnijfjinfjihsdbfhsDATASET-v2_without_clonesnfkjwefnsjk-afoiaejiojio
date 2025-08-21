//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBERS 1000
#define MAX_NUM_DIGITS 10

int main() {
    int num_digits;
    int num_numbers;
    int i, j;
    int numbers[MAX_NUMBERS];

    // Ask user for number of digits
    printf("Enter the number of digits: ");
    scanf("%d", &num_digits);

    // Ask user for number of numbers
    printf("Enter the number of numbers: ");
    scanf("%d", &num_numbers);

    // Generate random numbers
    srand(time(NULL));
    for (i = 0; i < num_numbers; i++) {
        numbers[i] = rand() % (int)pow(10, num_digits) + 1;
    }

    // Find the average
    double sum = 0;
    for (i = 0; i < num_numbers; i++) {
        sum += numbers[i];
    }
    double average = sum / num_numbers;

    // Find the standard deviation
    double variance_sum = 0;
    for (i = 0; i < num_numbers; i++) {
        variance_sum += pow((numbers[i] - average), 2);
    }
    double variance = variance_sum / num_numbers;
    double std_deviation = sqrt(variance);

    // Print results
    printf("Random numbers:\n");
    for (i = 0; i < num_numbers; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    printf("Average: %.2f\n", average);
    printf("Standard deviation: %.2f\n", std_deviation);

    return 0;
}