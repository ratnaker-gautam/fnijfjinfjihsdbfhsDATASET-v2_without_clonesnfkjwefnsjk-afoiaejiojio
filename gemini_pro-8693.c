//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Types */
typedef enum {
    FREE,
    WHITE,
    BLACK
} Color;

typedef struct {
    Color color;
    int x;
    int y;
} Piece;

typedef struct {
    Piece board[8][8];
} Board;

typedef struct {
    int x;
    int y;
    int score;
} Move;

/* Functions */
void initBoard(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->board[i][j].color = FREE;
            board->board[i][j].x = i;
            board->board[i][j].y = j;
        }
    }

    for (int i = 0; i < 8; i++) {
        board->board[1][i].color = BLACK;
        board->board[6][i].color = WHITE;
    }

    for (int i = 0; i < 8; i++) {
        board->board[0][i].color = BLACK;
        board->board[7][i].color = WHITE;
    }
}

void printBoard(Board *board) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < 8; j++) {
            switch (board->board[i][j].color) {
                case FREE:
                    printf("·");
                    break;
                case WHITE:
                    printf("W");
                    break;
                case BLACK:
                    printf("B");
                    break;
            }
        }
        printf("\n");
    }
}

int isValidMove(Board *board, Piece piece, int x, int y) {
    if (x < 0 || x > 7 || y < 0 || y > 7) {
        return 0;
    }

    if (board->board[x][y].color == piece.color) {
        return 0;
    }

    return 1;
}

int getScore(Board *board, Move move) {
    int score = 0;

    if (board->board[move.x][move.y].color == WHITE) {
        score += 1;
    } else if (board->board[move.x][move.y].color == BLACK) {
        score -= 1;
    }

    return score;
}

Move getBestMove(Board *board, Color color) {
    Move bestMove;
    bestMove.score = -1000;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board->board[i][j].color == color) {
                for (int x = 0; x < 8; x++) {
                    for (int y = 0; y < 8; y++) {
                        if (isValidMove(board, board->board[i][j], x, y)) {
                            Move move;
                            move.x = x;
                            move.y = y;
                            move.score = getScore(board, move);

                            if (move.score > bestMove.score) {
                                bestMove = move;
                            }
                        }
                    }
                }
            }
        }
    }

    return bestMove;
}

void makeMove(Board *board, Move move) {
    board->board[move.x][move.y].color = board->board[move.x][move.y].color;
    board->board[move.x][move.y].x = move.x;
    board->board[move.x][move.y].y = move.y;
}

int main() {
    Board board;
    initBoard(&board);
    printBoard(&board);

    while (1) {
        Move move = getBestMove(&board, WHITE);
        makeMove(&board, move);
        printBoard(&board);

        move = getBestMove(&board, BLACK);
        makeMove(&board, move);
        printBoard(&board);
    }

    return 0;
}