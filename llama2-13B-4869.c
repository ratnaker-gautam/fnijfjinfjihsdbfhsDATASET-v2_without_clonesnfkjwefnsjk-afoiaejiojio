//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_VALUE -100
#define MAX_VALUE 100

int main() {
    int rolls = 0;
    int sum = 0;
    int max_roll = 0;
    int min_roll = 100;

    srand(time(NULL));

    while (rolls < 100) {
        rolls++;

        int roll = rand() % MAX_VALUE + MIN_VALUE;

        if (roll > max_roll) {
            max_roll = roll;
        }

        if (roll < min_roll) {
            min_roll = roll;
        }

        sum += roll;

        if (roll == 0) {
            printf("Rolling a zero! :O\n");
            break;
        }

        if (roll == MAX_VALUE) {
            printf("Rolling a max! :D\n");
            break;
        }

        if (roll == MIN_VALUE) {
            printf("Rolling a min! :(\n");
            break;
        }
    }

    printf("Rolled %d times, sum = %d, max = %d, min = %d\n", rolls, sum, max_roll, min_roll);

    return 0;
}