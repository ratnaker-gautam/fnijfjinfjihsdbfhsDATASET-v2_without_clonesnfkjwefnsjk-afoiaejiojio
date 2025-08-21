//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100

int main() {
    int numbers[MAX_NUMBERS];
    int num_of_numbers, i;

    srand(time(NULL));

    // Generate random numbers between 1 and 100
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100 + 1;
    }

    // Ask user for number of numbers to add
    printf("How many numbers would you like to add? ");
    scanf("%d", &num_of_numbers);

    // Add user's numbers to array
    for (i = 0; i < num_of_numbers; i++) {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &numbers[MAX_NUMBERS - num_of_numbers + i]);
    }

    // Sort the array in ascending order
    for (i = 0; i < MAX_NUMBERS; i++) {
        for (int j = i + 1; j < MAX_NUMBERS; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Calculate the sum, average, and standard deviation of the numbers
    int sum = 0;
    double average;
    double deviation = 0;

    for (i = 0; i < MAX_NUMBERS; i++) {
        sum += numbers[i];
    }

    average = (double)sum / MAX_NUMBERS;

    for (i = 0; i < MAX_NUMBERS; i++) {
        deviation += pow((numbers[i] - average), 2);
    }

    deviation = sqrt(deviation / MAX_NUMBERS);

    // Print the results
    printf("\nThe sum of the numbers is: %d\n", sum);
    printf("The average of the numbers is: %.2f\n", average);
    printf("The standard deviation of the numbers is: %.2f\n", deviation);

    return 0;
}