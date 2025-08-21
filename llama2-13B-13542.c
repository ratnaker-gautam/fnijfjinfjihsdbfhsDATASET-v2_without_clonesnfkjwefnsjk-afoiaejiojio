//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6
int rollDie() {
    return (rand() % 6) + 1;
}

// Function to calculate the winner of the game
int determineWinner(int player1, int player2) {
    int winner = 0;
    if (player1 > player2) {
        winner = 1;
    } else if (player1 < player2) {
        winner = -1;
    } else {
        winner = 0;
    }
    return winner;
}

int main() {
    int player1, player2;
    int turn = 1;

    // Initialize players' scores
    player1 = 0;
    player2 = 0;

    // Game loop
    while (turn <= 10) {
        // Roll dice for both players
        player1 = rollDie();
        player2 = rollDie();

        // Calculate the winner of the round
        int winner = determineWinner(player1, player2);

        // Update players' scores
        if (winner == 1) {
            player1 += player2;
            player2 = 0;
        } else if (winner == -1) {
            player2 += player1;
            player1 = 0;
        }

        // Print the current state of the game
        printf("Round %d: Player %d rolls %d, Player %d rolls %d. Winner: %d\n", turn, player1, player1, player2, player2, winner);

        // Increment turn counter
        turn++;
    }

    // Print the final scores
    printf("Final Scores: Player 1: %d, Player 2: %d\n", player1, player2);

    return 0;
}