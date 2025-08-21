//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define EMPTY ' '
#define PLAYER 'X'
#define COMPUTER 'O'

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void playerMove(char board[BOARD_SIZE][BOARD_SIZE]);
void computerMove(char board[BOARD_SIZE][BOARD_SIZE]);
int checkWin(char board[BOARD_SIZE][BOARD_SIZE], char player);
int isBoardFull(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int gameOver = 0;

    srand(time(0));

    initializeBoard(board);
    
    printf("Welcome to Tic-Tac-Toe!\n");
    printf("You are 'X' and the computer is 'O'.\n");

    while (!gameOver) {
        printBoard(board);
        playerMove(board);
        if (checkWin(board, PLAYER)) {
            printBoard(board);
            printf("Congratulations! You win!\n");
            gameOver = 1;
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a tie!\n");
            break;
        }
        
        computerMove(board);
        if (checkWin(board, COMPUTER)) {
            printBoard(board);
            printf("Computer wins! Better luck next time.\n");
            gameOver = 1;
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a tie!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < BOARD_SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < BOARD_SIZE - 1) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                printf("---");
                if (j < BOARD_SIZE - 1) printf("+");
            }
            printf("\n");
        }
    }
    printf("\n");
}

void playerMove(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column, 0-9): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void computerMove(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    while (1) {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
        if (board[row][col] == EMPTY) {
            board[row][col] = COMPUTER;
            printf("Computer placed 'O' at (%d, %d)\n", row, col);
            break;
        }
    }
}

int checkWin(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    // Check rows and columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }

    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }

    return 0;
}

int isBoardFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}