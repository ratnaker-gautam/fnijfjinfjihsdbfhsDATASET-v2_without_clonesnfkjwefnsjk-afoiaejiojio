//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MIN_NUMBER 1
#define MAX_NUMBER 100

int main() {
    int numbers[MAX_NUMBERS];
    int num_numbers = 0;
    int last_number = 0;
    int next_number = 1;
    int i;

    srand(time(NULL));

    // Generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
    }

    // Sort the numbers in ascending order
    for (i = 0; i < MAX_NUMBERS - 1; i++) {
        for (int j = i + 1; j < MAX_NUMBERS; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Print the sorted numbers
    printf("Sorted numbers:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Generate Fibonacci sequence
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (numbers[i] == last_number + next_number) {
            num_numbers++;
        } else {
            if (num_numbers > 0) {
                printf("Fibonacci sequence of length %d:\n", num_numbers);
                for (int j = i - num_numbers + 1; j <= i; j++) {
                    printf("%d ", numbers[j]);
                }
                printf("\n");
                num_numbers = 0;
            }
            last_number = numbers[i];
            next_number = last_number + next_number;
        }
    }

    return 0;
}