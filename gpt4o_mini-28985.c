//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define WINNING_SCORE 20

void playTurn(int player, int *scores);
int rollDice();
void displayScores(int *scores);
int checkWinner(int *scores);

int main() {
    int scores[MAX_PLAYERS] = {0};
    int winner = -1;

    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Dice Rolling Game!\n");
    printf("Players will roll two dice. First player to reach %d wins!\n\n", WINNING_SCORE);

    // Play the game until there is a winner
    while (winner < 0) {
        for (int i = 0; i < MAX_PLAYERS; i++) {
            playTurn(i + 1, scores);
            winner = checkWinner(scores);
            if (winner >= 0) {
                break; // Exit if a winner is found
            }
        }
    }

    printf("Player %d wins with a score of %d!\n", winner + 1, scores[winner]);
    return 0;
}

void playTurn(int player, int *scores) {
    int roll1 = rollDice();
    int roll2 = rollDice();
    int turnScore = roll1 + roll2;

    printf("Player %d rolls: %d and %d (Total: %d)\n", player, roll1, roll2, turnScore);
    
    scores[player - 1] += turnScore;
    displayScores(scores);
}

int rollDice() {
    return (rand() % 6) + 1; // Roll a die (1-6)
}

void displayScores(int *scores) {
    printf("Current Scores:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: %d\n", i + 1, scores[i]);
    }
    printf("\n");
}

int checkWinner(int *scores) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (scores[i] >= WINNING_SCORE) {
            return i; // Return the index of the winner
        }
    }
    return -1; // No winner yet
}