//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
    Color turn;
} GameState;

void initialize_board(GameState *game);
void print_board(const GameState *game);
bool is_valid_move(GameState *game, int from_row, int from_col, int to_row, int to_col);
void move_piece(GameState *game, int from_row, int from_col, int to_row, int to_col);
bool is_in_check(GameState *game, Color color);
bool is_checkmate(GameState *game, Color color);
void get_move(GameState *game);

int main() {
    GameState game;
    initialize_board(&game);
    
    while (true) {
        print_board(&game);
        get_move(&game);
        if (is_checkmate(&game, game.turn)) {
            printf("Checkmate! %s wins!\n", game.turn == WHITE ? "White" : "Black");
            break;
        }
    }
    return 0;
}

void initialize_board(GameState *game) {
    memset(game->board, 0, sizeof(game->board));
    game->turn = WHITE;

    // Set up the pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = (Square){PAWN, WHITE};
        game->board[6][i] = (Square){PAWN, BLACK};
    }

    // Rooks
    game->board[0][0] = (Square){ROOK, WHITE};
    game->board[0][7] = (Square){ROOK, WHITE};
    game->board[7][0] = (Square){ROOK, BLACK};
    game->board[7][7] = (Square){ROOK, BLACK};

    // Knights
    game->board[0][1] = (Square){KNIGHT, WHITE};
    game->board[0][6] = (Square){KNIGHT, WHITE};
    game->board[7][1] = (Square){KNIGHT, BLACK};
    game->board[7][6] = (Square){KNIGHT, BLACK};

    // Bishops
    game->board[0][2] = (Square){BISHOP, WHITE};
    game->board[0][5] = (Square){BISHOP, WHITE};
    game->board[7][2] = (Square){BISHOP, BLACK};
    game->board[7][5] = (Square){BISHOP, BLACK};

    // Queens and Kings
    game->board[0][3] = (Square){QUEEN, WHITE};
    game->board[0][4] = (Square){KING, WHITE};
    game->board[7][3] = (Square){QUEEN, BLACK};
    game->board[7][4] = (Square){KING, BLACK};
}

void print_board(const GameState *game) {
    const char *pieces[] = {" ", "P", "R", "N", "B", "Q", "K"};

    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Square square = game->board[i][j];
            char *representation = pieces[square.piece];
            if (square.color == BLACK) {
                representation[0] = tolower(representation[0]);
            }
            printf("%s ", representation);
        }
        printf("\n");
    }
    printf("\n");
}

bool is_valid_move(GameState *game, int from_row, int from_col, int to_row, int to_col) {
    // Basic validity check
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) return false;
    Square from_square = game->board[from_row][from_col];
    Square to_square = game->board[to_row][to_col];
    
    if (from_square.piece == EMPTY || (to_square.color == from_square.color)) 
        return false;

    // Placeholder for specific movement validation (not complete).
    return true;
}

void move_piece(GameState *game, int from_row, int from_col, int to_row, int to_col) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = (Square){EMPTY, WHITE};
    game->turn = (game->turn == WHITE) ? BLACK : WHITE;
}

void get_move(GameState *game) {
    char input[5];
    printf("%s's turn. Enter move (e.g., e2 e4): ", game->turn == WHITE ? "White" : "Black");
    fgets(input, sizeof(input), stdin);

    int from_col = input[0] - 'a';
    int from_row = 8 - (input[1] - '0');
    int to_col = input[3] - 'a';
    int to_row = 8 - (input[4] - '0');

    if (is_valid_move(game, from_row, from_col, to_row, to_col)) {
        move_piece(game, from_row, from_col, to_row, to_col);
    } else {
        printf("Invalid move.\n");
    }
}

bool is_in_check(GameState *game, Color color) {
    // Placeholder logic for checking if the king is in check (not implemented).
    return false;
}

bool is_checkmate(GameState *game, Color color) {
    // Placeholder logic for checking checkmate (not implemented).
    return false;
}