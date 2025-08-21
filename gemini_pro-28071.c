//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0
#define KING 4

typedef struct {
    int color;
    int king;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void printBoard(Board board) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board.board[i][j].color) {
                case RED:
                    printf(" R ");
                    break;
                case BLACK:
                    printf(" B ");
                    break;
                case KING:
                    printf(" K ");
                    break;
                default:
                    printf("   ");
                    break;
            }
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int main() {
    srand(time(NULL));

    Board board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    board.board[i][j].color = BLACK;
                } else if (i > 4) {
                    board.board[i][j].color = RED;
                } else {
                    board.board[i][j].color = EMPTY;
                }
            } else {
                board.board[i][j].color = EMPTY;
            }
            board.board[i][j].king = 0;
        }
    }

    int turn = RED;
    int gameOver = 0;
    while (!gameOver) {
        printBoard(board);

        int fromX, fromY, toX, toY;
        printf("Player %d's turn\n", turn);
        printf("From: ");
        scanf("%d %d", &fromX, &fromY);
        printf("To: ");
        scanf("%d %d", &toX, &toY);

        if (board.board[fromX - 1][fromY - 1].color != turn || board.board[fromX - 1][fromY - 1].color == EMPTY) {
            printf("Invalid move\n");
            continue;
        }

        if (abs(toX - fromX) == 1 && abs(toY - fromY) == 1) {
            board.board[toX - 1][toY - 1] = board.board[fromX - 1][fromY - 1];
            board.board[fromX - 1][fromY - 1].color = EMPTY;
        } else if (abs(toX - fromX) == 2 && abs(toY - fromY) == 2) {
            int jumpX = (fromX + toX) / 2;
            int jumpY = (fromY + toY) / 2;
            if (board.board[jumpX - 1][jumpY - 1].color == (turn == RED ? BLACK : RED)) {
                board.board[toX - 1][toY - 1] = board.board[fromX - 1][fromY - 1];
                board.board[fromX - 1][fromY - 1].color = EMPTY;
                board.board[jumpX - 1][jumpY - 1].color = EMPTY;
                if (toX == 1 || toX == 8) {
                    board.board[toX - 1][toY - 1].king = 1;
                }
            } else {
                printf("Invalid move\n");
                continue;
            }
        } else {
            printf("Invalid move\n");
            continue;
        }

        if (toX == 1 || toX == 8) {
            board.board[toX - 1][toY - 1].king = 1;
        }

        int redCount = 0;
        int blackCount = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board.board[i][j].color == RED) {
                    redCount++;
                } else if (board.board[i][j].color == BLACK) {
                    blackCount++;
                }
            }
        }

        if (redCount == 0) {
            printf("Black wins!\n");
            gameOver = 1;
        } else if (blackCount == 0) {
            printf("Red wins!\n");
            gameOver = 1;
        }

        turn = (turn == RED ? BLACK : RED);
    }

    return 0;
}