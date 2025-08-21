//Code Llama-13B DATASET v1.0 Category: Dice Roller ; Style: thoughtful
// Dice Roller Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides for the dice
#define NUM_SIDES 6

// Define the number of dice to roll
#define NUM_DICE 2

// Define the maximum number of times to roll the dice
#define MAX_ROLLS 10

// Define the random number generator seed
#define RAND_SEED 123456

// Define the dice roll function
int roll_dice(int num_sides, int num_dice) {
    // Generate a random number between 1 and the number of sides
    int random_number = (rand() % num_sides) + 1;
    // Return the random number
    return random_number;
}

// Define the main function
int main(void) {
    // Initialize the random number generator
    srand(RAND_SEED);

    // Declare variables
    int roll_count = 0;
    int total_rolls = 0;
    int total_score = 0;

    // Loop until the maximum number of rolls is reached
    while (roll_count < MAX_ROLLS) {
        // Roll the dice
        int roll = roll_dice(NUM_SIDES, NUM_DICE);
        // Print the roll
        printf("Roll %d: %d\n", roll_count + 1, roll);
        // Add the roll to the total score
        total_score += roll;
        // Increment the roll count
        roll_count++;
        // Increment the total rolls
        total_rolls++;
    }

    // Print the final score
    printf("Total score: %d\n", total_score);
    // Print the number of rolls
    printf("Number of rolls: %d\n", total_rolls);

    // Return success
    return 0;
}