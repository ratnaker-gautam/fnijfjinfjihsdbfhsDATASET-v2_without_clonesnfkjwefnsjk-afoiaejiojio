//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void printBoard(char board[3][3]);
int isWinner(char board[3][3], char player);
int isBoardFull(char board[3][3]);
void playerMove(char board[3][3]);
void aiMove(char board[3][3]);
int minimax(char board[3][3], int depth, int isMaximizing);
int evaluateBoard(char board[3][3]);

int main() {
    char board[3][3] = {{EMPTY, EMPTY, EMPTY},
                        {EMPTY, EMPTY, EMPTY},
                        {EMPTY, EMPTY, EMPTY}};
    
    printf("Welcome to Tic Tac Toe!\n");
    printf("You are X, and the AI is O.\n");
    
    while (1) {
        printBoard(board);
        playerMove(board);
        if (isWinner(board, PLAYER)) {
            printBoard(board);
            printf("Congratulations! You have won!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        aiMove(board);
        if (isWinner(board, AI)) {
            printBoard(board);
            printf("The AI has defeated you. Better luck next time!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
    }
    
    return 0;
}

void printBoard(char board[3][3]) {
    printf("\nCurrent Board:\n");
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

int isWinner(char board[3][3], char player) {
    for (int i = 0; i < 3; i++)
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return 1;
    
    for (int i = 0; i < 3; i++)
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return 1;
    
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1;
    
    return 0;
}

int isBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1;
}

void playerMove(char board[3][3]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column: 0, 1, or 2): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void aiMove(char board[3][3]) {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = AI;
}

int minimax(char board[3][3], int depth, int isMaximizing) {
    int score = evaluateBoard(board);
    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (isBoardFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestScore = fmax(bestScore, minimax(board, depth + 1, 0));
                    board[i][j] = EMPTY;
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
                    bestScore = fmin(bestScore, minimax(board, depth + 1, 1));
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestScore;
    }
}

int evaluateBoard(char board[3][3]) {
    if (isWinner(board, AI)) return 10;
    if (isWinner(board, PLAYER)) return -10;
    return 0;
}