//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

char board[3][3];

// Function prototypes
void initializeBoard();
void printBoard();
int checkWin();
int minimax(int depth, int isMax);
int findBestMove();
void makeMove(int row, int col, char player);
int isBoardFull();
void playerMove();

int main() {
    initializeBoard();
    int gameStatus = 0;

    while (gameStatus == 0) {
        printBoard();
        playerMove();
        
        gameStatus = checkWin();
        if (gameStatus != 0) break;

        int bestMove = findBestMove();
        makeMove(bestMove / 3, bestMove % 3, AI);

        gameStatus = checkWin();
    }

    printBoard();
    if (gameStatus == 1) {
        printf("Congratulations! You win!\n");
    } else if (gameStatus == -1) {
        printf("AI wins! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}

void initializeBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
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

int checkWin() {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return (board[i][0] == PLAYER) ? 1 : -1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return (board[0][i] == PLAYER) ? 1 : -1;
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return (board[0][0] == PLAYER) ? 1 : -1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return (board[0][2] == PLAYER) ? 1 : -1;

    // Check for draw
    if (isBoardFull()) return 0;

    return -2; // Game continues
}

int isBoardFull() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY) return 0;
    return 1; // Board is full
}

void makeMove(int row, int col, char player) {
    board[row][col] = player;
}

int minimax(int depth, int isMax) {
    int score = checkWin();

    // If AI has won
    if (score == -1) return score;

    // If player has won
    if (score == 1) return score;

    // If no moves left
    if (isBoardFull()) return 0;

    if (isMax) {
        int best = -1000;
        // Traverse all cells
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI; // AI move
                    best = best > minimax(depth + 1, !isMax) ? best : minimax(depth + 1, !isMax);
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        // Traverse all cells
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER; // Player move
                    best = best < minimax(depth + 1, !isMax) ? best : minimax(depth + 1, !isMax);
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return best;
    }
}

int findBestMove() {
    int bestValue = -1000;
    int bestMove = -1;

    // Traverse all cells
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI; // Make move
                int moveValue = minimax(0, 0);
                board[i][j] = EMPTY; // Undo move

                if (moveValue > bestValue) {
                    bestMove = i * 3 + j; // Store move index
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}

void playerMove() {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            makeMove(row, col, PLAYER);
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}