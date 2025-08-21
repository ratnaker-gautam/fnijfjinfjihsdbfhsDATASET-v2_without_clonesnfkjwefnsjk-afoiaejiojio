//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

// Function to initialize the game board
void initBoard(char board[][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = EMPTY;
            } else {
                if (i < 3) {
                    board[i][j] = PLAYER2;
                } else if (i > 4) {
                    board[i][j] = PLAYER1;
                } else {
                    board[i][j] = EMPTY;
                }
            }
        }
    }
}

// Function to print the game board
void printBoard(char board[][BOARD_SIZE]) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", 'a' + i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to get the player's move
void getMove(char board[][BOARD_SIZE], char player, int *fromRow, int *fromCol, int *toRow, int *toCol) {
    char input[10];
    while (1) {
        printf("Player %c's move: ", player);
        scanf("%s", input);
        if (strlen(input) != 4 || input[0] < 'a' || input[0] > 'h' || input[1] < '1' || input[1] > '8' || input[2] < 'a' || input[2] > 'h' || input[3] < '1' || input[3] > '8') {
            printf("Invalid input. Please enter a valid move in the format 'a1b2'.\n");
        } else {
            *fromRow = input[1] - '1';
            *fromCol = input[0] - 'a';
            *toRow = input[3] - '1';
            *toCol = input[2] - 'a';
            if (board[*fromRow][*fromCol] != player) {
                printf("Invalid move. You can only move your own pieces.\n");
            } else if (board[*toRow][*toCol] != EMPTY) {
                printf("Invalid move. The destination square is not empty.\n");
            } else {
                break;
            }
        }
    }
}

// Function to check if a move is valid
int isValidMove(char board[][BOARD_SIZE], char player, int fromRow, int fromCol, int toRow, int toCol) {
    int diffRow = abs(toRow - fromRow);
    int diffCol = abs(toCol - fromCol);
    if (diffRow != 1 || diffCol != 1) {
        return 0;
    }
    if (player == PLAYER1) {
        return toRow > fromRow;
    } else {
        return toRow < fromRow;
    }
}

// Function to make a move
void makeMove(char board[][BOARD_SIZE], char player, int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = EMPTY;
}

// Function to check if a player has won
int hasWon(char board[][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player && (i == 0 || i == BOARD_SIZE - 1)) {
                return 1;
            }
        }
    }
    return 0;
}

// Main game loop
int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initBoard(board);
    printBoard(board);

    char player = PLAYER1;
    while (1) {
        int fromRow, fromCol, toRow, toCol;
        getMove(board, player, &fromRow, &fromCol, &toRow, &toCol);
        if (!isValidMove(board, player, fromRow, fromCol, toRow, toCol)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }
        makeMove(board, player, fromRow, fromCol, toRow, toCol);
        printBoard(board);
        if (hasWon(board, player)) {
            printf("Player %c has won!\n", player);
            break;
        }
        player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    }

    return 0;
}