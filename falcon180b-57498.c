//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of sides for the dice
#define MAX_SIDES 1000

// Define the number of dice to roll
#define NUM_DICE 3

// Define the number of rolls to perform
#define NUM_ROLLS 10

// Function to roll a single die
int roll_die(int sides) {
    return rand() % sides + 1;
}

// Function to roll multiple dice
void roll_dice(int num_dice, int sides) {
    int i;
    for (i = 0; i < num_dice; i++) {
        printf("%d ", roll_die(sides));
    }
    printf("\n");
}

int main() {
    int i, j, k, num_dice_rolled = 0;
    int total_rolls = 0;
    int max_rolls = 0;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Loop through the required number of rolls
    while (total_rolls < NUM_ROLLS) {
        // Roll the dice
        roll_dice(NUM_DICE, MAX_SIDES);

        // Increment the total number of rolls
        total_rolls++;

        // Check if we've rolled the maximum number of times
        if (total_rolls >= NUM_ROLLS) {
            break;
        }
    }

    // Print the results
    printf("Total number of rolls: %d\n", total_rolls);
    printf("Maximum number of rolls: %d\n", max_rolls);

    return 0;
}