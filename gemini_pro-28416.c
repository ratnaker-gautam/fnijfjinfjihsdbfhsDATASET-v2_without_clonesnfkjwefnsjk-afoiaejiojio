//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of dice and their faces
#define NUM_DICE 3
#define NUM_FACES 6

// Define the possible outcomes
#define OUTCOME_SUCCESS 1
#define OUTCOME_FAILURE 0

// Function to roll a single die
int roll_die() {
    return (rand() % NUM_FACES) + 1;
}

// Function to roll multiple dice
int roll_dice(int num_dice) {
    int total = 0;
    for (int i = 0; i < num_dice; i++) {
        total += roll_die();
    }
    return total;
}

// Function to determine the outcome of a roll
int determine_outcome(int total) {
    if (total >= 12) {
        return OUTCOME_SUCCESS;
    } else {
        return OUTCOME_FAILURE;
    }
}

// Function to print the outcome of a roll
void print_outcome(int outcome) {
    if (outcome == OUTCOME_SUCCESS) {
        printf("Success!\n");
    } else {
        printf("Failure!\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Roll the dice
    int total = roll_dice(NUM_DICE);

    // Determine the outcome
    int outcome = determine_outcome(total);

    // Print the outcome
    print_outcome(outcome);

    return 0;
}