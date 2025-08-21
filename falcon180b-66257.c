//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define DICE_SIDES 6

int rollDice(void);
void printDice(int dice[NUM_DICE]);

int main(void) {
    int dice[NUM_DICE];
    int total = 0;
    int i;

    printf("Welcome to the Sherlock Holmes Dice Roller!\n");
    printf("Rolling %d dice with %d sides each...\n", NUM_DICE, DICE_SIDES);

    for (i = 0; i < NUM_DICE; i++) {
        dice[i] = rollDice();
        total += dice[i];
    }

    printf("\nYour total roll is: %d\n", total);
    printDice(dice);

    return 0;
}

int rollDice(void) {
    int diceValue;
    srand(time(NULL));
    diceValue = rand() % DICE_SIDES + 1;
    return diceValue;
}

void printDice(int dice[NUM_DICE]) {
    int i, j;

    for (i = 0; i < NUM_DICE; i++) {
        for (j = 0; j < DICE_SIDES; j++) {
            if (dice[i] == j + 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}