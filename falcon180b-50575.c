//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define NUM_SIDES 6
#define TOTAL_ROLLS 10

int rollDice() {
    return rand() % NUM_SIDES + 1;
}

void printDice(int dice[NUM_DICE]) {
    for (int i = 0; i < NUM_DICE; i++) {
        printf("%d ", dice[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int total[NUM_DICE] = {0};
    int highestRoll = 0;

    for (int i = 0; i < TOTAL_ROLLS; i++) {
        int dice[NUM_DICE];
        for (int j = 0; j < NUM_DICE; j++) {
            dice[j] = rollDice();
            total[j] += dice[j];
        }

        printDice(dice);

        int maxRoll = 0;
        for (int j = 0; j < NUM_DICE; j++) {
            if (dice[j] > maxRoll) {
                maxRoll = dice[j];
            }
        }

        if (maxRoll > highestRoll) {
            highestRoll = maxRoll;
        }
    }

    printf("Total rolls:\n");
    for (int i = 0; i < NUM_DICE; i++) {
        printf("%d: %d\n", i + 1, total[i]);
    }

    printf("\nHighest roll: %d\n", highestRoll);

    return 0;
}