//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define MAX_MOVES 256

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    bool white_to_move;
} GameState;

void initialize_game(GameState *game) {
    memset(game->board, 0, sizeof(game->board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = PAWN; // White pawns
        game->board[6][i] = PAWN; // Black pawns
    }
    game->board[0][0] = game->board[0][7] = ROOK; // White rooks
    game->board[0][1] = game->board[0][6] = KNIGHT; // White knights
    game->board[0][2] = game->board[0][5] = BISHOP; // White bishops
    game->board[0][3] = QUEEN; // White queen
    game->board[0][4] = KING; // White king

    game->board[7][0] = game->board[7][7] = ROOK; // Black rooks
    game->board[7][1] = game->board[7][6] = KNIGHT; // Black knights
    game->board[7][2] = game->board[7][5] = BISHOP; // Black bishops
    game->board[7][3] = QUEEN; // Black queen
    game->board[7][4] = KING; // Black king

    game->white_to_move = true;
}

void print_board(const GameState *game) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case PAWN: printf("P "); break;
                case ROOK: printf("R "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case QUEEN: printf("Q "); break;
                case KING: printf("K "); break;
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool is_valid_move(const GameState *game, int startX, int startY, int endX, int endY) {
    Piece piece = game->board[startY][startX];
    Piece target = game->board[endY][endX];
    
    if (piece == EMPTY || (game->white_to_move && target == PAWN) || (!game->white_to_move && target == PAWN))
        return false;

    // Insert more complex move validation logic here.

    return true; // Simplistic validation for now.
}

void make_move(GameState *game, int startX, int startY, int endX, int endY) {
    game->board[endY][endX] = game->board[startY][startX];
    game->board[startY][startX] = EMPTY;
    game->white_to_move = !game->white_to_move;
}

void get_user_input(int *startX, int *startY, int *endX, int *endY) {
    char start[3], end[3];
    printf("Enter your move (e.g., e2 e4): ");
    scanf("%s %s", start, end);
    
    *startX = start[0] - 'a';
    *startY = start[1] - '1';
    *endX = end[0] - 'a';
    *endY = end[1] - '1';
}

int main() {
    GameState game;
    initialize_game(&game);
    print_board(&game);

    while (true) {
        int startX, startY, endX, endY;
        
        get_user_input(&startX, &startY, &endX, &endY);
        
        if (is_valid_move(&game, startX, startY, endX, endY)) {
            make_move(&game, startX, startY, endX, endY);
            print_board(&game);
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    
    return 0;
}