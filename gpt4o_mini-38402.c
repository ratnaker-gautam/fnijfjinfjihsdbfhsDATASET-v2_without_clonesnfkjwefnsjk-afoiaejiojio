//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '
#define SIZE 3

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isWinning(char board[SIZE][SIZE], char player);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int evaluateBoard(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = PLAYER_X;
    
    initializeBoard(board);
    
    printf("Welcome to Tic Tac Toe!\n");
    
    while (1) {
        printBoard(board);
        
        if (currentPlayer == PLAYER_X) {
            playerMove(board);
        } else {
            aiMove(board);
        }
        
        if (isWinning(board, currentPlayer)) {
            printBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }
        
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    system("clear"); // Clear the terminal for better visibility
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
}

int isWinning(char board[SIZE][SIZE], char player) {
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

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;  // Found an empty space
            }
        }
    }
    return 1;  // No empty spaces
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 1 && row <= SIZE && col >= 1 && col <= SIZE && board[row - 1][col - 1] == EMPTY) {
            board[row - 1][col - 1] = PLAYER_X;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestRow = -1, bestCol = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O; // Simulate move
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY; // Undo move
                
                if (moveValue > bestValue) {
                    bestValue = moveValue;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }
    
    board[bestRow][bestCol] = PLAYER_O; // Make the best move
    printf("AI places O at (%d, %d)\n", bestRow + 1, bestCol + 1);
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = evaluateBoard(board);
    
    // AI is maximizing
    if (score == 10) return score - depth; 
    if (score == -10) return score + depth; 
    if (isBoardFull(board)) return 0;
    
    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
                    bestValue = fmax(bestValue, minimax(board, depth + 1, 0));
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_X;
                    bestValue = fmin(bestValue, minimax(board, depth + 1, 1));
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    }
}

int evaluateBoard(char board[SIZE][SIZE]) {
    if (isWinning(board, PLAYER_O)) return 10;
    if (isWinning(board, PLAYER_X)) return -10;
    return 0;
}