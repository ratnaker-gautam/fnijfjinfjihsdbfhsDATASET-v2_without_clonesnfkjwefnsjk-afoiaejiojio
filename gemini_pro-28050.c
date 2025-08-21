//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define WHITE_PAWN 1
#define BLACK_PAWN 2
#define WHITE_KNIGHT 3
#define BLACK_KNIGHT 4
#define WHITE_BISHOP 5
#define BLACK_BISHOP 6
#define WHITE_ROOK 7
#define BLACK_ROOK 8
#define WHITE_QUEEN 9
#define BLACK_QUEEN 10
#define WHITE_KING 11
#define BLACK_KING 12

typedef struct {
    int piece;
    bool color;
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

void print_board() {
    printf("   a b c d e f g h\n");
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        printf("%d ", rank + 1);
        for (int file = 0; file < BOARD_SIZE; file++) {
            Square square = board[rank][file];
            if (square.piece == EMPTY) {
                printf(" .");
            } else {
                char piece = square.color ? 'w' : 'b';
                switch (square.piece) {
                    case WHITE_PAWN:
                    case BLACK_PAWN:
                        printf(" %c", piece);
                        break;
                    case WHITE_KNIGHT:
                    case BLACK_KNIGHT:
                        printf(" %cN", piece);
                        break;
                    case WHITE_BISHOP:
                    case BLACK_BISHOP:
                        printf(" %cB", piece);
                        break;
                    case WHITE_ROOK:
                    case BLACK_ROOK:
                        printf(" %cR", piece);
                        break;
                    case WHITE_QUEEN:
                    case BLACK_QUEEN:
                        printf(" %cQ", piece);
                        break;
                    case WHITE_KING:
                    case BLACK_KING:
                        printf(" %cK", piece);
                        break;
                }
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the board
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            board[rank][file].piece = EMPTY;
            board[rank][file].color = false;
        }
    }

    // Place the pieces
    board[0][0].piece = WHITE_ROOK;
    board[0][1].piece = WHITE_KNIGHT;
    board[0][2].piece = WHITE_BISHOP;
    board[0][3].piece = WHITE_QUEEN;
    board[0][4].piece = WHITE_KING;
    board[0][5].piece = WHITE_BISHOP;
    board[0][6].piece = WHITE_KNIGHT;
    board[0][7].piece = WHITE_ROOK;
    for (int file = 0; file < BOARD_SIZE; file++) {
        board[1][file].piece = WHITE_PAWN;
        board[6][file].piece = BLACK_PAWN;
    }
    board[7][0].piece = BLACK_ROOK;
    board[7][1].piece = BLACK_KNIGHT;
    board[7][2].piece = BLACK_BISHOP;
    board[7][3].piece = BLACK_QUEEN;
    board[7][4].piece = BLACK_KING;
    board[7][5].piece = BLACK_BISHOP;
    board[7][6].piece = BLACK_KNIGHT;
    board[7][7].piece = BLACK_ROOK;

    // Print the board
    print_board();

    return 0;
}