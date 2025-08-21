//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides on each die
#define NUM_SIDES 6

// Define the size of the dice array
#define DICE_SIZE (NUM_SIDES + 1)

// Define the structure for a single die roll
typedef struct {
    int sides[NUM_SIDES];
    int total;
} DieRoll;

// Function to initialize a single die roll
void initialize_roll(DieRoll *roll) {
    // Initialize each side of the die with a value from 1 to NUM_SIDES
    for (int i = 0; i < NUM_SIDES; i++) {
        roll->sides[i] = i + 1;
    }

    // Set the total to zero
    roll->total = 0;
}

// Function to roll a single die and update its total
void roll_die(DieRoll *roll) {
    // Generate a random number between 0 and NUM_SIDES-1
    roll->total += (rand() % NUM_SIDES) + 1;
}

// Function to roll multiple dice and store the results in an array
void roll_dice(int num_dice, DieRoll dice[]) {
    for (int i = 0; i < num_dice; i++) {
        initialize_roll(&dice[i]);
        roll_die(&dice[i]);
    }
}

// Function to print out the results of rolling the dice
void print_results(int num_dice, DieRoll dice[]) {
    printf("Rolling %d dice...\n", num_dice);

    for (int i = 0; i < num_dice; i++) {
        printf("Die %d: ", i + 1);
        for (int j = 0; j < NUM_SIDES; j++) {
            printf(" %d", dice[i].sides[j]);
        }
        printf(" -> Rolled a %d\n", dice[i].total);

        // Check for critical success or failure
        if (dice[i].total == NUM_SIDES * 2) {
            printf("CRITICAL SUCCESS!\n");
        } else if (dice[i].total == 1) {
            printf("CRITICAL FAILURE!\n");
        }
    }
}

// Main function
int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Define the number of dice to roll and the number of times to roll each die
    int num_dice = 3;
    int num_rolls = 5;

    // Allocate memory for the dice array
    DieRoll dice[num_dice];

    // Roll the dice and print out the results
    roll_dice(num_dice, dice);
    print_results(num_dice, dice);

    return 0;
}