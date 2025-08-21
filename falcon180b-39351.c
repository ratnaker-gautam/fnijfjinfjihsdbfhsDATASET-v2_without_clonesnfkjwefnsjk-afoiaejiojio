//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define MAX_NUMBERS 75

int main() {
    int bingoCards[NUM_ROWS][NUM_COLS];
    int playerCards[NUM_ROWS][NUM_COLS];
    int calledNumbers[MAX_NUMBERS];
    int numPlayers;
    int i, j, k;

    // Initialize random seed
    srand(time(NULL));

    // Generate bingo cards for each player
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            bingoCards[i][j] = rand() % 15 + 1;
            playerCards[i][j] = bingoCards[i][j];
        }
    }

    // Ask user for number of players
    printf("Enter the number of players: ");
    scanf("%d", &numPlayers);

    // Print each player's card
    for (i = 0; i < numPlayers; i++) {
        for (j = 0; j < NUM_ROWS; j++) {
            for (k = 0; k < NUM_COLS; k++) {
                printf("%d ", playerCards[i][j * NUM_COLS + k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    // Start the game
    while (1) {
        // Call a random number
        calledNumbers[k] = rand() % 15 + 1;
        printf("Called number: %d\n", calledNumbers[k]);

        // Check if any player has won
        for (i = 0; i < numPlayers; i++) {
            for (j = 0; j < NUM_ROWS; j++) {
                for (k = 0; k < NUM_COLS; k++) {
                    if (playerCards[i][j * NUM_COLS + k] == calledNumbers[k]) {
                        printf("Player %d has won!\n", i + 1);
                        return 0;
                    }
                }
            }
        }

        // Check if the game has ended in a tie
        if (k == MAX_NUMBERS - 1) {
            printf("The game ended in a tie.\n");
            return 0;
        }

        k++;
    }

    return 0;
}