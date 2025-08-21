//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides on the dice.
#define NUM_SIDES 6

// Define the number of dice to roll.
#define NUM_DICE 2

// Define the maximum number of rolls.
#define MAX_ROLLS 100

// Struct representing a die.
struct die {
    int value;
};

// Function to roll a die.
int roll_die(struct die *die) {
    // Get a random number between 1 and NUM_SIDES.
    die->value = rand() % NUM_SIDES + 1;

    // Return the value of the die.
    return die->value;
}

// Function to roll multiple dice.
int roll_dice(struct die *dice, int num_dice) {
    int total = 0;

    // Roll each die and add its value to the total.
    for (int i = 0; i < num_dice; i++) {
        total += roll_die(&dice[i]);
    }

    // Return the total value of the dice.
    return total;
}

// Function to print the results of a dice roll.
void print_results(struct die *dice, int num_dice, int total) {
    // Print the values of the dice.
    printf("You rolled the following dice:\n");

    for (int i = 0; i < num_dice; i++) {
        printf("Die %d: %d\n", i + 1, dice[i].value);
    }

    // Print the total value of the dice.
    printf("Total: %d\n", total);
}

// Main function.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create an array of dice.
    struct die dice[NUM_DICE];

    // Roll the dice.
    int total = roll_dice(dice, NUM_DICE);

    // Print the results of the dice roll.
    print_results(dice, NUM_DICE, total);

    // Return 0.
    return 0;
}