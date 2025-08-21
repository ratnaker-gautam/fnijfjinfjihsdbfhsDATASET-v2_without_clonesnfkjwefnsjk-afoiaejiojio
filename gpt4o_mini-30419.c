//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5
#define NUMBER_POOL 75

// Struct representing a Bingo card
typedef struct {
    int card[SIZE][SIZE];
    bool marked[SIZE][SIZE];
} BingoCard;

// Function declarations
void initializeCard(BingoCard* card);
void printCard(BingoCard* card);
bool checkWin(BingoCard* card);
void playBingo();

int main() {
    // Entry point of the program. 
    printf("Welcome to the paranoid Bingo Simulator!\n");
    printf("Do keep your eyes peeled… Someone could be watching!\n");
    playBingo();
    return 0;
}

// Initializes the Bingo card with random numbers
void initializeCard(BingoCard* card) {
    bool used[NUMBER_POOL + 1] = {false}; // To check if a number has already been used
    srand(time(NULL));

    for (int j = 0; j < SIZE; j++) {
        for (int i = 0; i < SIZE; i++) {
            int num;
            do {
                num = rand() % NUMBER_POOL + 1; // Random number between 1 and 75
            } while (used[num]); // Loop until a unique number is found
            used[num] = true; // Mark the number as used
            card->card[j][i] = num; // Assign the number to the card
            card->marked[j][i] = false; // Initialize marked status
        }
    }
}

// Prints the Bingo card
void printCard(BingoCard* card) {
    printf("\nYour Bingo Card:\n");
    for (int j = 0; j < SIZE; j++) {
        for (int i = 0; i < SIZE; i++) {
            if (card->marked[j][i]) {
                printf("[X]\t"); // Marked number
            } else {
                printf("[%2d]\t", card->card[j][i]); // Unmarked number
            }
        }
        printf("\n");
    }
}

// Checks if there is a winning condition
bool checkWin(BingoCard* card) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
            return true;
        }
    }
    // Check major diagonal
    if (card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) {
        return true;
    }
    // Check minor diagonal
    if (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0]) {
        return true;
    }
    return false;
}

// Main function to start Bingo gameplay
void playBingo() {
    BingoCard playerCard;
    initializeCard(&playerCard);
    int drawnNumber;
    bool winner = false;

    while (!winner) {
        printf("\nDrawing a number... Stay alert!\n");
        drawnNumber = rand() % NUMBER_POOL + 1; // Randomly draw a number
        printf("Number drawn: %d\n", drawnNumber);

        // Check if the drawn number is on the card
        for (int j = 0; j < SIZE; j++) {
            for (int i = 0; i < SIZE; i++) {
                if (playerCard.card[j][i] == drawnNumber) {
                    playerCard.marked[j][i] = true; // Mark the number
                    printf("Number %d found and marked!\n", drawnNumber);
                }
            }
        }

        printCard(&playerCard); // Display current state of the Bingo card
        winner = checkWin(&playerCard); // Check if player has won

        // Paranoia mode
        if (winner) {
            printf("\nYou have won! But can you truly trust this victory?\n");
            printf("Perhaps it's all a grand illusion.\n");
        } else {
            printf("No win yet… Keep the paranoia alive!\n");
        }

        // Pause for player decision (simulating paranoia)
        printf("Press Enter to draw another number or Ctrl+C to quit…\n");
        getchar();
    }
}