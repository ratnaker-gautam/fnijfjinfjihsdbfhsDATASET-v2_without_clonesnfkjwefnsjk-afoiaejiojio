//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides for the dice
#define NUM_SIDES 6

// Define the number of dice to roll
#define NUM_DICE 2

// Function to roll a single die
int roll_die() {
    // Generate a random number between 1 and NUM_SIDES
    int roll = rand() % NUM_SIDES + 1;

    // Return the roll
    return roll;
}

// Function to roll multiple dice
int roll_dice(int num_dice) {
    // Create an array to store the rolls
    int rolls[num_dice];

    // Roll each die and store the result in the array
    for (int i = 0; i < num_dice; i++) {
        rolls[i] = roll_die();
    }

    // Calculate the sum of the rolls
    int sum = 0;
    for (int i = 0; i < num_dice; i++) {
        sum += rolls[i];
    }

    // Return the sum of the rolls
    return sum;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Roll the dice
    int roll = roll_dice(NUM_DICE);

    // Print the results
    printf("You rolled a %d\n", roll);

    return 0;
}