//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define EMPTY 0
#define PLAYER 1
#define COMPUTER 2

void initializeBoard(int board[MAX_SIZE][MAX_SIZE]);
void printBoard(int board[MAX_SIZE][MAX_SIZE]);
int makeMove(int board[MAX_SIZE][MAX_SIZE], int player);
int checkWinner(int board[MAX_SIZE][MAX_SIZE]);
int isFull(int board[MAX_SIZE][MAX_SIZE]);

int main() {
    int board[MAX_SIZE][MAX_SIZE];
    int winner = EMPTY, currentPlayer = PLAYER;

    initializeBoard(board);
    
    printf("Welcome to the Puzzling Table Game!\n");
    printf("Players take turns to add their marks. The first to align 5 in a row wins. Good luck!\n");

    while (winner == EMPTY && !isFull(board)) {
        printBoard(board);
        
        if (currentPlayer == PLAYER) {
            printf("Your turn! Enter your move (row and column): ");
        } else {
            printf("Computer's turn...\n");
        }

        int row, col;
        if (currentPlayer == PLAYER) {
            scanf("%d %d", &row, &col);
        } else {
            row = rand() % MAX_SIZE;
            col = rand() % MAX_SIZE;
            while (board[row][col] != EMPTY) { // Find an empty spot
                row = rand() % MAX_SIZE;
                col = rand() % MAX_SIZE;
            }
            printf("Computer chose: %d %d\n", row, col);
        }

        if (row < 0 || row >= MAX_SIZE || col < 0 || col >= MAX_SIZE || board[row][col] != EMPTY) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[row][col] = currentPlayer;

        winner = checkWinner(board);
        currentPlayer = (currentPlayer == PLAYER) ? COMPUTER : PLAYER;
    }

    printBoard(board);
    
    if (winner == PLAYER) {
        printf("Congratulations! You win!\n");
    } else if (winner == COMPUTER) {
        printf("Sorry! The computer wins. Better luck next time!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void initializeBoard(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; ++i)
        for (int j = 0; j < MAX_SIZE; ++j)
            board[i][j] = EMPTY;
}

void printBoard(int board[MAX_SIZE][MAX_SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < MAX_SIZE; ++i) {
        for (int j = 0; j < MAX_SIZE; ++j) {
            if (board[i][j] == PLAYER) {
                printf(" X ");
            } else if (board[i][j] == COMPUTER) {
                printf(" O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int checkWinner(int board[MAX_SIZE][MAX_SIZE]) {
    // Check horizontal, vertical, and diagonal for a winner
    for (int i = 0; i < MAX_SIZE; ++i) {
        for (int j = 0; j < MAX_SIZE; ++j) {
            if (board[i][j] != EMPTY) {
                if ((j + 4 < MAX_SIZE && 
                     board[i][j] == board[i][j+1] && 
                     board[i][j] == board[i][j+2] && 
                     board[i][j] == board[i][j+3] && 
                     board[i][j] == board[i][j+4]) ||

                    (i + 4 < MAX_SIZE && 
                     board[i][j] == board[i+1][j] && 
                     board[i][j] == board[i+2][j] && 
                     board[i][j] == board[i+3][j] && 
                     board[i][j] == board[i+4][j]) ||

                    (i + 4 < MAX_SIZE && j + 4 < MAX_SIZE && 
                     board[i][j] == board[i+1][j+1] &&
                     board[i][j] == board[i+2][j+2] && 
                     board[i][j] == board[i+3][j+3] && 
                     board[i][j] == board[i+4][j+4]) ||

                    (i + 4 < MAX_SIZE && j - 4 >= 0 && 
                     board[i][j] == board[i+1][j-1] &&
                     board[i][j] == board[i+2][j-2] && 
                     board[i][j] == board[i+3][j-3] && 
                     board[i][j] == board[i+4][j-4])) {
                    return board[i][j];
                }
            }
        }
    }
    return EMPTY;
}

int isFull(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; ++i)
        for (int j = 0; j < MAX_SIZE; ++j)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}