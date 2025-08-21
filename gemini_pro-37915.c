//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    WHITE, BLACK, EMPTY
} piece_color;

typedef enum {
    PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
} piece_type;

typedef struct {
    piece_color color;
    piece_type type;
} piece;

typedef struct {
    piece pieces[BOARD_SIZE][BOARD_SIZE];
} board;

void print_board(board* b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            piece p = b->pieces[i][j];
            if (p.color == WHITE) {
                printf("W");
            } else if (p.color == BLACK) {
                printf("B");
            } else {
                printf(".");
            }
            switch (p.type) {
                case PAWN:
                    printf("P");
                    break;
                case ROOK:
                    printf("R");
                    break;
                case KNIGHT:
                    printf("N");
                    break;
                case BISHOP:
                    printf("B");
                    break;
                case QUEEN:
                    printf("Q");
                    break;
                case KING:
                    printf("K");
                    break;
            }
        }
        printf("\n");
    }
}

bool is_valid_move(board* b, int from_x, int from_y, int to_x, int to_y) {
    piece p = b->pieces[from_y][from_x];
    if (p.color == EMPTY) {
        return false;
    }
    switch (p.type) {
        case PAWN:
            if (p.color == WHITE) {
                if (to_y - from_y == 1) {
                    return true;
                } else if (from_y == 1 && to_y - from_y == 2) {
                    return true;
                }
            } else {
                if (to_y - from_y == -1) {
                    return true;
                } else if (from_y == 6 && to_y - from_y == -2) {
                    return true;
                }
            }
            break;
        case ROOK:
            if (from_x == to_x || from_y == to_y) {
                return true;
            }
            break;
        case KNIGHT:
            if ((abs(to_x - from_x) == 2 && abs(to_y - from_y) == 1) || (abs(to_x - from_x) == 1 && abs(to_y - from_y) == 2)) {
                return true;
            }
            break;
        case BISHOP:
            if (abs(to_x - from_x) == abs(to_y - from_y)) {
                return true;
            }
            break;
        case QUEEN:
            if (abs(to_x - from_x) == abs(to_y - from_y) || (from_x == to_x || from_y == to_y)) {
                return true;
            }
            break;
        case KING:
            if (abs(to_x - from_x) <= 1 && abs(to_y - from_y) <= 1) {
                return true;
            }
            break;
    }
    return false;
}

void make_move(board* b, int from_x, int from_y, int to_x, int to_y) {
    piece p = b->pieces[from_y][from_x];
    b->pieces[to_y][to_x] = p;
    b->pieces[from_y][from_x] = (piece) {EMPTY, EMPTY};
}

int main() {
    board b;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            b.pieces[i][j] = (piece) {EMPTY, EMPTY};
        }
    }
    b.pieces[0][0] = (piece) {WHITE, ROOK};
    b.pieces[0][1] = (piece) {WHITE, KNIGHT};
    b.pieces[0][2] = (piece) {WHITE, BISHOP};
    b.pieces[0][3] = (piece) {WHITE, QUEEN};
    b.pieces[0][4] = (piece) {WHITE, KING};
    b.pieces[0][5] = (piece) {WHITE, BISHOP};
    b.pieces[0][6] = (piece) {WHITE, KNIGHT};
    b.pieces[0][7] = (piece) {WHITE, ROOK};
    b.pieces[1][0] = (piece) {WHITE, PAWN};
    b.pieces[1][1] = (piece) {WHITE, PAWN};
    b.pieces[1][2] = (piece) {WHITE, PAWN};
    b.pieces[1][3] = (piece) {WHITE, PAWN};
    b.pieces[1][4] = (piece) {WHITE, PAWN};
    b.pieces[1][5] = (piece) {WHITE, PAWN};
    b.pieces[1][6] = (piece) {WHITE, PAWN};
    b.pieces[1][7] = (piece) {WHITE, PAWN};
    b.pieces[7][0] = (piece) {BLACK, ROOK};
    b.pieces[7][1] = (piece) {BLACK, KNIGHT};
    b.pieces[7][2] = (piece) {BLACK, BISHOP};
    b.pieces[7][3] = (piece) {BLACK, QUEEN};
    b.pieces[7][4] = (piece) {BLACK, KING};
    b.pieces[7][5] = (piece) {BLACK, BISHOP};
    b.pieces[7][6] = (piece) {BLACK, KNIGHT};
    b.pieces[7][7] = (piece) {BLACK, ROOK};
    b.pieces[6][0] = (piece) {BLACK, PAWN};
    b.pieces[6][1] = (piece) {BLACK, PAWN};
    b.pieces[6][2] = (piece) {BLACK, PAWN};
    b.pieces[6][3] = (piece) {BLACK, PAWN};
    b.pieces[6][4] = (piece) {BLACK, PAWN};
    b.pieces[6][5] = (piece) {BLACK, PAWN};
    b.pieces[6][6] = (piece) {BLACK, PAWN};
    b.pieces[6][7] = (piece) {BLACK, PAWN};
    print_board(&b);
    if (is_valid_move(&b, 1, 0, 3, 2)) {
        make_move(&b, 1, 0, 3, 2);
        print_board(&b);
    }
    return 0;
}