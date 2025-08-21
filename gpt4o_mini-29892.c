//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int findBestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}};
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);
    
    while (1) {
        playerMove(board);
        if (checkWin(board) == 1) {
            printBoard(board);
            printf("You win!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }

        aiMove(board);
        printBoard(board);
        if (checkWin(board) == -1) {
            printf("AI wins!\n");
            break;
        }
        if (isBoardFull(board)) {
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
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

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
        } else {
            board[row][col] = PLAYER;
            break;
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestMove = findBestMove(board);
    if (bestMove != -1) {
        board[bestMove / SIZE][bestMove % SIZE] = AI;
    }
}

int findBestMove(char board[SIZE][SIZE]) {
    return minimax(board, 0, 1);
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWin(board);
    if (score != 0) return score; 

    if (isBoardFull(board)) return 0;

    int bestScore = isMaximizing ? -1000 : 1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = isMaximizing ? AI : PLAYER;
                int currentScore = minimax(board, depth + 1, !isMaximizing);
                board[i][j] = EMPTY;

                if (isMaximizing) {
                    bestScore = currentScore > bestScore ? currentScore : bestScore;
                } else {
                    bestScore = currentScore < bestScore ? currentScore : bestScore;
                }
            }
        }
    }
    return bestScore;
}

int checkWin(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] != EMPTY)
            return (board[i][0] == PLAYER) ? 1 : -1;
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != EMPTY)
            return (board[0][i] == PLAYER) ? 1 : -1;
    }

    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY)
        return (board[0][0] == PLAYER) ? 1 : -1;
    if (board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2] != EMPTY)
        return (board[0][2] == PLAYER) ? 1 : -1;

    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}