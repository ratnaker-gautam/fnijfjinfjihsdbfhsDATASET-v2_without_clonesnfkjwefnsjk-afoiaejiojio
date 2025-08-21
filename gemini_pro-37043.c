//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to roll a dice and return the result
int roll_dice(void) {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random number between 1 and 6
    int result = rand() % 6 + 1;

    // Return the result
    return result;
}

// Function to simulate the rolling of two dice
void roll_two_dice(void) {
    // Roll the first die
    int die1 = roll_dice();

    // Roll the second die
    int die2 = roll_dice();

    // Print the results
    printf("You rolled a %d and a %d.\n", die1, die2);

    // Calculate the total
    int total = die1 + die2;

    // Print the total
    printf("The total is %d.\n", total);
}

// Function to play a simple dice game
void play_dice_game(void) {
    // Initialize the variables
    int player1_score = 0;
    int player2_score = 0;

    // Roll the dice for each player
    int player1_roll = roll_dice();
    int player2_roll = roll_dice();

    // Print the results
    printf("Player 1 rolled a %d.\n", player1_roll);
    printf("Player 2 rolled a %d.\n", player2_roll);

    // Compare the rolls
    if (player1_roll > player2_roll) {
        // Player 1 wins
        player1_score++;
    } else if (player2_roll > player1_roll) {
        // Player 2 wins
        player2_score++;
    } else {
        // Tie
    }

    // Print the scores
    printf("Player 1 score: %d\n", player1_score);
    printf("Player 2 score: %d\n", player2_score);
}

// Main function
int main(void) {
    // Roll two dice
    roll_two_dice();

    // Play a simple dice game
    play_dice_game();

    return 0;
}