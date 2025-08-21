//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4  // Size of the board (4x4)

void initializeBoard(char board[SIZE][SIZE], char symbols[SIZE*SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkMatch(char board[SIZE][SIZE], int r1, int c1, int r2, int c2);
int isBoardFull(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    char symbols[SIZE*SIZE] = {'A','A','B','B','C','C','D','D','E','E','F','F','G','G','H','H'};
    int playerTurn = 0;
    int playersScore[2] = {0, 0};
    int r1, c1, r2, c2;
    int matched;

    // Seed the random number generator
    srand(time(0));

    // Initialize the game board
    initializeBoard(board, symbols);
    
    while (!isBoardFull(board)) {
        printf("Current board:\n");
        displayBoard(board);

        // Player's turn
        printf("Player %d's turn:\n", playerTurn + 1);
        printf("Enter first card position (row and column): ");
        scanf("%d %d", &r1, &c1);
        printf("Enter second card position (row and column): ");
        scanf("%d %d", &r2, &c2);

        // Check for a valid selection
        if (board[r1][c1] == ' ' && board[r2][c2] == ' ' && r1 != r2 && c1 != c2) {
            board[r1][c1] = symbols[r1 * SIZE + c1];
            board[r2][c2] = symbols[r2 * SIZE + c2];

            // Display the selected cards
            displayBoard(board);
            matched = checkMatch(board, r1, c1, r2, c2);
            if (matched) {
                printf("Match found!\n");
                playersScore[playerTurn]++;
            } else {
                printf("No match. Cards will be flipped back.\n");
                board[r1][c1] = ' ';
                board[r2][c2] = ' ';
            }
        } else {
            printf("Invalid selection! Please try again.\n");
            continue;
        }

        // Switch players
        playerTurn = (playerTurn + 1) % 2;
    }

    printf("Final Score:\n Player 1: %d\n Player 2: %d\n", playersScore[0], playersScore[1]);
    if (playersScore[0] > playersScore[1]) {
        printf("Player 1 wins!\n");
    } else if (playersScore[0] < playersScore[1]) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE], char symbols[SIZE*SIZE]) {
    char temp;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
    // Shuffle symbols
    for (int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        temp = symbols[i];
        symbols[i] = symbols[j];
        symbols[j] = temp;
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("[%c]", board[i][j]);
        }
        printf("\n");
    }
}

int checkMatch(char board[SIZE][SIZE], int r1, int c1, int r2, int c2) {
    return board[r1][c1] == board[r2][c2];
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0; // Board has empty spaces
            }
        }
    }
    return 1; // Board is full
}