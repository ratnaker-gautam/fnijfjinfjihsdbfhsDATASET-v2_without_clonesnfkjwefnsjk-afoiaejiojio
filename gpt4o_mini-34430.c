//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void initializeBoard(char board[3][3]);
void printBoard(char board[3][3]);
int checkWinner(char board[3][3]);
int minimax(char board[3][3], int depth, int isMax);
int findBestMove(char board[3][3]);
void makeMove(char board[3][3], int row, int col, char player);
void undoMove(char board[3][3], int row, int col);
int isBoardFull(char board[3][3]);
void playGame();

int main() {
    printf("Welcome to Tic Tac Toe!\n");
    playGame();
    return 0;
}

void initializeBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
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

int checkWinner(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        // Check rows and columns
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)) {
            return (board[i][i] == PLAYER) ? 1 : 2;
        }
    }
    // Check diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)) {
        return (board[1][1] == PLAYER) ? 1 : 2;
    }
    return 0; // No winner
}

int minimax(char board[3][3], int depth, int isMax) {
    int score = checkWinner(board);
    if (score == 1) return -10 + depth; // Player wins
    if (score == 2) return 10 - depth;  // AI wins
    if (isBoardFull(board)) return 0;   // Draw

    if (isMax) {
        int bestVal = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestVal = (bestVal > minimax(board, depth + 1, !isMax)) ? bestVal : minimax(board, depth + 1, !isMax);
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    bestVal = (bestVal < minimax(board, depth + 1, !isMax)) ? bestVal : minimax(board, depth + 1, !isMax);
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return bestVal;
    }
}

int findBestMove(char board[3][3]) {
    int bestVal = -1000;
    int bestMove = -1; // Using a single number to keep row and column
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = EMPTY; // Undo move
                if (moveVal > bestVal) {
                    bestMove = i * 3 + j;
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

void makeMove(char board[3][3], int row, int col, char player) {
    board[row][col] = player;
}

void undoMove(char board[3][3], int row, int col) {
    board[row][col] = EMPTY;
}

int isBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) return 0; // Not full
        }
    }
    return 1; // Full
}

void playGame() {
    char board[3][3];
    initializeBoard(board);
    int currentPlayer = 1; // 1 for PLAYER, 2 for AI
    int moveRow, moveCol;
    
    while (1) {
        printBoard(board);
        int result = checkWinner(board);
        if (result == 1) {
            printf("Congratulations! You win!\n");
            break;
        } else if (result == 2) {
            printf("AI wins! Better luck next time.\n");
            break;
        } else if (isBoardFull(board)) {
            printf("It's a draw!\n");
            break;
        }

        if (currentPlayer == 1) {
            printf("Your turn! Enter row and column (0-2): ");
            scanf("%d %d", &moveRow, &moveCol);
            if (moveRow < 0 || moveRow > 2 || moveCol < 0 || moveCol > 2 || board[moveRow][moveCol] != EMPTY) {
                printf("Invalid move! Try again.\n");
                continue;
            }
            makeMove(board, moveRow, moveCol, PLAYER);
            currentPlayer = 2;
        } else {
            printf("AI is making a move...\n");
            int bestMove = findBestMove(board);
            moveRow = bestMove / 3;
            moveCol = bestMove % 3;
            makeMove(board, moveRow, moveCol, AI);
            currentPlayer = 1;
        }
    }

    printBoard(board);
    printf("Game Over! Thank you for playing!\n");
}