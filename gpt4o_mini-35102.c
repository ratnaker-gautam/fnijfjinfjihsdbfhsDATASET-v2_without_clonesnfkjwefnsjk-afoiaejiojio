//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 256

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} GameState;

void initialize_board(GameState *game) {
    // Initialize all squares to empty
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            game->board[i][j].type = EMPTY;

    // Place pieces for white
    game->board[0][0] = (Piece){ROOK, WHITE};
    game->board[0][1] = (Piece){KNIGHT, WHITE};
    game->board[0][2] = (Piece){BISHOP, WHITE};
    game->board[0][3] = (Piece){QUEEN, WHITE};
    game->board[0][4] = (Piece){KING, WHITE};
    game->board[0][5] = (Piece){BISHOP, WHITE};
    game->board[0][6] = (Piece){KNIGHT, WHITE};
    game->board[0][7] = (Piece){ROOK, WHITE};
    
    for (int j = 0; j < BOARD_SIZE; j++)
        game->board[1][j] = (Piece){PAWN, WHITE};

    // Place pieces for black
    game->board[7][0] = (Piece){ROOK, BLACK};
    game->board[7][1] = (Piece){KNIGHT, BLACK};
    game->board[7][2] = (Piece){BISHOP, BLACK};
    game->board[7][3] = (Piece){QUEEN, BLACK};
    game->board[7][4] = (Piece){KING, BLACK};
    game->board[7][5] = (Piece){BISHOP, BLACK};
    game->board[7][6] = (Piece){KNIGHT, BLACK};
    game->board[7][7] = (Piece){ROOK, BLACK};

    for (int j = 0; j < BOARD_SIZE; j++)
        game->board[6][j] = (Piece){PAWN, BLACK};
}

void print_board(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece p = game->board[i][j];
            if (p.type == EMPTY) {
                printf(". ");
            } else {
                char piece_char = ' ';
                switch (p.type) {
                    case PAWN: piece_char = 'P'; break;
                    case ROOK: piece_char = 'R'; break;
                    case KNIGHT: piece_char = 'N'; break;
                    case BISHOP: piece_char = 'B'; break;
                    case QUEEN: piece_char = 'Q'; break;
                    case KING: piece_char = 'K'; break;
                    default: break;
                }
                printf("%c%c ", piece_char, p.color == WHITE ? ' ' : 'b');
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool is_valid_move(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    Piece start_piece = game->board[start_x][start_y];
    Piece end_piece = game->board[end_x][end_y];

    // Check if starting position has a piece
    if (start_piece.type == EMPTY) return false;

    // Cannot capture your own piece
    if (end_piece.color == start_piece.color) return false;

    // Basic movement rule for pawns
    if (start_piece.type == PAWN) {
        if (start_piece.color == WHITE) {
            if (start_x == 1 && start_y == end_y && end_x == start_x + 2 && end_piece.type == EMPTY) return true;
            if (end_x == start_x + 1 && end_y == start_y && end_piece.type == EMPTY) return true;
            if (end_x == start_x + 1 && abs(end_y - start_y) == 1 && end_piece.color == BLACK) return true;
        } else { // Black pawn
            if (start_x == 6 && start_y == end_y && end_x == start_x - 2 && end_piece.type == EMPTY) return true;
            if (end_x == start_x - 1 && end_y == start_y && end_piece.type == EMPTY) return true;
            if (end_x == start_x - 1 && abs(end_y - start_y) == 1 && end_piece.color == WHITE) return true;
        }
    }
    
    // Additional movement rules for other pieces would go here...

    return false; // Default case if no conditions matched
}

void make_move(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    if (is_valid_move(game, start_x, start_y, end_x, end_y)) {
        // Move the piece
        game->board[end_x][end_y] = game->board[start_x][start_y];
        game->board[start_x][start_y] = (Piece){EMPTY, WHITE}; // Clear the old square
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    GameState game;
    initialize_board(&game);
    print_board(&game);

    // Example move sequence
    make_move(&game, 1, 0, 2, 0); // Move white pawn
    print_board(&game);
    make_move(&game, 1, 1, 3, 1); // Invalid move (Cannot jump)

    return 0;
}