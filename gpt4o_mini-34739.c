//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE], char player);
int checkDraw(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
void playTicTacToe();

int main() {
    printf("Welcome to Retro Tic Tac Toe!\n");
    printf("You are 'X' and the AI is 'O'.\n");
    playTicTacToe();
    return 0;
}

void playTicTacToe() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int gameOver = 0;

    while (!gameOver) {
        displayBoard(board);
        playerMove(board);
        gameOver = checkWin(board, 'X');
        if (gameOver) {
            displayBoard(board);
            printf("Congratulations! You win!\n");
            break;
        }
        gameOver = checkDraw(board);
        if (gameOver) {
            displayBoard(board);
            printf("It's a draw!\n");
            break;
        }
        aiMove(board);
        gameOver = checkWin(board, 'O');
        if (gameOver) {
            displayBoard(board);
            printf("AI wins! Better luck next time.\n");
            break;
        }
        gameOver = checkDraw(board);
    }
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---|---|---\n");
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1; // Win
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1; // Win
    }
    return 0; // No win
}

int checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0; // Not a draw
            }
        }
    }
    return 1; // It's a draw
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column 0-2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X';
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    srand(time(NULL));
    int row, col;

    // Simple AI strategy: random valid move
    while (1) {
        row = rand() % SIZE;
        col = rand() % SIZE;
        if (board[row][col] == ' ') {
            board[row][col] = 'O';
            printf("AI places 'O' at position (%d, %d)\n", row, col);
            break;
        }
    }
}