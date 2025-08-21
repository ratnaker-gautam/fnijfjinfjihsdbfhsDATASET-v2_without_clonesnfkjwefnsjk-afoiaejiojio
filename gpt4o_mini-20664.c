//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Enum to represent pieces
typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

typedef struct {
    Piece piece;
    bool is_white;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
    bool white_turn;
} GameState;

void initialize_board(GameState *game);
void print_board(const GameState *game);
bool move_piece(GameState *game, int start_x, int start_y, int end_x, int end_y);
bool is_valid_move(const GameState *game, int start_x, int start_y, int end_x, int end_y);
void make_move(GameState *game, int start_x, int start_y, int end_x, int end_y);
bool is_checkmate(const GameState *game);
bool in_check(const GameState *game, bool player_color);
bool is_valid_position(int x, int y);

int main() {
    GameState game;
    initialize_board(&game);
    
    while (true) {
        print_board(&game);
        int start_x, start_y, end_x, end_y;
        printf("Enter move (start_x start_y end_x end_y): ");
        scanf("%d %d %d %d", &start_x, &start_y, &end_x, &end_y);
        
        if (move_piece(&game, start_x, start_y, end_x, end_y)) {
            if (is_checkmate(&game)) {
                print_board(&game);
                printf("Checkmate! %s wins!\n", game.white_turn ? "Black" : "White");
                break;
            }
        } else {
            printf("Invalid move, try again.\n");
        }
        game.white_turn = !game.white_turn;
    }

    return 0;
}

void initialize_board(GameState *game) {
    memset(game, 0, sizeof(GameState));
    game->white_turn = true;

    // Place Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i].piece = PAWN;
        game->board[1][i].is_white = true;
        game->board[6][i].piece = PAWN;
        game->board[6][i].is_white = false;
    }

    // Place Rooks
    game->board[0][0].piece = ROOK; game->board[0][0].is_white = true;
    game->board[0][7].piece = ROOK; game->board[0][7].is_white = true;
    game->board[7][0].piece = ROOK; game->board[7][0].is_white = false;
    game->board[7][7].piece = ROOK; game->board[7][7].is_white = false;

    // Place Knights
    game->board[0][1].piece = KNIGHT; game->board[0][1].is_white = true;
    game->board[0][6].piece = KNIGHT; game->board[0][6].is_white = true;
    game->board[7][1].piece = KNIGHT; game->board[7][1].is_white = false;
    game->board[7][6].piece = KNIGHT; game->board[7][6].is_white = false;

    // Place Bishops
    game->board[0][2].piece = BISHOP; game->board[0][2].is_white = true;
    game->board[0][5].piece = BISHOP; game->board[0][5].is_white = true;
    game->board[7][2].piece = BISHOP; game->board[7][2].is_white = false;
    game->board[7][5].piece = BISHOP; game->board[7][5].is_white = false;

    // Place Queens and Kings
    game->board[0][3].piece = QUEEN; game->board[0][3].is_white = true;
    game->board[0][4].piece = KING; game->board[0][4].is_white = true;
    game->board[7][3].piece = QUEEN; game->board[7][3].is_white = false;
    game->board[7][4].piece = KING; game->board[7][4].is_white = false;
}

void print_board(const GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].piece == EMPTY)
                printf(". ");
            else {
                char piece_char;
                switch (game->board[i][j].piece) {
                    case PAWN:   piece_char = 'P'; break;
                    case KNIGHT: piece_char = 'N'; break;
                    case BISHOP: piece_char = 'B'; break;
                    case ROOK:   piece_char = 'R'; break;
                    case QUEEN:  piece_char = 'Q'; break;
                    case KING:   piece_char = 'K'; break;
                    default:     piece_char = '?'; break;
                }
                printf("%c%c ", game->board[i][j].is_white ? piece_char : piece_char + 32);
            }
        }
        printf("\n");
    }
}

bool move_piece(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    if (is_valid_move(game, start_x, start_y, end_x, end_y)) {
        make_move(game, start_x, start_y, end_x, end_y);
        return true;
    }
    return false;
}

bool is_valid_move(const GameState *game, int start_x, int start_y, int end_x, int end_y) {
    if (!is_valid_position(start_x, start_y) || !is_valid_position(end_x, end_y))
        return false;

    Square start_square = game->board[start_x][start_y];
    Square end_square = game->board[end_x][end_y];

    if (start_square.piece == EMPTY) return false;
    if (start_square.is_white != game->white_turn) return false;

    // Simple pawn movement – other pieces would need similar rules
    if (start_square.piece == PAWN) {
        int direction = start_square.is_white ? 1 : -1;
        int initial_row = start_square.is_white ? 1 : 6;
        
        if (end_x == start_x && end_y == start_y + direction && end_square.piece == EMPTY) return true;
        if (end_x == start_x && start_y == initial_row && end_y == start_y + 2 * direction && end_square.piece == EMPTY) return true;
        if (end_x != start_x && end_y == start_y + direction && end_square.is_white != start_square.is_white) return true;
    }
    
    // Add logic for other pieces' movements here.
    return false;
}

void make_move(GameState *game, int start_x, int start_y, int end_x, int end_y) {
    game->board[end_x][end_y] = game->board[start_x][start_y];
    game->board[start_x][start_y].piece = EMPTY;
}

bool is_valid_position(int x, int y) {
    return (x >= 0 && x < BOARD_SIZE) && (y >= 0 && y < BOARD_SIZE);
}

// Placeholder for check/checkmate functions
bool is_checkmate(const GameState *game) {
    return false; // To be implemented
}

bool in_check(const GameState *game, bool player_color) {
    return false; // To be implemented
}