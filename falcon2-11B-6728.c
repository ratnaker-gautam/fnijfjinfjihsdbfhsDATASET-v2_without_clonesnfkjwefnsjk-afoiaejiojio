//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Function to print the board
void printBoard(int board[][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%c ", board[i][j] + 'a');
        }
        printf("\n");
    }
}

// Function to check if the game is over
int isGameOver(int board[][3], int player) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
        if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
            return 1;
        }
        if (board[2][0] == player && board[1][1] == player && board[0][2] == player) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the player can win by placing the marker in the current position
int canWin(int board[][3], int player, int position) {
    int i, j;
    for (i = 0; i < 3; i++) {
        if (board[i][position] == 0) {
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (board[position][i] == 0) {
            return 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (board[2 - i][position] == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the player can force a draw
int canDraw(int board[][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if the player can force the opponent to win
int canForceWin(int board[][3], int player) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if the player can force a draw
int canForceDraw(int board[][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to choose the best move
int chooseBestMove(int board[][3], int player) {
    int i, j;
    int bestScore = -1;
    int bestMove = -1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            int score = 0;
            if (board[i][j] == 0) {
                if (canWin(board, player, j)) {
                    score += 10;
                }
                if (canDraw(board)) {
                    score += 10;
                }
                if (canForceWin(board, player)) {
                    score += 5;
                }
                if (canForceDraw(board)) {
                    score += 5;
                }
                if (canWin(board, player, j) || canDraw(board) || canForceWin(board, player) || canForceDraw(board)) {
                    bestScore = score;
                    bestMove = j;
                }
            }
        }
    }
    return bestMove;
}

// Function to choose the best move for the opponent
int chooseOpponentBestMove(int board[][3], int player) {
    int i, j;
    int bestScore = -1;
    int bestMove = -1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            int score = 0;
            if (board[i][j] == 0) {
                if (canWin(board, -player, j)) {
                    score += 10;
                }
                if (canDraw(board)) {
                    score += 10;
                }
                if (canForceWin(board, -player)) {
                    score += 5;
                }
                if (canForceDraw(board)) {
                    score += 5;
                }
                if (canWin(board, -player, j) || canDraw(board) || canForceWin(board, -player) || canForceDraw(board)) {
                    bestScore = score;
                    bestMove = j;
                }
            }
        }
    }
    return bestMove;
}

// Function to make a move
int makeMove(int board[][3], int player, int position) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                board[i][j] = player;
                if (canWin(board, player, j)) {
                    return 1;
                }
                if (canDraw(board)) {
                    return 1;
                }
                if (canForceWin(board, player)) {
                    return 1;
                }
                if (canForceDraw(board)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Function to print the current board
void printBoardCurrent(int board[][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%c ", board[i][j] + 'a');
        }
        printf("\n");
    }
}

// Function to check if the player has won
int checkWin(int board[][3], int player) {
    int i, j;
    for (i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
        if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
            return 1;
        }
        if (board[2][0] == player && board[1][1] == player && board[0][2] == player) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the game is a draw
int isDraw(int board[][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    int board[3][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
    int player = 1;
    int bestMove;
    int moveCount = 0;
    int drawCount = 0;
    int winCount = 0;
    while (1) {
        printBoardCurrent(board);
        bestMove = chooseBestMove(board, player);
        if (bestMove == -1) {
            printf("It's a draw!\n");
            drawCount++;
            break;
        }
        if (makeMove(board, player, bestMove)) {
            winCount++;
            break;
        }
        if (moveCount >= 100) {
            printf("It's a draw!\n");
            drawCount++;
            break;
        }
        player = -player;
        bestMove = chooseOpponentBestMove(board, player);
        if (bestMove == -1) {
            printf("It's a draw!\n");
            drawCount++;
            break;
        }
        if (makeMove(board, -player, bestMove)) {
            winCount++;
            break;
        }
        moveCount++;
    }
    printf("Player %d wins!\n", player);
    return 0;
}