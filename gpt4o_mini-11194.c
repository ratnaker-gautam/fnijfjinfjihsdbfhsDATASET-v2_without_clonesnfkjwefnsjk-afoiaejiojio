//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define SIZE 8

char board[SIZE][SIZE];
char currentPlayer = 'X';

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard() {
    printf("\n  A B C D E F G H\n"); // Column headers
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(int x1, int y1, int x2, int y2) {
    if (x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE) return false;
    if (board[x1][y1] == '-' || board[x2][y2] != '-') return false; // Must capture or move
    return true;
}

void makeMove(int x1, int y1, int x2, int y2) {
    board[x2][y2] = board[x1][y1];
    board[x1][y1] = '-';
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

int evaluatePosition() {
    int total = 0;
    // Simple evaluation: X = 1, O = -1
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 'X') total += 1;
            else if (board[i][j] == 'O') total -= 1;
        }
    }
    return total;
}

int minimax(int depth, bool isMaximizing) {
    int score = evaluatePosition();
    if (score >= 1) return score - depth;
    if (score <= -1) return score + depth;

    if (depth == 0) return 0;

    if (isMaximizing) {
        int best = -1000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                if (board[x][y] == 'X') {
                    for (int destX = 0; destX < SIZE; destX++) {
                        for (int destY = 0; destY < SIZE; destY++) {
                            if (isValidMove(x, y, destX, destY)) {
                                char backup = board[destX][destY];
                                makeMove(x, y, destX, destY);
                                int moveValue = minimax(depth - 1, false);
                                best = best > moveValue ? best : moveValue;
                                // Undo Move
                                board[x][y] = 'X';
                                board[destX][destY] = backup;
                            }
                        }
                    }
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                if (board[x][y] == 'O') {
                    for (int destX = 0; destX < SIZE; destX++) {
                        for (int destY = 0; destY < SIZE; destY++) {
                            if (isValidMove(x, y, destX, destY)) {
                                char backup = board[destX][destY];
                                makeMove(x, y, destX, destY);
                                int moveValue = minimax(depth - 1, true);
                                best = best < moveValue ? best : moveValue;
                                // Undo Move
                                board[x][y] = 'O';
                                board[destX][destY] = backup;
                            }
                        }
                    }
                }
            }
        }
        return best;
    }
}

void aiMove() {
    int bestValue = -1000;
    int bestX = -1, bestY = -1, bestDestX = -1, bestDestY = -1;

    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if (board[x][y] == 'X') {
                for (int destX = 0; destX < SIZE; destX++) {
                    for (int destY = 0; destY < SIZE; destY++) {
                        if (isValidMove(x, y, destX, destY)) {
                            char backup = board[destX][destY];
                            makeMove(x, y, destX, destY);
                            int moveValue = minimax(3, false);
                            // Undo Move
                            board[x][y] = 'X';
                            board[destX][destY] = backup;

                            if (moveValue > bestValue) {
                                bestX = x;
                                bestY = y;
                                bestDestX = destX;
                                bestDestY = destY;
                                bestValue = moveValue;
                            }
                        }
                    }
                }
            }
        }
    }
    makeMove(bestX, bestY, bestDestX, bestDestY);
}

int main() {
    printf("=== Futuristic Chess AI ===\n");
    initializeBoard();
    printBoard();

    while (true) {
        int x1, y1, x2, y2;
        if (currentPlayer == 'X') {
            printf("Player X's Turn. Enter your move (e.g., 'A2 A3'): ");
            char move[10];
            scanf(" %s", move);
            x1 = SIZE - (move[1] - '0') - 1;
            y1 = move[0] - 'A';
            x2 = SIZE - (move[4] - '0') - 1;
            y2 = move[3] - 'A';

            if (isValidMove(x1, y1, x2, y2)) {
                makeMove(x1, y1, x2, y2);
                switchPlayer();
            } else {
                printf("Invalid move. Try again.\n");
            }

        } else {
            printf("AI O is thinking...\n");
            aiMove();
            switchPlayer();
        }

        printBoard();
        sleep(1); // Slow down the game for better visibility
    }

    return 0;
}