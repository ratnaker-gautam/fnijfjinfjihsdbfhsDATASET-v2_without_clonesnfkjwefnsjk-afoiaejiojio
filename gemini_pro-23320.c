//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: modular
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_NUM_DICE 100
#define MAX_SIDES_PER_DIE 100

typedef struct _die_s {
    int num_sides;
    int value;
} die_t;

typedef struct _dice_roller_s {
    int num_dice;
    die_t dice[MAX_NUM_DICE];
    int total_value;
} dice_roller_t;

bool init_dice_roller(dice_roller_t *roller, int num_dice, int dice_sides[]) {
    if (num_dice > MAX_NUM_DICE) {
        return false;
    }

    roller->num_dice = num_dice;
    for (int i = 0; i < num_dice; i++) {
        roller->dice[i].num_sides = dice_sides[i];
        roller->dice[i].value = 0;
    }

    return true;
}

static int roll_die(die_t *die) {
    return rand() % die->num_sides + 1;
}

void roll_dice(dice_roller_t *roller) {
    for (int i = 0; i < roller->num_dice; i++) {
        roller->dice[i].value = roll_die(&roller->dice[i]);
    }
}

int get_total_value(dice_roller_t *roller) {
    int total = 0;
    for (int i = 0; i < roller->num_dice; i++) {
        total += roller->dice[i].value;
    }

    return total;
}

void print_dice_roller(dice_roller_t *roller) {
    printf("Dice Roller:\n");
    printf("Number of dice: %d\n", roller->num_dice);
    for (int i = 0; i < roller->num_dice; i++) {
        printf("Die %d:\n", i + 1);
        printf("\tNumber of sides: %d\n", roller->dice[i].num_sides);
        printf("\tValue: %d\n", roller->dice[i].value);
    }
    printf("Total value: %d\n", roller->total_value);
}


int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a dice roller with 3 dice with 6, 8, and 10 sides, respectively
    int dice_sides[] = {6, 8, 10};
    dice_roller_t roller;
    if (!init_dice_roller(&roller, 3, dice_sides)) {
        printf("Error: Too many dice specified.\n");
        return EXIT_FAILURE;
    }


    // Roll the dice
    roll_dice(&roller);

    // Get the total value of the dice
    roller.total_value = get_total_value(&roller);

    // Print the dice roller
    print_dice_roller(&roller);

    return EXIT_SUCCESS;
}