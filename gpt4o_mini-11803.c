//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TARGET_SCORE 100

int roll_die() {
    return rand() % 6 + 1; // Returns a number between 1 and 6
}

void clear_buffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

int main() {
    int player1_score = 0, player2_score = 0;
    int current_player = 1, roll;
    char choice[3];

    // Seed the random number generator with current time
    srand(time(NULL));

    printf("Welcome to the Dice Rolling Game!\n");
    printf("First to %d points wins.\n", TARGET_SCORE);

    while (player1_score < TARGET_SCORE && player2_score < TARGET_SCORE) {
        printf("\nCurrent Scores:\n");
        printf("Player 1: %d  |  Player 2: %d\n", player1_score, player2_score);
        printf("Player %d's turn. Press Enter to roll the die.\n", current_player);
        clear_buffer();  // Wait for any input

        roll = roll_die();
        printf("Player %d rolled a %d!\n", current_player, roll);

        if (current_player == 1) {
            player1_score += roll;
            current_player = 2; // Switch to next player
        } else {
            player2_score += roll;
            current_player = 1; // Switch to next player
        }

        // Display scores each turn
        printf("Updated Scores:\n");
        printf("Player 1: %d  |  Player 2: %d\n", player1_score, player2_score);
        
        // Check if either player has reached the target score after their turn
        if (player1_score >= TARGET_SCORE) {
            printf("Player 1 wins with a score of %d!\n", player1_score);
            break;
        }
        if (player2_score >= TARGET_SCORE) {
            printf("Player 2 wins with a score of %d!\n", player2_score);
            break;
        }
    }

    printf("Game Over! Thanks for playing.\n");
    return 0;
}