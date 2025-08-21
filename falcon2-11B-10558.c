//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random numbers
int generateRandom(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

int main() {
    // Initialise deck of cards
    int deck[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    int nCards = sizeof(deck) / sizeof(deck[0]);

    // Shuffle the deck
    for (int i = 0; i < nCards - 1; i++) {
        int j = generateRandom(i, nCards - 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Initialize the board
    int board[16][16];
    int row = 0;
    int column = 0;
    int turns = 0;

    // Print initial board
    printf("+---+---+---+---+\n");
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            printf("| %d |", board[i][j]);
        }
        printf("|\n");
    }
    printf("+---+---+---+---+\n");

    // Play the game
    while (row < 16 && column < 16) {
        // Print current board
        printf("+---+---+---+---+\n");
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                printf("| %d |", board[i][j]);
            }
            printf("|\n");
        }
        printf("+---+---+---+---+\n");

        // Get user input
        printf("Enter row and column: ");
        int rowInput = 0;
        int columnInput = 0;
        scanf("%d %d", &rowInput, &columnInput);

        // Check if the input is valid
        if (rowInput >= 0 && rowInput < 16 && columnInput >= 0 && columnInput < 16) {
            // Check if the card is already flipped
            if (board[rowInput][columnInput] == 0) {
                board[rowInput][columnInput] = deck[turns];
                turns++;
                row = rowInput;
                column = columnInput;
            }
            else {
                board[rowInput][columnInput] = 0;
            }
        }
        else {
            printf("Invalid input. Try again.\n");
        }

        // Increment turns
        turns++;

        // Check if the game is over
        if (turns == nCards) {
            printf("Congratulations! You win!\n");
            break;
        }

        // Print current board
        printf("+---+---+---+---+\n");
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                printf("| %d |", board[i][j]);
            }
            printf("|\n");
        }
        printf("+---+---+---+---+\n");
    }

    // Free memory
    free(deck);

    return 0;
}