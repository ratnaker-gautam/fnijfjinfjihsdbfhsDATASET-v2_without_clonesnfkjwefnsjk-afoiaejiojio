//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
bool isWinner(char board[SIZE][SIZE], char player);
bool isDraw(char board[SIZE][SIZE]);
bool isValidMove(char board[SIZE][SIZE], int row, int col);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing);
int getBestMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    char currentPlayer = 'X'; // Player starts with 'X'
    
    initializeBoard(board);
    
    while (true) {
        printBoard(board);
        
        if (currentPlayer == 'X') {
            playerMove(board);
        } else {
            aiMove(board);
        }
        
        if (isWinner(board, currentPlayer)) {
            printBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }
        
        if (isDraw(board)) {
            printBoard(board);
            printf("It's a draw!\n");
            break;
        }
        
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X'; // Switch player
    }
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) 
            printf("---+---+---\n");
    }
    printf("\n");
}

bool isWinner(char board[SIZE][SIZE], char player) {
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

bool isDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ')
                return false;
    return true;
}

bool isValidMove(char board[SIZE][SIZE], int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ';
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (true) {
        printf("Enter your move (row and column 0-2): ");
        scanf("%d %d", &row, &col);
        if (isValidMove(board, row, col)) {
            board[row][col] = 'X';
            break;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestMove = getBestMove(board);
    board[bestMove / SIZE][bestMove % SIZE] = 'O';
}

int minimax(char board[SIZE][SIZE], int depth, bool isMaximizing) {
    if (isWinner(board, 'O')) return 10;
    if (isWinner(board, 'X')) return -10;
    if (isDraw(board)) return 0;

    int bestScore = (isMaximizing) ? -1000 : 1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = (isMaximizing) ? 'O' : 'X';
                int score = minimax(board, depth + 1, !isMaximizing);
                board[i][j] = ' ';
                bestScore = (isMaximizing) ? (score > bestScore ? score : bestScore) : (score < bestScore ? score : bestScore);
            }
        }
    }
    return bestScore;
}

int getBestMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int move = -1;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int score = minimax(board, 0, false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    move = i * SIZE + j;
                }
            }
        }
    }
    return move;
}