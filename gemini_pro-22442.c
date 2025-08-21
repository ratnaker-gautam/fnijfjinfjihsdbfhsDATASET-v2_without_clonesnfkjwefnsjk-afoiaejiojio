//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_PIECES 21

typedef enum {
    EMPTY,
    RED,
    YELLOW
} piece_t;

typedef struct {
    piece_t pieces[NUM_ROWS][NUM_COLS];
    int turn;
} game_t;

void print_game(game_t *game) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            switch (game->pieces[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case RED:
                    printf("R");
                    break;
                case YELLOW:
                    printf("Y");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    game_t game;

    // Initialize the game board
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            game.pieces[i][j] = EMPTY;
        }
    }

    // Set the starting player
    game.turn = RED;

    // Run the game loop
    while (1) {
        // Print the game board
        print_game(&game);

        // Get the player's move
        int col;
        printf("Enter a column (1-7): ");
        scanf("%d", &col);

        // Check if the move is valid
        if (col < 1 || col > NUM_COLS || game.pieces[NUM_ROWS - 1][col - 1] != EMPTY) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Drop the piece into the board
        int row;
        for (row = NUM_ROWS - 1; row >= 0; row--) {
            if (game.pieces[row][col - 1] == EMPTY) {
                break;
            }
        }
        game.pieces[row][col - 1] = game.turn;

        // Check if the game is over
        if (check_for_win(&game)) {
            print_game(&game);
            printf("Player %s wins!\n", game.turn == RED ? "Red" : "Yellow");
            break;
        }

        // Switch to the other player
        game.turn = game.turn == RED ? YELLOW : RED;
    }

    return 0;
}

int check_for_win(game_t *game) {
    // Check for a horizontal win
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (game->pieces[i][j] != EMPTY && game->pieces[i][j] == game->pieces[i][j + 1] && game->pieces[i][j] == game->pieces[i][j + 2] && game->pieces[i][j] == game->pieces[i][j + 3]) {
                return 1;
            }
        }
    }

    // Check for a vertical win
    for (int i = 0; i < NUM_ROWS - 3; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (game->pieces[i][j] != EMPTY && game->pieces[i][j] == game->pieces[i + 1][j] && game->pieces[i][j] == game->pieces[i + 2][j] && game->pieces[i][j] == game->pieces[i + 3][j]) {
                return 1;
            }
        }
    }

    // Check for a diagonal win (top-left to bottom-right)
    for (int i = 0; i < NUM_ROWS - 3; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (game->pieces[i][j] != EMPTY && game->pieces[i][j] == game->pieces[i + 1][j + 1] && game->pieces[i][j] == game->pieces[i + 2][j + 2] && game->pieces[i][j] == game->pieces[i + 3][j + 3]) {
                return 1;
            }
        }
    }

    // Check for a diagonal win (bottom-left to top-right)
    for (int i = 3; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (game->pieces[i][j] != EMPTY && game->pieces[i][j] == game->pieces[i - 1][j + 1] && game->pieces[i][j] == game->pieces[i - 2][j + 2] && game->pieces[i][j] == game->pieces[i - 3][j + 3]) {
                return 1;
            }
        }
    }

    // No win found
    return 0;
}