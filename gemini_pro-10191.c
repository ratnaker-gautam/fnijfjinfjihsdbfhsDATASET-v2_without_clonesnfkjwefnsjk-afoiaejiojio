//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

// Board size
#define SIZE 8

// Player types
#define PLAYER1 'X'
#define PLAYER2 'O'

// Board representation
char board[SIZE][SIZE];

// Function to initialize the board
void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else {
                if (i < 3) {
                    board[i][j] = PLAYER1;
                } else if (i > 4) {
                    board[i][j] = PLAYER2;
                } else {
                    board[i][j] = ' ';
                }
            }
        }
    }
}

// Function to print the board
void printBoard() {
    printf("  ");
    for (int i = 0; i < SIZE; i++) {
        printf("%c ", 'a' + i);
    }
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to get a valid move from the player
int getMove(char player) {
    int move;

    while (1) {
        printf("Player %c, enter your move (e.g. a1): ", player);
        scanf("%c%d", &move, &move);

        move--;

        if (move < 0 || move >= SIZE * SIZE) {
            printf("Invalid move. Please try again.\n");
        } else {
            int i = move / SIZE;
            int j = move % SIZE;

            if (board[i][j] != ' ') {
                printf("Invalid move. Please try again.\n");
            } else {
                return move;
            }
        }
    }
}

// Function to make a move
void makeMove(int move, char player) {
    int i = move / SIZE;
    int j = move % SIZE;

    board[i][j] = player;
}

// Function to check if a player has won
int checkWin(char player) {
    // Check if the player has any pieces left
    int pieces = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) {
                pieces++;
            }
        }
    }

    if (pieces == 0) {
        return 1;
    }

    // Check if the player can make any moves
    int moves = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == player) {
                // Check if the player can move forward
                if (i > 0 && board[i - 1][j] == ' ') {
                    moves++;
                }

                // Check if the player can move backward
                if (i < SIZE - 1 && board[i + 1][j] == ' ') {
                    moves++;
                }

                // Check if the player can move left
                if (j > 0 && board[i][j - 1] == ' ') {
                    moves++;
                }

                // Check if the player can move right
                if (j < SIZE - 1 && board[i][j + 1] == ' ') {
                    moves++;
                }
            }
        }
    }

    if (moves == 0) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the board
    initBoard();

    // Print the board
    printBoard();

    // Main game loop
    while (1) {
        // Get a move from player 1
        int move1 = getMove(PLAYER1);

        // Make the move
        makeMove(move1, PLAYER1);

        // Print the board
        printBoard();

        // Check if player 1 has won
        if (checkWin(PLAYER1)) {
            printf("Player 1 wins!\n");
            break;
        }

        // Get a move from player 2
        int move2 = getMove(PLAYER2);

        // Make the move
        makeMove(move2, PLAYER2);

        // Print the board
        printBoard();

        // Check if player 2 has won
        if (checkWin(PLAYER2)) {
            printf("Player 2 wins!\n");
            break;
        }
    }

    return 0;
}