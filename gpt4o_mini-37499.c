//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, WHITE_PAWN, WHITE_KNIGHT, WHITE_BISHOP, WHITE_ROOK, WHITE_QUEEN, WHITE_KING,
              BLACK_PAWN, BLACK_KNIGHT, BLACK_BISHOP, BLACK_ROOK, BLACK_QUEEN, BLACK_KING } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for white, 1 for black
} Game;

void initialize_board(Game *game) {
    memset(game->board, 0, sizeof(game->board));
    // Place white pieces
    game->board[0][0] = WHITE_ROOK;
    game->board[0][1] = WHITE_KNIGHT;
    game->board[0][2] = WHITE_BISHOP;
    game->board[0][3] = WHITE_QUEEN;
    game->board[0][4] = WHITE_KING;
    game->board[0][5] = WHITE_BISHOP;
    game->board[0][6] = WHITE_KNIGHT;
    game->board[0][7] = WHITE_ROOK;
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE_PAWN;
    }
    // Place black pieces
    game->board[7][0] = BLACK_ROOK;
    game->board[7][1] = BLACK_KNIGHT;
    game->board[7][2] = BLACK_BISHOP;
    game->board[7][3] = BLACK_QUEEN;
    game->board[7][4] = BLACK_KING;
    game->board[7][5] = BLACK_BISHOP;
    game->board[7][6] = BLACK_KNIGHT;
    game->board[7][7] = BLACK_ROOK;
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[6][i] = BLACK_PAWN;
    }
    game->turn = 0; // White starts first
}

void print_board(const Game *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case WHITE_PAWN: printf("P "); break;
                case WHITE_KNIGHT: printf("N "); break;
                case WHITE_BISHOP: printf("B "); break;
                case WHITE_ROOK: printf("R "); break;
                case WHITE_QUEEN: printf("Q "); break;
                case WHITE_KING: printf("K "); break;
                case BLACK_PAWN: printf("p "); break;
                case BLACK_KNIGHT: printf("n "); break;
                case BLACK_BISHOP: printf("b "); break;
                case BLACK_ROOK: printf("r "); break;
                case BLACK_QUEEN: printf("q "); break;
                case BLACK_KING: printf("k "); break;
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n\n");
}

int is_valid_move(Game *game, int from_x, int from_y, int to_x, int to_y) {
    // Basic bounds and empty space checks
    if (to_x < 0 || to_x >= BOARD_SIZE || to_y < 0 || to_y >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (game->board[from_y][from_x] == EMPTY) {
        return 0; // No piece at source
    }
    if ((game->turn == 0 && game->board[from_y][from_x] >= BLACK_PAWN) ||
        (game->turn == 1 && game->board[from_y][from_x] <= WHITE_KING)) {
        return 0; // Wrong turn
    }
    // Additional movement rules to be implemented...

    return 1; // Move is valid (further implementation required for chess rules)
}

void play_turn(Game *game, const char *move) {
    int from_x = move[0] - 'a';
    int from_y = move[1] - '1';
    int to_x = move[2] - 'a';
    int to_y = move[3] - '1';

    if (is_valid_move(game, from_x, from_y, to_x, to_y)) {
        game->board[to_y][to_x] = game->board[from_y][from_x];
        game->board[from_y][from_x] = EMPTY;
        game->turn = 1 - game->turn; // Switch turn
    } else {
        printf("Invalid move. Try again.\n");
    }
}

int main() {
    char move[5];
    Game game;
    initialize_board(&game);

    while (1) {
        print_board(&game);
        printf("Enter your move (e.g. e2e4): ");
        fgets(move, sizeof(move), stdin);
        if (strncmp(move, "exit", 4) == 0) {
            break; // Exit the game
        }
        if (strlen(move) == 5) {
            play_turn(&game, move);
        } else {
            printf("Invalid input. Please use the format [origin][destination].\n");
        }
    }

    return 0;
}