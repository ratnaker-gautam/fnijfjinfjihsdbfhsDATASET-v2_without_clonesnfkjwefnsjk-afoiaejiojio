//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 12

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    int player;
} Piece;

typedef struct {
    Piece pieces[NUM_PIECES];
    int turn;
    int winner;
} Game;

void print_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int player = game->pieces[i * BOARD_SIZE + j].player;
            if (player == 0) {
                printf(" ");
            } else {
                printf("%d", player);
            }
        }
        printf("\n");
    }
}

int make_move(Game *game, int x, int y) {
    if (game->pieces[x * BOARD_SIZE + y].player != 0) {
        return 0;
    }

    game->pieces[x * BOARD_SIZE + y].player = game->turn;
    game->turn = 3 - game->turn;

    return 1;
}

int check_winner(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int player = game->pieces[i * BOARD_SIZE + j].player;
            if (player == 0) {
                continue;
            }

            // Check horizontal
            if (j + 4 < BOARD_SIZE &&
                game->pieces[i * BOARD_SIZE + j + 1].player == player &&
                game->pieces[i * BOARD_SIZE + j + 2].player == player &&
                game->pieces[i * BOARD_SIZE + j + 3].player == player) {
                return player;
            }

            // Check vertical
            if (i + 4 < BOARD_SIZE &&
                game->pieces[(i + 1) * BOARD_SIZE + j].player == player &&
                game->pieces[(i + 2) * BOARD_SIZE + j].player == player &&
                game->pieces[(i + 3) * BOARD_SIZE + j].player == player) {
                return player;
            }

            // Check diagonal (top-left to bottom-right)
            if (i + 4 < BOARD_SIZE && j + 4 < BOARD_SIZE &&
                game->pieces[(i + 1) * BOARD_SIZE + j + 1].player == player &&
                game->pieces[(i + 2) * BOARD_SIZE + j + 2].player == player &&
                game->pieces[(i + 3) * BOARD_SIZE + j + 3].player == player) {
                return player;
            }

            // Check diagonal (bottom-left to top-right)
            if (i - 4 >= 0 && j + 4 < BOARD_SIZE &&
                game->pieces[(i - 1) * BOARD_SIZE + j + 1].player == player &&
                game->pieces[(i - 2) * BOARD_SIZE + j + 2].player == player &&
                game->pieces[(i - 3) * BOARD_SIZE + j + 3].player == player) {
                return player;
            }
        }
    }

    return 0;
}

int main() {
    Game game;

    // Initialize the game
    for (int i = 0; i < NUM_PIECES; i++) {
        game.pieces[i].player = 0;
    }
    game.turn = 1;
    game.winner = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Main game loop
    while (game.winner == 0) {
        // Print the board
        print_board(&game);

        // Get the player's move
        int x, y;
        printf("Player %d's turn (x, y): ", game.turn);
        scanf("%d %d", &x, &y);

        // Make the move
        if (!make_move(&game, x, y)) {
            printf("Invalid move!\n");
            continue;
        }

        // Check for a winner
        game.winner = check_winner(&game);
    }

    // Print the winner
    printf("Player %d wins!\n", game.winner);

    return 0;
}