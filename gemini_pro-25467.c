//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of sides for the dice
#define NUM_SIDES 6

// Define the number of dice to roll
#define NUM_DICE 2

// Define the maximum value for the sum of the dice
#define MAX_SUM (NUM_SIDES * NUM_DICE)

// Function to generate a random number between 1 and NUM_SIDES
int roll_die() {
    return (rand() % NUM_SIDES) + 1;
}

// Function to roll NUM_DICE dice and return the sum of the results
int roll_dice() {
    int sum = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        sum += roll_die();
    }
    return sum;
}

// Function to simulate rolling NUM_DICE dice NUM_ROLLS times and print the results
void simulate_dice_rolls(int num_rolls) {
    // Initialize the array to store the results
    int results[MAX_SUM + 1];
    for (int i = 0; i <= MAX_SUM; i++) {
        results[i] = 0;
    }

    // Roll the dice NUM_ROLLS times and count the results
    for (int i = 0; i < num_rolls; i++) {
        int sum = roll_dice();
        results[sum]++;
    }

    // Print the results
    printf("Results of rolling %d dice %d times:\n", NUM_DICE, num_rolls);
    for (int i = 2; i <= MAX_SUM; i++) {
        printf("%d: %d\n", i, results[i]);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate rolling 2 dice 100000 times
    simulate_dice_rolls(100000);

    return 0;
}