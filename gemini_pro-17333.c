//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of dice and the number of sides on each die
#define NUM_DICE 5
#define NUM_SIDES 6

// Function to roll a single die
int roll_die() {
    // Get a random number between 1 and the number of sides on the die
    int roll = rand() % NUM_SIDES + 1;
    
    // Return the roll
    return roll;
}

// Function to roll multiple dice
int roll_dice(int num_dice) {
    // Initialize the total roll to 0
    int total_roll = 0;
    
    // Roll each die and add the result to the total roll
    for (int i = 0; i < num_dice; i++) {
        total_roll += roll_die();
    }
    
    // Return the total roll
    return total_roll;
}

// Function to print the results of a dice roll
void print_results(int num_dice, int total_roll) {
    // Print the number of dice rolled and the total roll
    printf("You rolled %d dice and got a total of %d.\n", num_dice, total_roll);
    
    // Print a breakdown of the individual rolls
    printf("The individual rolls were: ");
    for (int i = 0; i < num_dice; i++) {
        printf("%d ", roll_die());
    }
    
    // Print a newline
    printf("\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Roll the dice and print the results
    int total_roll = roll_dice(NUM_DICE);
    print_results(NUM_DICE, total_roll);
    
    // Return 0 to indicate successful execution
    return 0;
}