//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINNING_SCORE 30
#define NUM_DICE 2

void initializeGame();
int rollDice();
void displayScores(int player1Score, int player2Score);
void declareWinner(int winner);

int main() {
    int player1Score = 0;
    int player2Score = 0;
    int currentPlayer = 1;
    int roll;

    // Initialize the random seed
    srand(time(NULL));
    initializeGame();

    // Game loop
    while (player1Score < WINNING_SCORE && player2Score < WINNING_SCORE) {
        printf("Player %d's turn. Press Enter to roll the dice...", currentPlayer);
        getchar(); // Wait for user input to roll the dice
        
        roll = rollDice();
        printf("Player %d rolled a total of %d!\n", currentPlayer, roll);
        
        if (currentPlayer == 1) {
            player1Score += roll;
            currentPlayer = 2;
        } else {
            player2Score += roll;
            currentPlayer = 1;
        }

        displayScores(player1Score, player2Score);
    }

    // Declare the winner
    if (player1Score >= WINNING_SCORE) {
        declareWinner(1);
    } else {
        declareWinner(2);
    }

    return 0;
}

void initializeGame() {
    printf("===================================\n");
    printf("           DICE ROLL GAME         \n");
    printf("===================================\n");
    printf("Each player takes turns to roll 2 dice.\n");
    printf("The first player to reach 30 points wins!\n");
    printf("===================================\n");
}

int rollDice() {
    int total = 0;
    for (int i = 0; i < NUM_DICE; i++) {
        total += (rand() % 6 + 1); // Roll a dice (1 to 6)
    }
    return total;
}

void displayScores(int player1Score, int player2Score) {
    printf("Current Scores:\n");
    printf("Player 1: %d\n", player1Score);
    printf("Player 2: %d\n", player2Score);
    printf("--------------------------\n");
}

void declareWinner(int winner) {
    printf("Player %d wins the game!\n", winner);
    printf("Congratulations!\n");
}