//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define NUM_SIDES 6

int main() {
    int dice[NUM_DICE];
    int i, j, roll, total = 0;
    char play_again;

    srand(time(NULL));

    // Roll the dice
    for (i = 0; i < NUM_DICE; i++) {
        roll = rand() % NUM_SIDES + 1;
        dice[i] = roll;
        total += roll;
    }

    // Display the result
    printf("You rolled %d dice with %d sides each:\n", NUM_DICE, NUM_SIDES);
    for (i = 0; i < NUM_DICE; i++) {
        printf("Dice %d rolled a %d\n", i + 1, dice[i]);
    }
    printf("Total: %d\n", total);

    // Ask the user if they want to play again
    printf("Do you want to roll the dice again? (y/n): ");
    scanf(" %c", &play_again);

    while (play_again == 'y' || play_again == 'Y') {
        // Roll the dice again
        for (i = 0; i < NUM_DICE; i++) {
            roll = rand() % NUM_SIDES + 1;
            dice[i] = roll;
            total += roll;
        }

        // Display the result
        printf("\n");
        printf("You rolled %d dice with %d sides each:\n", NUM_DICE, NUM_SIDES);
        for (i = 0; i < NUM_DICE; i++) {
            printf("Dice %d rolled a %d\n", i + 1, dice[i]);
        }
        printf("Total: %d\n", total);

        // Ask the user if they want to play again
        printf("Do you want to roll the dice again? (y/n): ");
        scanf(" %c", &play_again);
    }

    return 0;
}