//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char piece;
    Position position;
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE * BOARD_SIZE];
    int num_pieces;
} Board;

typedef struct {
    Board board;
    int turn; // 0 for white, 1 for black
} Game;

void init_board(Board *board) {
    board->num_pieces = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece;
            piece.position.x = i;
            piece.position.y = j;

            if (i == 1) {
                piece.piece = 'p';
            } else if (i == 6) {
                piece.piece = 'P';
            } else if (i == 0 && (j == 0 || j == 7)) {
                piece.piece = 'r';
            } else if (i == 0 && (j == 1 || j == 6)) {
                piece.piece = 'n';
            } else if (i == 0 && (j == 2 || j == 5)) {
                piece.piece = 'b';
            } else if (i == 0 && j == 3) {
                piece.piece = 'q';
            } else if (i == 0 && j == 4) {
                piece.piece = 'k';
            } else if (i == 7 && (j == 0 || j == 7)) {
                piece.piece = 'R';
            } else if (i == 7 && (j == 1 || j == 6)) {
                piece.piece = 'N';
            } else if (i == 7 && (j == 2 || j == 5)) {
                piece.piece = 'B';
            } else if (i == 7 && j == 3) {
                piece.piece = 'Q';
            } else if (i == 7 && j == 4) {
                piece.piece = 'K';
            } else {
                piece.piece = ' ';
            }

            board->pieces[board->num_pieces++] = piece;
        }
    }
}

void print_board(Board *board) {
    printf("   a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->pieces[i * BOARD_SIZE + j];
            printf(" %c", piece.piece);
        }
        printf(" |%d\n", BOARD_SIZE - i);
    }
    printf(" +-----------------+\n");
    printf("   a b c d e f g h\n");
}

int move_piece(Board *board, Position from, Position to) {
    for (int i = 0; i < board->num_pieces; i++) {
        Piece *piece = &board->pieces[i];
        if (piece->position.x == from.x && piece->position.y == from.y) {
            if (piece->piece == 'P' && to.y == 0) { // white pawn promotion
                piece->piece = 'Q';
            } else if (piece->piece == 'p' && to.y == 7) { // black pawn promotion
                piece->piece = 'q';
            }

            piece->position = to;
            return 1;
        }
    }

    return 0;
}

int check_move(Board *board, Position from, Position to) {
    Piece piece = board->pieces[from.x * BOARD_SIZE + from.y];

    if (piece.piece == ' ') {
        return 0; // no piece on the square
    }

    if (piece.piece == 'p') {
        if (to.y - from.y != 1) {
            return 0; // pawns can only move one square forward
        }

        if (to.x != from.x) {
            return 0; // pawns can only move forward, not sideways
        }
    } else if (piece.piece == 'P') {
        if (from.y - to.y != 1) {
            return 0; // pawns can only move one square backward
        }

        if (to.x != from.x) {
            return 0; // pawns can only move backward, not sideways
        }
    } else if (piece.piece == 'r') {
        if (to.x != from.x && to.y != from.y) {
            return 0; // rooks can only move along a rank or file
        }
    } else if (piece.piece == 'R') {
        if (to.x != from.x && to.y != from.y) {
            return 0; // rooks can only move along a rank or file
        }
    } else if (piece.piece == 'n') {
        if ((to.x - from.x) * (to.y - from.y) != 2) {
            return 0; // knights can only move in an L-pattern
        }
    } else if (piece.piece == 'N') {
        if ((to.x - from.x) * (to.y - from.y) != 2) {
            return 0; // knights can only move in an L-pattern
        }
    } else if (piece.piece == 'b') {
        if (abs(to.x - from.x) != abs(to.y - from.y)) {
            return 0; // bishops can only move along diagonals
        }
    } else if (piece.piece == 'B') {
        if (abs(to.x - from.x) != abs(to.y - from.y)) {
            return 0; // bishops can only move along diagonals
        }
    } else if (piece.piece == 'q') {
        if (to.x != from.x && to.y != from.y && abs(to.x - from.x) != abs(to.y - from.y)) {
            return 0; // queens can only move along a rank, file, or diagonal
        }
    } else if (piece.piece == 'Q') {
        if (to.x != from.x && to.y != from.y && abs(to.x - from.x) != abs(to.y - from.y)) {
            return 0; // queens can only move along a rank, file, or diagonal
        }
    } else if (piece.piece == 'k') {
        if (abs(to.x - from.x) > 1 || abs(to.y - from.y) > 1) {
            return 0; // kings can only move one square in any direction
        }
    } else if (piece.piece == 'K') {
        if (abs(to.x - from.x) > 1 || abs(to.y - from.y) > 1) {
            return 0; // kings can only move one square in any direction
        }
    }

    return 1;
}

int main() {
    Game game;
    init_board(&game.board);

    while (1) {
        print_board(&game.board);

        char from[3];
        char to[3];

        printf("From: ");
        scanf("%s", from);

        printf("To: ");
        scanf("%s", to);

        Position from_pos;
        Position to_pos;

        from_pos.x = from[0] - 'a';
        from_pos.y = BOARD_SIZE - (from[1] - '0');

        to_pos.x = to[0] - 'a';
        to_pos.y = BOARD_SIZE - (to[1] - '0');

        if (check_move(&game.board, from_pos, to_pos)) {
            move_piece(&game.board, from_pos, to_pos);
        } else {
            printf("Invalid move.\n");
        }

        game.turn = (game.turn + 1) % 2;
    }

    return 0;
}