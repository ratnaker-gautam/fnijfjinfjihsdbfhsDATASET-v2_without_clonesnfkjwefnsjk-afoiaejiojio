//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE_PAWN 'P'
#define BLACK_PAWN 'p'
#define WHITE_KING 'K'
#define BLACK_KING 'k'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int white_to_move;
} Game;

void initialize_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }

    // Setting up pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        game->board[1][i] = WHITE_PAWN;  // white pawns
        game->board[6][i] = BLACK_PAWN;  // black pawns
    }

    // Setting up kings
    game->board[0][4] = WHITE_KING;  // white king
    game->board[7][4] = BLACK_KING;  // black king

    game->white_to_move = 1;  // White starts first
}

void print_board(const Game *game) {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("|\n");
    }
    printf(" +----------------\n");
}

int is_valid_move(Game *game, int start_x, int start_y, int end_x, int end_y) {
    // Basic validations (more rules can be added later)
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE)
        return 0;
    char piece = game->board[start_x][start_y];

    // Check the turn
    if ((piece == WHITE_PAWN && game->white_to_move == 0) ||
        (piece == BLACK_PAWN && game->white_to_move == 1))
        return 0;

    // Check if the destination is empty or occupied by the opponent
    char target = game->board[end_x][end_y];
    if ((piece == WHITE_PAWN && target == BLACK_PAWN) || 
        (piece == BLACK_PAWN && target == WHITE_PAWN) || 
        target == EMPTY) {
        return 1;
    }
    
    return 0;
}

void make_move(Game *game, int start_x, int start_y, int end_x, int end_y) {
    char piece = game->board[start_x][start_y];
    game->board[end_x][end_y] = piece;
    game->board[start_x][start_y] = EMPTY;
    game->white_to_move = !game->white_to_move;  // Toggle turn
}

void ai_move(Game *game) {
    int start_x, start_y, end_x, end_y;
    do {
        start_x = rand() % BOARD_SIZE;
        start_y = rand() % BOARD_SIZE;
        end_x = start_x + (game->white_to_move ? -1 : 1);
        end_y = start_y + (rand() % 3 - 1);  // random move to left, right or same column
    } while (!is_valid_move(game, start_x, start_y, end_x, end_y));

    make_move(game, start_x, start_y, end_x, end_y);
    printf("AI moved from %d,%d to %d,%d\n", start_x, start_y, end_x, end_y);
}

int main() {
    srand(time(NULL));
    Game game;
    initialize_board(&game);

    while (1) {
        print_board(&game);
        if (game.white_to_move) {
            printf("White's turn (P for pawn moves) or 'q' to quit.\n");
            char input[10];
            fgets(input, sizeof(input), stdin);
            if (input[0] == 'q') break; // Quit Game
            int start_x = BOARD_SIZE - (input[1] - '0');
            int start_y = input[0] - 'a';
            int end_x = BOARD_SIZE - (input[3] - '0');
            int end_y = input[2] - 'a';

            if (is_valid_move(&game, start_x, start_y, end_x, end_y)) {
                make_move(&game, start_x, start_y, end_x, end_y);
            } else {
                printf("Invalid Move! Try again.\n");
            }
        } else {
            ai_move(&game);
        }
    }

    printf("Game Over. Thanks for playing!\n");
    return 0;
}