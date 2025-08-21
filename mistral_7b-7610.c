//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SIDES 6
#define NUM_DICE 3

void roll_dice(int *dice, const char *name) {
    for (int i = 0; i < NUM_DICE; ++i) {
        dice[i] = rand() % NUM_SIDES + 1;
    }
    printf("%s, you rolled:\n", name);
    for (int i = 0; i < NUM_DICE; ++i) {
        printf("Dice %d: %d\n", i + 1, dice[i]);
    }
}

int main() {
    srand(time(NULL));
    int my_dice[NUM_DICE];

    printf("Welcome, brave adventurer, to the mystical realm\n");
    printf("of the Dice Roller! Here, we shall test your courage\n");
    printf("and your luck with a roll of the dice.\n");

    roll_dice(my_dice, "You");

    int total = 0;
    for (int i = 0; i < NUM_DICE; ++i) {
        total += my_dice[i];
    }

    printf("Your total is: %d\n", total);

    if (total < 7) {
        printf("Alas, your roll was not sufficient.\n");
        printf("You must roll again.\n");
        roll_dice(my_dice, "You");
        total = 0;
        for (int i = 0; i < NUM_DICE; ++i) {
            total += my_dice[i];
        }
    }

    printf("Your total is now: %d\n", total);

    if (total >= 7) {
        printf("Bravo, %s! Your courage and luck have served you well.\n", "You");
    }

    return 0;
}