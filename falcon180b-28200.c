//Falcon-180B DATASET v1.0 Category: Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 10

// Struct to represent a player
typedef struct {
    char name[20];
    int score;
} Player;

// Function to roll a virtual dice
int rollDice() {
    return rand() % 6 + 1;
}

// Function to print the game board
void printBoard(Player players[], int round) {
    printf("Round %d:\n", round);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].score > 0) {
            printf("%s: %d\n", players[i].name, players[i].score);
        }
    }
}

// Function to determine the winner of the game
char getWinner(Player players[]) {
    int maxScore = 0;
    char winnerName[20] = "";
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].score > maxScore) {
            maxScore = players[i].score;
            strcpy(winnerName, players[i].name);
        }
    }
    return winnerName[0];
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Initialize the players
    Player players[MAX_PLAYERS] = {{"Alice", 0}, {"Bob", 0}, {"Charlie", 0}, {"Dave", 0}};

    // Play the game
    for (int round = 1; round <= MAX_ROUNDS; round++) {
        printf("Round %d begins...\n", round);

        // Roll the dice for each player
        for (int i = 0; i < MAX_PLAYERS; i++) {
            players[i].score += rollDice();
        }

        // Print the updated scores
        printBoard(players, round);

        // Determine the winner
        char winner = getWinner(players);
        if (winner!= '\0') {
            printf("Congratulations, %s! You won the game with a score of %d.\n", winner, players[0].score);
            break;
        }
    }

    return 0;
}