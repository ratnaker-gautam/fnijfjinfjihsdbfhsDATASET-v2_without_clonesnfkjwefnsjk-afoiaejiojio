//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void initializeBoard(char board[3][3]);
void printBoard(char board[3][3]);
int checkWin(char board[3][3], char player);
int isDraw(char board[3][3]);
void playerMove(char board[3][3]);
void aiMove(char board[3][3]);
int minimax(char board[3][3], int depth, int isMaximizing);
int bestMove(char board[3][3]);

int main() {
    char board[3][3];
    initializeBoard(board);
    
    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);
    
    while (1) {
        playerMove(board);
        printBoard(board);
        
        if (checkWin(board, PLAYER)) {
            printf("Congratulations! You win!\n");
            break;
        }
        
        if (isDraw(board)) {
            printf("It's a draw!\n");
            break;
        }
        
        aiMove(board);
        printBoard(board);
        
        if (checkWin(board, AI)) {
            printf("AI wins! Better luck next time!\n");
            break;
        }
        
        if (isDraw(board)) {
            printf("It's a draw!\n");
            break;
        }
    }
    
    printf("Game Over!\n");
    return 0;
}

void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = EMPTY;
}

void printBoard(char board[3][3]) {
    printf("\n");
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

int checkWin(char board[3][3], char player) {
    for (int i = 0; i < 3; i++)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return 1;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return 1;

    return 0;
}

int isDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1;
}

void playerMove(char board[3][3]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column 0-2): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move, try again!\n");
        }
    }
}

void aiMove(char board[3][3]) {
    printf("AI is making a move...\n");
    int move = bestMove(board);
    board[move / 3][move % 3] = AI;
}

int minimax(char board[3][3], int depth, int isMaximizing) {
    if (checkWin(board, AI)) return 10 - depth;
    if (checkWin(board, PLAYER)) return depth - 10;
    if (isDraw(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

int bestMove(char board[3][3]) {
    int bestScore = -1000;
    int move = -1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    move = i * 3 + j;
                }
            }
        }
    }
    return move;
}