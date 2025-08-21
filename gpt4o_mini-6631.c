//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')) {
            return 1; // Player wins
        }
    }
    
    // Check diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')) {
        return 1; // Player wins
    }
    
    return 0; // No winner yet
}

int checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0; // Empty space found
            }
        }
    }
    return 1; // Draw
}

void playerMove(char board[SIZE][SIZE], char symbol) {
    int row, col;
    while (1) {
        printf("Player %c, enter your move (row and col): ", symbol);
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = symbol;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void computerMove(char board[SIZE][SIZE]) {
    srand(time(0));
    int row, col;
    while (1) {
        row = rand() % SIZE;
        col = rand() % SIZE;
        if (board[row][col] == ' ') {
            board[row][col] = 'O'; // Computer uses 'O'
            printf("Computer placed 'O' at row %d, col %d\n", row, col);
            break;
        }
    }
}

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    printBoard(board);

    printf("Welcome to Tic-Tac-Toe! Player X goes first!\n\n");

    while (1) {
        // Player's turn
        playerMove(board, 'X');
        printBoard(board);
        if (checkWin(board)) {
            printf("Congratulations, Player X wins!\n");
            break;
        }
        if (checkDraw(board)) {
            printf("It's a draw!\n");
            break;
        }

        // Computer's turn
        computerMove(board);
        printBoard(board);
        if (checkWin(board)) {
            printf("Oops! Computer wins! Better luck next time, Player X.\n");
            break;
        }
        if (checkDraw(board)) {
            printf("It's a draw!\n");
            break;
        }
    }

    printf("Game Over! Thanks for playing!\n");
    return 0;
}