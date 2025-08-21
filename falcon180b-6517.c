//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MIN_NUMBER 1
#define MAX_NUMBER 100

int main() {
    int numbers[MAX_NUMBERS];
    int num_of_numbers;
    int sum = 0;
    int average;
    int min_num, max_num;
    int i;
    int random_number;

    srand(time(NULL));

    // Generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        random_number = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
        numbers[i] = random_number;
    }

    // Print the random numbers
    printf("Random numbers:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Calculate the sum, average, min and max numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        sum += numbers[i];
    }
    average = sum / MAX_NUMBERS;
    min_num = numbers[0];
    max_num = numbers[0];
    for (i = 1; i < MAX_NUMBERS; i++) {
        if (numbers[i] < min_num) {
            min_num = numbers[i];
        }
        if (numbers[i] > max_num) {
            max_num = numbers[i];
        }
    }

    // Print the results
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", (double)average / MAX_NUMBERS);
    printf("Minimum number: %d\n", min_num);
    printf("Maximum number: %d\n", max_num);

    return 0;
}