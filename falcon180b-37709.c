//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MAX_DIGITS 1000

int main() {
    int numbers[MAX_NUMBERS];
    int current_number = 0;
    int number_count = 0;
    int digit_count = 0;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % MAX_DIGITS;
    }

    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    for (i = 0; i < MAX_NUMBERS; i++) {
        if (numbers[i] == 1) {
            current_number = 1;
            number_count = 1;
            digit_count = 0;
        } else if (numbers[i] == 0) {
            current_number = 0;
            number_count = 0;
            digit_count = 0;
        } else {
            current_number = 0;
            number_count = 0;
            digit_count = 0;
        }

        while (current_number!= numbers[i]) {
            current_number = (current_number + numbers[i]) % MAX_DIGITS;
            number_count++;
            digit_count++;
        }

        printf("%d ", number_count);
    }

    printf("\n");

    for (i = 0; i < MAX_NUMBERS; i++) {
        if (numbers[i] == 1) {
            current_number = 1;
            number_count = 1;
            digit_count = 0;
        } else if (numbers[i] == 0) {
            current_number = 0;
            number_count = 0;
            digit_count = 0;
        } else {
            current_number = 0;
            number_count = 0;
            digit_count = 0;
        }

        while (current_number!= numbers[i]) {
            current_number = (current_number + numbers[i]) % MAX_DIGITS;
            number_count++;
            digit_count++;
        }

        printf("%d ", digit_count);
    }

    printf("\n");

    return 0;
}