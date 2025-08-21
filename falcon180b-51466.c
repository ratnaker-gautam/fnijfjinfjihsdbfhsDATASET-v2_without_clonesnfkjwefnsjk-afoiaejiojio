//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MIN_NUMBER 1
#define MAX_NUMBER 1000

int main() {
    int numbers[MAX_NUMBERS];
    int num_numbers;
    int sum = 0;
    int average;
    int min_num;
    int max_num;
    int count = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
    }

    num_numbers = rand() % MAX_NUMBERS + 1;

    printf("Generated %d random numbers between %d and %d:\n", num_numbers, MIN_NUMBER, MAX_NUMBER);

    for (int i = 0; i < num_numbers; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    for (int i = 0; i < num_numbers; i++) {
        sum += numbers[i];
    }

    average = sum / num_numbers;

    min_num = numbers[0];
    max_num = numbers[0];

    for (int i = 1; i < num_numbers; i++) {
        if (numbers[i] < min_num) {
            min_num = numbers[i];
        }
        if (numbers[i] > max_num) {
            max_num = numbers[i];
        }
    }

    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", (float)average / num_numbers);
    printf("Minimum: %d\n", min_num);
    printf("Maximum: %d\n", max_num);

    return 0;
}