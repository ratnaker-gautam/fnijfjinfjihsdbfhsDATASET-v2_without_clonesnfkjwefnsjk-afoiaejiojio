//Falcon2-11B DATASET v1.0 Category: Chess engine ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEEN 8

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    char name[20];
    Coordinate position;
} Piece;

typedef struct {
    int size;
    Piece pieces[MAX_QUEEN];
} Board;

int main() {
    Board board;
    memset(&board, 0, sizeof(board));

    char queen_name[20] = "Queen";
    memcpy(board.pieces[0].name, queen_name, strlen(queen_name));
    board.pieces[0].position.x = 2;
    board.pieces[0].position.y = 2;

    char king_name[20] = "King";
    memcpy(board.pieces[1].name, king_name, strlen(king_name));
    board.pieces[1].position.x = 3;
    board.pieces[1].position.y = 3;

    char pawn_name[20] = "Pawn";
    memcpy(board.pieces[2].name, pawn_name, strlen(pawn_name));
    board.pieces[2].position.x = 4;
    board.pieces[2].position.y = 4;

    char bishop_name[20] = "Bishop";
    memcpy(board.pieces[3].name, bishop_name, strlen(bishop_name));
    board.pieces[3].position.x = 5;
    board.pieces[3].position.y = 5;

    char knight_name[20] = "Knight";
    memcpy(board.pieces[4].name, knight_name, strlen(knight_name));
    board.pieces[4].position.x = 6;
    board.pieces[4].position.y = 6;

    char rook_name[20] = "Rook";
    memcpy(board.pieces[5].name, rook_name, strlen(rook_name));
    board.pieces[5].position.x = 7;
    board.pieces[5].position.y = 7;

    char white_king_name[20] = "White King";
    memcpy(board.pieces[6].name, white_king_name, strlen(white_king_name));
    board.pieces[6].position.x = 8;
    board.pieces[6].position.y = 8;

    char black_king_name[20] = "Black King";
    memcpy(board.pieces[7].name, black_king_name, strlen(black_king_name));
    board.pieces[7].position.x = 9;
    board.pieces[7].position.y = 9;

    printf("Board:\n");
    for (int i = 0; i < board.size; i++) {
        printf("%s (%d, %d)\n", board.pieces[i].name, board.pieces[i].position.x, board.pieces[i].position.y);
    }

    return 0;
}