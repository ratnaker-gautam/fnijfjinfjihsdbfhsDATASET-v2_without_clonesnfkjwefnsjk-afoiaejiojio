//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Size of the board
#define SIZE 3

// Function prototypes
void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);

int main() {
    char board[SIZE][SIZE] = { {' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '} };
    int gameStatus = 0; // 0 - ongoing, 1 - player wins, -1 - AI wins, 2 - draw

    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    while (gameStatus == 0) {
        playerMove(board);
        gameStatus = checkWin(board);
        if (gameStatus != 0) break;
        
        aiMove(board);
        gameStatus = checkWin(board);
        printBoard(board);
    }

    if (gameStatus == 1) {
        printf("Congratulations! You win!\n");
    } else if (gameStatus == -1) {
        printf("AI wins! Better luck next time!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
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

int checkWin(char board[SIZE][SIZE]) {
    int winningCombination[8][3] = {
        {0, 0, 0, 1, 0, 2}, // row 1
        {1, 0, 1, 1, 1, 2}, // row 2
        {2, 0, 2, 1, 2, 2}, // row 3
        {0, 0, 1, 0, 2, 0}, // col 1
        {0, 1, 1, 1, 2, 1}, // col 2
        {0, 2, 1, 2, 2, 2}, // col 3
        {0, 0, 1, 1, 2, 2}, // diagonal
        {0, 2, 1, 1, 2, 0}  // anti-diagonal
    };

    for (int i = 0; i < 8; i++) {
        if (board[winningCombination[i][0]][winningCombination[i][1]] != ' ' &&
            board[winningCombination[i][0]][winningCombination[i][1]] == 
            board[winningCombination[i][2]][winningCombination[i][3]] &&
            board[winningCombination[i][0]][winningCombination[i][1]] == 
            board[winningCombination[i][4]][winningCombination[i][5]]) {
            return (board[winningCombination[i][0]][winningCombination[i][1]] == 'X') ? 1 : -1;
        }
    }
    
    return isBoardFull(board) ? 2 : 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1; 
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row [0-2] and column [0-2]): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = 'X'; // Player is 'X'
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestMoveRow = -1;
    int bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = 'O'; // AI is 'O'
                int moveValue = minimax(board, 0, 0);
                board[i][j] = ' '; // Undo the move
                if (moveValue > bestValue) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }
    board[bestMoveRow][bestMoveCol] = 'O'; // AI makes its best move
    printf("AI moves at (%d, %d)\n", bestMoveRow, bestMoveCol);
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = checkWin(board);

    if (score == 1) return -10 + depth; // Min for player
    if (score == -1) return 10 - depth; // Max for AI
    if (score == 2) return 0; // Tie

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O'; // AI's turn
                    bestValue = fmax(bestValue, minimax(board, depth + 1, 0));
                    board[i][j] = ' '; // Undo move
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X'; // Player's turn
                    bestValue = fmin(bestValue, minimax(board, depth + 1, 1));
                    board[i][j] = ' '; // Undo move
                }
            }
        }
        return bestValue;
    }
}