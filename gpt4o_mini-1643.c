//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define PLAYER_X 1
#define PLAYER_O 2
#define EMPTY 0
#define SIZE 3

void initializeBoard(int board[SIZE][SIZE]);
void printBoard(int board[SIZE][SIZE]);
int checkWinner(int board[SIZE][SIZE]);
int isBoardFull(int board[SIZE][SIZE]);
void playerMove(int board[SIZE][SIZE], int player);
void aiMove(int board[SIZE][SIZE], int player);
int minimax(int board[SIZE][SIZE], int depth, int isMaximizing);
int evaluateBoard(int board[SIZE][SIZE]);

int main() {
    int board[SIZE][SIZE];
    initializeBoard(board);

    int currentPlayer = PLAYER_X;

    while (1) {
        printBoard(board);
        
        if (currentPlayer == PLAYER_X) {
            playerMove(board, currentPlayer);
        } else {
            aiMove(board, currentPlayer);
        }

        int winner = checkWinner(board);
        if (winner == PLAYER_X) {
            printBoard(board);
            printf("Player X wins!\n");
            break;
        } else if (winner == PLAYER_O) {
            printBoard(board);
            printf("Player O wins!\n");
            break;
        } else if (isBoardFull(board)) {
            printBoard(board);
            printf("The game is a draw!\n");
            break;
        }

        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}

void initializeBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER_X) {
                printf(" X ");
            } else if (board[i][j] == PLAYER_O) {
                printf(" O ");
            } else {
                printf("   ");
            }
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("-----------\n");
        }
    }
    printf("\n");
}

int checkWinner(int board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return board[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < SIZE; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return board[0][i];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return board[0][2];
    }

    return EMPTY;
}

int isBoardFull(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove(int board[SIZE][SIZE], int player) {
    int row, col;
    
    while (1) {
        printf("Player X, enter your move (row and column): ");
        scanf("%d %d", &row, &col);

        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(int board[SIZE][SIZE], int player) {
    int bestValue = -1000;
    int bestMoveRow = -1;
    int bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = player; // Make the move
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY; // Undo the move

                if (moveValue > bestValue) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }

    board[bestMoveRow][bestMoveCol] = player;
    printf("AI Player O has moved to (%d, %d)\n", bestMoveRow, bestMoveCol);
}

int minimax(int board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = evaluateBoard(board);
    
    if (score == 10) return score - depth; // AI wins
    if (score == -10) return score + depth; // Player wins
    if (isBoardFull(board)) return 0; // Draw

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER_O;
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
                    board[i][j] = PLAYER_X;
                    best = best < minimax(board, depth + 1, 1) ? best : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

int evaluateBoard(int board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == PLAYER_O) return 10;
            else if (board[i][0] == PLAYER_X) return -10;
        }
    }

    // Check columns
    for (int i = 0; i < SIZE; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == PLAYER_O) return 10;
            else if (board[0][i] == PLAYER_X) return -10;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER_O) return 10;
        else if (board[0][0] == PLAYER_X) return -10;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER_O) return 10;
        else if (board[0][2] == PLAYER_X) return -10;
    }

    return 0;
}