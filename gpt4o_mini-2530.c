//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int isBoardFull(char board[SIZE][SIZE]);
void makeMove(char board[SIZE][SIZE], int row, int col, char player);
void undoMove(char board[SIZE][SIZE], int row, int col);
void bestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol);

int main() {
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };
    
    int row, col, gameStatus = 0;
    
    printf("Welcome to Tic-Tac-Toe!\n");
    printBoard(board);
    
    while (gameStatus == 0) {
        // Player's Turn
        printf("Enter your move (row and column) (0, 1, or 2): ");
        scanf("%d %d", &row, &col);
        
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        
        makeMove(board, row, col, PLAYER);
        printBoard(board);
        
        // Check for end of game
        gameStatus = checkWin(board);
        if (gameStatus != 0) break;

        // AI's Turn
        printf("AI is making its move...\n");
        bestMove(board, &row, &col);
        makeMove(board, row, col, AI);
        printBoard(board);
        
        gameStatus = checkWin(board);
    }
    
    // Determine the result
    if (gameStatus == 1) {
        printf("You win!\n");
    } else if (gameStatus == -1) {
        printf("AI wins!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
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
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns for victory
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) 
            return board[i][0] == PLAYER ? 1 : -1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) 
            return board[0][i] == PLAYER ? 1 : -1;
    }
    
    // Check diagonals for victory
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0] == PLAYER ? 1 : -1;
    
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2] == PLAYER ? 1 : -1;

    // Check for draw
    if (isBoardFull(board)) return 0;

    return 2; // Game still running
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    board[row][col] = player;
}

void undoMove(char board[SIZE][SIZE], int row, int col) {
    board[row][col] = EMPTY;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWin(board);
    
    if (score == 1) return -10 + depth;
    if (score == -1) return 10 - depth;
    if (score == 0) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    makeMove(board, i, j, AI);
                    int currentScore = minimax(board, depth + 1, 0);
                    undoMove(board, i, j);
                    bestScore = currentScore > bestScore ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    makeMove(board, i, j, PLAYER);
                    int currentScore = minimax(board, depth + 1, 1);
                    undoMove(board, i, j);
                    bestScore = currentScore < bestScore ? currentScore : bestScore;
                }
            }
        }
        return bestScore;
    }
}

void bestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol) {
    int bestValue = -1000;
    *bestRow = -1;
    *bestCol = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                makeMove(board, i, j, AI);
                int moveValue = minimax(board, 0, 0);
                undoMove(board, i, j);
                if (moveValue > bestValue) {
                    *bestRow = i;
                    *bestCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }
}