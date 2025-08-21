//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE], char player);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE], char aiPlayer, char humanPlayer);
int minimax(char board[SIZE][SIZE], int depth, char currentPlayer, char aiPlayer, char humanPlayer);
int score(char board[SIZE][SIZE], char aiPlayer, char humanPlayer);

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = PLAYER_X;
    int gameOver = 0;

    initializeBoard(board);

    while (!gameOver) {
        printBoard(board);
        
        if (currentPlayer == PLAYER_X) {
            playerMove(board);
        } else {
            aiMove(board, PLAYER_O, PLAYER_X);
        }

        if (checkWin(board, currentPlayer)) {
            printBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            gameOver = 1;
        } else if (isBoardFull(board)) {
            printBoard(board);
            printf("The game is a draw!\n");
            gameOver = 1;
        }

        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1;
}

int checkWin(char board[SIZE][SIZE], char player) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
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

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER_X;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE], char aiPlayer, char humanPlayer) {
    int bestScore = -1000;
    int bestMove[2] = {-1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = aiPlayer;
                int scoreValue = minimax(board, 0, humanPlayer, aiPlayer, humanPlayer);
                board[i][j] = EMPTY;
                if (scoreValue > bestScore) {
                    bestScore = scoreValue;
                    bestMove[0] = i;
                    bestMove[1] = j;
                }
            }
        }
    }

    board[bestMove[0]][bestMove[1]] = aiPlayer;
}

int minimax(char board[SIZE][SIZE], int depth, char currentPlayer, char aiPlayer, char humanPlayer) {
    if (checkWin(board, aiPlayer)) return 10 - depth;
    if (checkWin(board, humanPlayer)) return depth - 10;
    if (isBoardFull(board)) return 0;

    int bestScore = (currentPlayer == aiPlayer) ? -1000 : 1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = currentPlayer;
                int scoreValue = minimax(board, depth + 1, (currentPlayer == aiPlayer) ? humanPlayer : aiPlayer, aiPlayer, humanPlayer);
                board[i][j] = EMPTY;

                if (currentPlayer == aiPlayer) {
                    bestScore = (scoreValue > bestScore) ? scoreValue : bestScore;
                } else {
                    bestScore = (scoreValue < bestScore) ? scoreValue : bestScore;
                }
            }
        }
    }

    return bestScore;
}