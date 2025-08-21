//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100

int main() {
    int numbers[MAX_NUMBERS];
    int num_count = 0;
    int i, j, k;
    int sum = 0;
    int avg;
    int highest_num = 0;
    int lowest_num = 1000000;
    int highest_index = 0;
    int lowest_index = 0;
    int highest_sum = 0;
    int lowest_sum = 0;

    // Generate random numbers between 1 and 1000
    srand(time(0));
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 1000 + 1;
        sum += numbers[i];
    }

    // Find highest and lowest numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (numbers[i] > highest_num) {
            highest_num = numbers[i];
            highest_index = i;
        }
        if (numbers[i] < lowest_num) {
            lowest_num = numbers[i];
            lowest_index = i;
        }
    }

    // Calculate average
    avg = sum / MAX_NUMBERS;

    // Calculate highest and lowest sums
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (numbers[i] > highest_sum) {
            highest_sum = numbers[i];
        }
        if (numbers[i] < lowest_sum) {
            lowest_sum = numbers[i];
        }
    }

    // Print results
    printf("Random numbers between 1 and 1000:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", avg);

    printf("Highest number: %d at index %d\n", highest_num, highest_index);
    printf("Lowest number: %d at index %d\n", lowest_num, lowest_index);

    printf("Highest sum: %d\n", highest_sum);
    printf("Lowest sum: %d\n", lowest_sum);

    return 0;
}