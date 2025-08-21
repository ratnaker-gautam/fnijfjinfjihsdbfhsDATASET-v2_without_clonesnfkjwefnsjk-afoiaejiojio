//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]);
int isFull(char board[BOARD_SIZE][BOARD_SIZE]);
void playerMove(char board[BOARD_SIZE][BOARD_SIZE], char player);
void computerMove(char board[BOARD_SIZE][BOARD_SIZE], char player);
void resetBoard(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
    int gameStatus;
    
    srand(time(NULL));
    
    do {
        resetBoard(board);
        currentPlayer = PLAYER_X; // Player X always goes first
        printf("Welcome to the Tic-Tac-Toe Game!\n");
        printBoard(board);
        
        while (1) {
            if (currentPlayer == PLAYER_X) {
                playerMove(board, currentPlayer);
            } else {
                computerMove(board, currentPlayer);
            }
            printBoard(board);
            gameStatus = checkWin(board);
            if (gameStatus != 0) {
                if (gameStatus == 1) {
                    printf("Player X wins!\n");
                } else if (gameStatus == 2) {
                    printf("Player O wins!\n");
                } else {
                    printf("It's a draw!\n");
                }
                break;
            }
            currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X; // Switch players
        }

        printf("Do you want to play again? (Y/N): ");
        char playAgain;
        scanf(" %c", &playAgain);
        if (playAgain != 'Y' && playAgain != 'y') {
            break;
        }
        
    } while (1);
    
    printf("Thanks for playing!\n");
    return 0;
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < BOARD_SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < BOARD_SIZE - 1) {
            for (int k = 0; k < BOARD_SIZE * 4 - 1; k++) {
                printf("-");
            }
            printf("\n");
        }
    }
    printf("\n");
}

int checkWin(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return (board[i][0] == PLAYER_X) ? 1 : 2;
        }
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return (board[0][i] == PLAYER_X) ? 1 : 2;
        }
    }
    // Check diagonals
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return (board[0][0] == PLAYER_X) ? 1 : 2;
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return (board[0][2] == PLAYER_X) ? 1 : 2;
    }
    // Check for draw
    if (isFull(board)) {
        return 0; // Draw
    }
    return -1; // Game continues
}

int isFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0; // Not full
            }
        }
    }
    return 1; // Full
}

void playerMove(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row, col;
    while (1) {
        printf("Player %c, enter your move (row and column): ", player);
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == EMPTY) {
            board[row][col] = player;
            break;
        } else {
            printf("This move is not valid. Try again.\n");
        }
    }
}

void computerMove(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row, col;
    while (1) {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
        if (board[row][col] == EMPTY) {
            board[row][col] = player;
            printf("Computer placed %c at (%d, %d)\n", player, row, col);
            break;
        }
    }
}

void resetBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}