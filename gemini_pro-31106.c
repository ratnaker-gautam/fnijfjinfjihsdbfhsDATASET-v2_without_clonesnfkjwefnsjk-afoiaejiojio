//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides for each die
#define D4_SIDES 4
#define D6_SIDES 6
#define D8_SIDES 8
#define D10_SIDES 10
#define D12_SIDES 12
#define D20_SIDES 20

// Define the possible dice types
typedef enum {
    D4,
    D6,
    D8,
    D10,
    D12,
    D20
} die_type;

// Roll a single die of the given type
int roll_die(die_type die) {
    // Get the number of sides for the die
    int sides;
    switch (die) {
        case D4:
            sides = D4_SIDES;
            break;
        case D6:
            sides = D6_SIDES;
            break;
        case D8:
            sides = D8_SIDES;
            break;
        case D10:
            sides = D10_SIDES;
            break;
        case D12:
            sides = D12_SIDES;
            break;
        case D20:
            sides = D20_SIDES;
            break;
        default:
            sides = 0; // This should never happen
            break;
    }

    // Roll the die and return the result
    return (rand() % sides) + 1;
}

// Roll a set of dice and print the results
void roll_dice(die_type* dice, int num_dice) {
    // Roll each die and print the result
    for (int i = 0; i < num_dice; i++) {
        int result = roll_die(dice[i]);
        printf("%d ", result);
    }

    // Print a newline character to separate the results from the next set of rolls
    printf("\n");
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of dice types to roll
    die_type dice[] = {D4, D6, D8, D10, D12, D20};

    // Roll the dice 10 times
    for (int i = 0; i < 10; i++) {
        roll_dice(dice, sizeof(dice) / sizeof(die_type));
    }

    return 0;
}