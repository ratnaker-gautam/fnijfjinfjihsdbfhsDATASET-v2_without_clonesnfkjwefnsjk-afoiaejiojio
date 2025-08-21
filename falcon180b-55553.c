//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define MAX_ROLLS 1000

int main() {
    int rolls[NUM_DICE];
    int i, j;
    int totalRolls = 0;
    int totalValue = 0;
    int maxValue = 0;
    int minValue = 999;
    int maxIndex = 0;
    int minIndex = 0;
    int maxRolls = 0;
    int minRolls = MAX_ROLLS;
    srand(time(NULL));

    for (i = 0; i < NUM_DICE; i++) {
        rolls[i] = rand() % 6 + 1;
        totalValue += rolls[i];
    }

    printf("Initial roll: ");
    for (i = 0; i < NUM_DICE; i++) {
        printf("%d ", rolls[i]);
        if (i < NUM_DICE - 1)
            printf("+ ");
    }
    printf("\nTotal value: %d\n", totalValue);

    while (totalRolls < MAX_ROLLS) {
        totalRolls++;
        for (i = 0; i < NUM_DICE; i++) {
            rolls[i] = rand() % 6 + 1;
            totalValue += rolls[i];
        }
        if (totalRolls == 1) {
            maxValue = totalValue;
            minValue = totalValue;
            maxIndex = 0;
            minIndex = 0;
        } else if (totalValue > maxValue) {
            maxValue = totalValue;
            maxIndex = totalRolls - 1;
        } else if (totalValue < minValue) {
            minValue = totalValue;
            minIndex = totalRolls - 1;
        }
        if (totalRolls == MAX_ROLLS) {
            printf("Final roll: ");
            for (i = 0; i < NUM_DICE; i++) {
                printf("%d ", rolls[i]);
                if (i < NUM_DICE - 1)
                    printf("+ ");
            }
            printf("\n");
            printf("Max value: %d (roll %d)\n", maxValue, maxIndex + 1);
            printf("Min value: %d (roll %d)\n", minValue, minIndex + 1);
            printf("Average value: %.2f\n", (double)totalValue / MAX_ROLLS);
            printf("Number of rolls: %d\n", MAX_ROLLS);
        }
    }

    return 0;
}