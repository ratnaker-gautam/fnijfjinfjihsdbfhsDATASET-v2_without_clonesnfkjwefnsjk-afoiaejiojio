//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define SIDES_PER_DICE 6

// Function to roll a single die and return the result
int roll_die() {
    return rand() % SIDES_PER_DICE + 1;
}

// Function to roll all dice and return the sum of the results
int roll_dice() {
    int result = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        result += roll_die();
    }
    return result;
}

// Function to run the game and display the results
void play_game() {
    srand(time(NULL)); // Seed the random number generator with the current time

    int player_score = 0;
    int computer_score = 0;

    // Play the game for 10 rounds
    for (int round = 1; round <= 10; round++) {
        printf("Round %d:\n", round);

        // Player rolls the dice
        int player_roll = roll_dice();
        printf("You rolled a %d.\n", player_roll);
        player_score += player_roll;

        // Computer rolls the dice
        int computer_roll = roll_dice();
        printf("Computer rolled a %d.\n", computer_roll);
        computer_score += computer_roll;

        // Determine the winner of the round
        if (player_roll > computer_roll) {
            printf("You win the round!\n");
        } else if (computer_roll > player_roll) {
            printf("Computer wins the round.\n");
        } else {
            printf("It's a tie!\n");
        }
    }

    // Display the final scores
    printf("\nFinal scores:\n");
    printf("You: %d\n", player_score);
    printf("Computer: %d\n", computer_score);

    if (player_score > computer_score) {
        printf("You win the game!\n");
    } else if (computer_score > player_score) {
        printf("Computer wins the game.\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    play_game();
    return 0;
}