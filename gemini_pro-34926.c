//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DICE 10
#define MAX_SIDES 20

struct die {
    int sides;
    int value;
};

struct dice_roller {
    struct die dice[MAX_DICE];
    int num_dice;
};

void roll_dice(struct dice_roller *roller) {
    for (int i = 0; i < roller->num_dice; i++) {
        roller->dice[i].value = (rand() % roller->dice[i].sides) + 1;
    }
}

void print_dice(struct dice_roller *roller) {
    for (int i = 0; i < roller->num_dice; i++) {
        printf("%d ", roller->dice[i].value);
    }
    printf("\n");
}

int main() {
    struct dice_roller roller;

    // Initialize the dice roller.
    roller.num_dice = 0;

    // Add dice to the roller.
    for (int i = 0; i < MAX_DICE; i++) {
        roller.dice[i].sides = (rand() % MAX_SIDES) + 1;
        roller.num_dice++;
    }

    // Roll the dice.
    roll_dice(&roller);

    // Print the dice.
    print_dice(&roller);

    return 0;
}