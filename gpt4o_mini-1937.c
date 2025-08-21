//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE], char player);
void resetBoard(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    char player1 = 'X', player2 = 'O';
    int turn = 0;

    printf("Welcome to Tic-Tac-Toe!\n");
    
    while (1) {
        resetBoard(board);
        turn = 0;

        while (turn < SIZE * SIZE) {
            printBoard(board);
            if (turn % 2 == 0) {
                printf("Player 1's turn (X):\n");
                playerMove(board, player1);
            } else {
                printf("Player 2's turn (O):\n");
                playerMove(board, player2);
            }

            if (checkWin(board)) {
                printBoard(board);
                if(turn % 2 == 0) 
                    printf("Player 1 (X) wins!\n");
                else 
                    printf("Player 2 (O) wins!\n");
                break;
            }

            if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                break;
            }
            turn++;
        }

        char playAgain;
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        if (playAgain != 'y') {
            printf("Thanks for playing!\n");
            break;
        }
    }

    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    system("clear"); // clear the console screen for Linux
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j] == '\0' ? ' ' : board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '\0') ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != '\0')) {
            return 1;
        }
    }

    // Check diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '\0') ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '\0')) {
        return 1;
    }

    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '\0') {
                return 0; // Found an empty space
            }
        }
    }
    return 1; // No empty spaces
}

void playerMove(char board[SIZE][SIZE], char player) {
    int row, col;
    while (1) {
        printf("Enter row (0-2) and column (0-2) for your move: ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != '\0') {
            printf("Invalid move! Please try again.\n");
        } else {
            board[row][col] = player;
            break;
        }
    }
}

void resetBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '\0'; // Initialize with empty values
        }
    }
}