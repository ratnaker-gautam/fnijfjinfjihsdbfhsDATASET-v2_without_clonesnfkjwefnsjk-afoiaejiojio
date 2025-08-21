//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint64_t u64;

#define NOT_A_SQUARE 63
#define MAX_PLY 8

typedef enum {
    COLOR_WHITE,
    COLOR_BLACK
} color_t;

typedef enum {
    PIECE_PAWN,
    PIECE_KNIGHT,
    PIECE_BISHOP,
    PIECE_ROOK,
    PIECE_QUEEN,
    PIECE_KING
} piece_t;

typedef struct {
    color_t color;
    piece_t type;
    int square;
} piece_state_t;

typedef struct {
    uint64_t keys[2];
    int en_passant_square;
    int castling_rights;
    int halfmove_clock;
    int fullmove_number;
} game_state_t;

typedef struct {
    game_state_t gamestate;
    piece_state_t pieces[32];
    int ply;
    int to_move;
    int moves[MAX_PLY*2];
} position_t;

void init_position(position_t *pos) {
    pos->gamestate.keys[0] = 0;
    pos->gamestate.keys[1] = 0;
    pos->gamestate.en_passant_square = NOT_A_SQUARE;
    pos->gamestate.castling_rights = 0;
    pos->gamestate.halfmove_clock = 0;
    pos->gamestate.fullmove_number = 1;
    pos->ply = 0;
    pos->to_move = COLOR_WHITE;
    for (int i = 0; i < 32; i++) {
        pos->pieces[i].color = COLOR_WHITE;
        pos->pieces[i].type = PIECE_PAWN;
        pos->pieces[i].square = NOT_A_SQUARE;
    }
    // White pieces
    pos->pieces[0].type = PIECE_ROOK;
    pos->pieces[0].square = 0;
    pos->pieces[1].type = PIECE_KNIGHT;
    pos->pieces[1].square = 1;
    pos->pieces[2].type = PIECE_BISHOP;
    pos->pieces[2].square = 2;
    pos->pieces[3].type = PIECE_QUEEN;
    pos->pieces[3].square = 3;
    pos->pieces[4].type = PIECE_KING;
    pos->pieces[4].square = 4;
    pos->pieces[5].type = PIECE_BISHOP;
    pos->pieces[5].square = 5;
    pos->pieces[6].type = PIECE_KNIGHT;
    pos->pieces[6].square = 6;
    pos->pieces[7].type = PIECE_ROOK;
    pos->pieces[7].square = 7;
    for (int i = 8; i < 16; i++) {
        pos->pieces[i].type = PIECE_PAWN;
        pos->pieces[i].square = i - 8;
    }
    // Black pieces
    pos->pieces[16].type = PIECE_ROOK;
    pos->pieces[16].square = 56;
    pos->pieces[17].type = PIECE_KNIGHT;
    pos->pieces[17].square = 57;
    pos->pieces[18].type = PIECE_BISHOP;
    pos->pieces[18].square = 58;
    pos->pieces[19].type = PIECE_QUEEN;
    pos->pieces[19].square = 59;
    pos->pieces[20].type = PIECE_KING;
    pos->pieces[20].square = 60;
    pos->pieces[21].type = PIECE_BISHOP;
    pos->pieces[21].square = 61;
    pos->pieces[22].type = PIECE_KNIGHT;
    pos->pieces[22].square = 62;
    pos->pieces[23].type = PIECE_ROOK;
    pos->pieces[23].square = 63;
    for (int i = 24; i < 32; i++) {
        pos->pieces[i].type = PIECE_PAWN;
        pos->pieces[i].square = i + 8;
    }
}

int main() {
    position_t pos;
    init_position(&pos);
    printf("Initial position:\n");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int square = i * 8 + j;
            for (int k = 0; k < 32; k++) {
                if (pos.pieces[k].square == square) {
                    char piece = ' ';
                    switch (pos.pieces[k].type) {
                        case PIECE_PAWN:
                            piece = 'P';
                            break;
                        case PIECE_KNIGHT:
                            piece = 'N';
                            break;
                        case PIECE_BISHOP:
                            piece = 'B';
                            break;
                        case PIECE_ROOK:
                            piece = 'R';
                            break;
                        case PIECE_QUEEN:
                            piece = 'Q';
                            break;
                        case PIECE_KING:
                            piece = 'K';
                            break;
                    }
                    printf("%c", pos.pieces[k].color == COLOR_WHITE ? piece : tolower(piece));
                }
            }
            if (j < 7) {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}