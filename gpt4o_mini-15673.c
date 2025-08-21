//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int isWin(char board[SIZE][SIZE], char player);
int isDraw(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int bestMove(char board[SIZE][SIZE]);
void playGame();

int main() {
    printf("Welcome to the Tic Tac Toe Game, as Sherlock Holmes would deduce the events.\n");
    playGame();
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++)
        for(int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---+---+---\n");
    }
    printf("\n");
}

int isWin(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) 
            return 1;
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) 
        return 1;
    return 0;
}

int isDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY) 
                return 0;
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    printf("Enter your move (row and column, 0-based): ");
    scanf("%d %d", &row, &col);

    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
        printf("Invalid move! Please try again: ");
        scanf("%d %d", &row, &col);
    }

    board[row][col] = PLAYER;
}

void aiMove(char board[SIZE][SIZE]) {
    int bestIdx = bestMove(board);
    if (bestIdx != -1) {
        board[bestIdx / SIZE][bestIdx % SIZE] = AI;
    }
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (isWin(board, AI)) return 10 - depth;
    if (isWin(board, PLAYER)) return depth - 10;
    if (isDraw(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore)
                        bestScore = score;
                }
            }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++)
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore)
                        bestScore = score;
                }
            }
        return bestScore;
    }
}

int bestMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int move = -1;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    move = i * SIZE + j;
                }
            }
        }
    return move;
}

void playGame() {
    char board[SIZE][SIZE];
    initializeBoard(board);

    while (1) {
        displayBoard(board);
        playerMove(board);
        if (isWin(board, PLAYER)) {
            displayBoard(board);
            printf("Elementary, dear Watson! You have won!\n");
            break;
        }
        if (isDraw(board)) {
            displayBoard(board);
            printf("Ah! A stalemate. Not a victory, but not a defeat either.\n");
            break;
        }
        aiMove(board);
        if (isWin(board, AI)) {
            displayBoard(board);
            printf("Alas! The game belongs to the AI, you have lost this time.\n");
            break;
        }
        if (isDraw(board)) {
            displayBoard(board);
            printf("A draw! Both clever in your own right.\n");
            break;
        }
    }
}