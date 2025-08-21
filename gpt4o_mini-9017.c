//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

// Function prototypes
void printBoard(char board[SIZE][SIZE]);
bool checkWin(char board[SIZE][SIZE], char player);
bool checkDraw(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE], char player);
void aiMove(char board[SIZE][SIZE], char aiPlayer);
int minimax(char board[SIZE][SIZE], bool isMaximizing);
void playGame();

int main() {
    printf("Welcome to the Exciting Tic Tac Toe Game!\n");
    playGame();
    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf("---|---|---\n");
    }
    printf("\n");
}

bool checkWin(char board[SIZE][SIZE], char player) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return true;
    }
    return false;
}

bool checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

void playerMove(char board[SIZE][SIZE], char player) {
    int row, col;
    while (true) {
        printf("Player '%c', enter your move (row and column: 0, 1, or 2): ", player);
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        }
        printf("Invalid move! Try again.\n");
    }
}

void aiMove(char board[SIZE][SIZE], char aiPlayer) {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = aiPlayer;  // Make the move
                int score = minimax(board, false);
                board[i][j] = ' ';  // Undo the move

                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = aiPlayer;
    printf("AI makes a move at: (%d, %d)\n", moveRow, moveCol);
}

int minimax(char board[SIZE][SIZE], bool isMaximizing) {
    if (checkWin(board, 'O')) return 1; // AI wins
    if (checkWin(board, 'X')) return -1; // Player wins
    if (checkDraw(board)) return 0; // Draw

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O'; // Maximize for AI
                    int score = minimax(board, false);
                    board[i][j] = ' '; // Undo move
                    if (score > bestScore)
                        bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X'; // Minimize for player
                    int score = minimax(board, true);
                    board[i][j] = ' '; // Undo move
                    if (score < bestScore)
                        bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void playGame() {
    char board[SIZE][SIZE] = {
            {' ', ' ', ' '},
            {' ', ' ', ' '},
            {' ', ' ', ' '}
    };
    
    char player = 'X';
    char aiPlayer = 'O';
    
    while (true) {
        printBoard(board);
        
        playerMove(board, player);
        if (checkWin(board, player)) {
            printBoard(board);
            printf("Congratulations! Player '%c' wins!\n", player);
            break;
        }
        if (checkDraw(board)) {
            printBoard(board);
            printf("It's a draw! Well played both!\n");
            break;
        }

        aiMove(board, aiPlayer);
        if (checkWin(board, aiPlayer)) {
            printBoard(board);
            printf("AI '%c' wins! Better luck next time!\n", aiPlayer);
            break;
        }
        if (checkDraw(board)) {
            printBoard(board);
            printf("It's a draw! Well played both!\n");
            break;
        }
    }
}