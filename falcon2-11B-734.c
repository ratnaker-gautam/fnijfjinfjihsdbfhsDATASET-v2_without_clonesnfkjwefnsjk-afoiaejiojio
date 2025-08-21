//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printBoard(int board[3][3]) {
    printf("---------\n");
    for (int i = 0; i < 3; i++) {
        printf("| ");
        for (int j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("|\n");
    }
    printf("---------\n");
}

int getMove(int board[3][3], int* move) {
    int bestMove = 0;
    int bestScore = -100;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int score = evaluateBoard(board, i, j);
            if (score > bestScore) {
                bestScore = score;
                bestMove = i * 3 + j;
            }
        }
    }
    *move = bestMove;
    return bestMove;
}

int evaluateBoard(int board[3][3], int row, int col) {
    int score = 0;

    for (int i = 0; i < 3; i++) {
        if (board[i][row] == 1 && board[i][col] == 1) {
            score += 1;
        } else if (board[i][row] == 2 && board[i][col] == 2) {
            score += 1;
        } else if (board[i][row] == 3 && board[i][col] == 3) {
            score += 1;
        } else if (board[i][row] == 4 && board[i][col] == 4) {
            score += 1;
        }
    }

    if (board[row][col] == 5) {
        score += 1;
    } else if (board[row][col] == 6) {
        score += 1;
    } else if (board[row][col] == 7) {
        score += 1;
    } else if (board[row][col] == 8) {
        score += 1;
    }

    return score;
}

void playGame(int board[3][3]) {
    int move;
    int player = 1;

    while (1) {
        printf("Player %d's turn.\n", player);
        if (evaluateBoard(board, 0, 0) >= 3 || evaluateBoard(board, 0, 1) >= 3 || evaluateBoard(board, 0, 2) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 1, 0) >= 3 || evaluateBoard(board, 1, 1) >= 3 || evaluateBoard(board, 1, 2) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 2, 0) >= 3 || evaluateBoard(board, 2, 1) >= 3 || evaluateBoard(board, 2, 2) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 0, 3) >= 3 || evaluateBoard(board, 1, 3) >= 3 || evaluateBoard(board, 2, 3) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 0, 4) >= 3 || evaluateBoard(board, 1, 4) >= 3 || evaluateBoard(board, 2, 4) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 0, 5) >= 3 || evaluateBoard(board, 1, 5) >= 3 || evaluateBoard(board, 2, 5) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 0, 6) >= 3 || evaluateBoard(board, 1, 6) >= 3 || evaluateBoard(board, 2, 6) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 0, 7) >= 3 || evaluateBoard(board, 1, 7) >= 3 || evaluateBoard(board, 2, 7) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }
        if (evaluateBoard(board, 0, 8) >= 3 || evaluateBoard(board, 1, 8) >= 3 || evaluateBoard(board, 2, 8) >= 3) {
            printf("Player %d wins!\n", player);
            break;
        }

        if (player == 1) {
            move = getMove(board, &move);
            if (move!= 0) {
                board[move / 3][move % 3] = 3;
                player = 2;
            }
        } else {
            move = getMove(board, &move);
            if (move!= 0) {
                board[move / 3][move % 3] = 2;
                player = 1;
            }
        }
    }

    printBoard(board);
}

int main() {
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    srand(time(NULL));
    playGame(board);
    return 0;
}