//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIDES 6

int main() {
    int dice[SIDES];
    int roll;
    int i;
    int sum = 0;
    int max_sum = 0;
    int max_index = 0;
    int min_sum = 999;
    int min_index = 0;
    int num_rolls = 0;

    srand(time(NULL));

    for (i = 0; i < SIDES; i++) {
        dice[i] = rand() % SIDES + 1;
    }

    printf("Initial dice values:\n");
    for (i = 0; i < SIDES; i++) {
        printf("%d\n", dice[i]);
    }

    while (1) {
        printf("Enter number of rolls (0 to exit): ");
        scanf("%d", &num_rolls);

        if (num_rolls == 0) {
            break;
        }

        for (i = 0; i < num_rolls; i++) {
            roll = rand() % SIDES + 1;
            sum += roll;

            if (roll > max_sum) {
                max_sum = roll;
                max_index = i;
            }

            if (roll < min_sum) {
                min_sum = roll;
                min_index = i;
            }
        }

        printf("Rolls:\n");
        for (i = 0; i < num_rolls; i++) {
            printf("%d\n", roll);
        }

        printf("Sum: %d\n", sum);
        printf("Max roll: %d (roll %d)\n", max_sum, max_index + 1);
        printf("Min roll: %d (roll %d)\n\n", min_sum, min_index + 1);

        num_rolls = 0;
    }

    return 0;
}