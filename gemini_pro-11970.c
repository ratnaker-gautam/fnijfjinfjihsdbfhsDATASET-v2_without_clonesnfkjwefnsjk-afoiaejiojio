//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dice rolling function
int rollDice() {
    return (rand() % 6) + 1;
}

// Main game function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Game variables
    int player1Pos = 0, player2Pos = 0;
    int turn = 1;

    // Game loop
    while (player1Pos < 100 && player2Pos < 100) {
        // Player 1's turn
        if (turn == 1) {
            int roll = rollDice();
            printf("Player 1 rolls: %d\n", roll);
            player1Pos += roll;

            // Check for win
            if (player1Pos >= 100) {
                printf("Player 1 wins!\n");
                return 0;
            }

            // Check for special squares
            switch (player1Pos) {
                case 25:
                    printf("Player 1 lands on a boost square. Move forward 10 spaces.\n");
                    player1Pos += 10;
                    break;
                case 50:
                    printf("Player 1 lands on a penalty square. Move back 5 spaces.\n");
                    player1Pos -= 5;
                    break;
                case 75:
                    printf("Player 1 lands on a teleport square. Move to space 90.\n");
                    player1Pos = 90;
                    break;
            }

            // End of Player 1's turn
            turn = 2;
        }

        // Player 2's turn
        else {
            int roll = rollDice();
            printf("Player 2 rolls: %d\n", roll);
            player2Pos += roll;

            // Check for win
            if (player2Pos >= 100) {
                printf("Player 2 wins!\n");
                return 0;
            }

            // Check for special squares
            switch (player2Pos) {
                case 25:
                    printf("Player 2 lands on a boost square. Move forward 10 spaces.\n");
                    player2Pos += 10;
                    break;
                case 50:
                    printf("Player 2 lands on a penalty square. Move back 5 spaces.\n");
                    player2Pos -= 5;
                    break;
                case 75:
                    printf("Player 2 lands on a teleport square. Move to space 90.\n");
                    player2Pos = 90;
                    break;
            }

            // End of Player 2's turn
            turn = 1;
        }
    }

    // Game over
    printf("Game over! It's a draw.\n");
    return 0;
}