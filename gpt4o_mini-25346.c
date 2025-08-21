//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void printBoard(char board[3][3]);
int checkWin(char board[3][3]);
int isFull(char board[3][3]);
void playerMove(char board[3][3]);
void aiMove(char board[3][3]);
int minimax(char board[3][3], int depth, int isMaximizing);
int bestScore(char board[3][3]);

int main() {
    char board[3][3] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };

    while (1) {
        printBoard(board);
        if (checkWin(board) == 0 && !isFull(board)) {
            playerMove(board);
        }
        if (checkWin(board) == 0 && !isFull(board)) {
            aiMove(board);
        }

        int result = checkWin(board);
        if (result == 1) {
            printBoard(board);
            printf("Player wins!\n");
            break;
        } else if (result == -1) {
            printBoard(board);
            printf("AI wins!\n");
            break;
        } else if (isFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}

void printBoard(char board[3][3]) {
    printf("Current Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int checkWin(char board[3][3]) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == PLAYER) return 1;
            else if (board[i][0] == AI) return -1;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == PLAYER) return 1;
            else if (board[0][i] == AI) return -1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER) return 1;
        else if (board[0][0] == AI) return -1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER) return 1;
        else if (board[0][2] == AI) return -1;
    }

    return 0; // No win
}

int isFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return 0; // Not full
    return 1; // Full
}

void playerMove(char board[3][3]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= 3 || col < 0 || col >= 3 || board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
        } else {
            board[row][col] = PLAYER;
            break;
        }
    }
}

void aiMove(char board[3][3]) {
    int bestScoreVal = bestScore(board);
    int bestRow = -1, bestCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > bestScoreVal) {
                    bestScoreVal = score;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    board[bestRow][bestCol] = AI;
}

int minimax(char board[3][3], int depth, int isMaximizing) {
    int score = checkWin(board);
    if (score != 0) return score;

    if (isFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -2;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int currentScore = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    bestScore = (currentScore > bestScore) ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 2;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int currentScore = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    bestScore = (currentScore < bestScore) ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    }
}

int bestScore(char board[3][3]) {
    int score = checkWin(board);
    if (score == 1) return -1; // Player win
    if (score == -1) return 1; // AI win
    return 0; // Draw or ongoing
}