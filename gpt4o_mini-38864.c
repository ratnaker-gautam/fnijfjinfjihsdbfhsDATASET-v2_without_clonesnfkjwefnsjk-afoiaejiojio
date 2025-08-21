//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int isMoveValid(char board[SIZE][SIZE], int row, int col);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE], char player);
int checkDraw(char board[SIZE][SIZE]);
void getBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
void clearScreen();

int main() {
    char board[SIZE][SIZE];
    char playAgain;

    do {
        initializeBoard(board);
        displayBoard(board);
        
        while (1) {
            playerMove(board);
            displayBoard(board);

            if (checkWin(board, PLAYER)) {
                printf("Congratulations! You win!\n");
                break;
            }

            if (checkDraw(board)) {
                printf("It's a draw!\n");
                break;
            }

            aiMove(board);
            displayBoard(board);

            if (checkWin(board, AI)) {
                printf("AI wins! Better luck next time.\n");
                break;
            }
            
            if (checkDraw(board)) {
                printf("It's a draw!\n");
                break;
            }
        }
        
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        clearScreen();
    } while (playAgain == 'y' || playAgain == 'Y');

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    clearScreen();
    printf(" Tic Tac Toe\n");
    printf("-------------\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("-------------\n");
    }
    printf("-------------\n");
}

int isMoveValid(char board[SIZE][SIZE], int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (isMoveValid(board, row, col)) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestRow, bestCol;
    getBestMove(board, &bestRow, &bestCol);
    board[bestRow][bestCol] = AI;
}

void getBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol) {
    int bestScore = -1000;
    *bestRow = -1;
    *bestCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    *bestRow = i;
                    *bestCol = j;
                }
            }
        }
    }
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (checkWin(board, AI)) return 10 - depth;
    if (checkWin(board, PLAYER)) return depth - 10;
    if (checkDraw(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    bestScore = bestScore > score ? bestScore : score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    bestScore = bestScore < score ? bestScore : score;
                }
            }
        }
        return bestScore;
    }
}

int checkWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return 1;

    return 0;
}

int checkDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
}