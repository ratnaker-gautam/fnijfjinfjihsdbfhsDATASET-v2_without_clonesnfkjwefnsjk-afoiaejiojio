//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int evaluate(char board[SIZE][SIZE]);
int getAvailableMoves(char board[SIZE][SIZE], int moves[SIZE*SIZE][2]);
void makeMove(char board[SIZE][SIZE], int row, int col, char player);
void undoMove(char board[SIZE][SIZE], int row, int col);
void getAiBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int winner = 0;

    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (!isBoardFull(board) && winner == 0) {
        playerMove(board);
        printBoard(board);
        winner = checkWinner(board);
        if (winner != 0 || isBoardFull(board)) break;
        
        printf("AI is making its move...\n");
        aiMove(board);
        printBoard(board);
        winner = checkWinner(board);
    }

    if (winner == PLAYER_X) {
        printf("Congratulations! You win!\n");
    } else if (winner == PLAYER_O) {
        printf("AI wins! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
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
        if (i < SIZE - 1) printf("---|---|---\n");
    }
    printf("\n");
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == EMPTY)
                return 0;
    return 1;
}

int checkWinner(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return board[i][0];
        
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return board[0][i];
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0];
    
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2];

    return 0; // No winner
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    do {
        printf("Enter your move (row and column 0-2, space separated): ");
        scanf("%d %d", &row, &col);
    } while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY);

    makeMove(board, row, col, PLAYER_X);
}

void aiMove(char board[SIZE][SIZE]) {
    int bestRow, bestCol;
    getAiBestMove(board, &bestRow, &bestCol);
    makeMove(board, bestRow, bestCol, PLAYER_O);
}

void getAiBestMove(char board[SIZE][SIZE], int *bestRow, int *bestCol) {
    int bestScore = -1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER_O; // AI move
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY; // Undo move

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
    int score = evaluate(board);
    if (score == 10) return score - depth; // AI win
    if (score == -10) return score + depth; // Player win
    if (isBoardFull(board)) return 0; // Draw

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O; // AI move
                    best = best > minimax(board, depth + 1, 0) ? best : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_X; // Player move
                    best = best < minimax(board, depth + 1, 1) ? best : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

int evaluate(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == PLAYER_O) return 10;
            else if (board[i][0] == PLAYER_X) return -10;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == PLAYER_O) return 10;
            else if (board[0][i] == PLAYER_X) return -10;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER_O) return 10;
        else if (board[0][0] == PLAYER_X) return -10;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER_O) return 10;
        else if (board[0][2] == PLAYER_X) return -10;
    }
    return 0; // No winning condition
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    board[row][col] = player;
}

void undoMove(char board[SIZE][SIZE], int row, int col) {
    board[row][col] = EMPTY;
}