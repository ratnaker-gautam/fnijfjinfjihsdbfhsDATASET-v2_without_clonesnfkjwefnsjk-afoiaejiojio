//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

typedef struct {
    char grid[GRID_SIZE][GRID_SIZE];
    char current_player;
} Game;

void print_grid(Game *game) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", game->grid[i][j]);
        }
        printf("\n");
    }
}

int check_win(Game *game) {
    // Check rows
    for (int i = 0; i < GRID_SIZE; i++) {
        if (game->grid[i][0] != EMPTY && game->grid[i][0] == game->grid[i][1] && game->grid[i][1] == game->grid[i][2]) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < GRID_SIZE; i++) {
        if (game->grid[0][i] != EMPTY && game->grid[0][i] == game->grid[1][i] && game->grid[1][i] == game->grid[2][i]) {
            return 1;
        }
    }

    // Check diagonals
    if (game->grid[0][0] != EMPTY && game->grid[0][0] == game->grid[1][1] && game->grid[1][1] == game->grid[2][2]) {
        return 1;
    }
    if (game->grid[0][2] != EMPTY && game->grid[0][2] == game->grid[1][1] && game->grid[1][1] == game->grid[2][0]) {
        return 1;
    }

    return 0;
}

int minimax(Game *game, int depth, int is_maximizing) {
    int best_score = (is_maximizing) ? -1000 : 1000;
    int score;

    // Check if the game is over
    int winner = check_win(game);
    if (winner == 1) {
        return (is_maximizing) ? -1 : 1;
    } else if (winner == 0) {
        return 0;
    }

    // Iterate over all possible moves
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (game->grid[i][j] == EMPTY) {
                // Make the move
                game->grid[i][j] = (is_maximizing) ? PLAYER1 : PLAYER2;

                // Recursively call minimax
                score = minimax(game, depth + 1, !is_maximizing);

                // Undo the move
                game->grid[i][j] = EMPTY;

                // Update the best score
                if ((is_maximizing && score > best_score) || (!is_maximizing && score < best_score)) {
                    best_score = score;
                }
            }
        }
    }

    return best_score;
}

void make_best_move(Game *game) {
    int best_score = -1000;
    int best_move_i;
    int best_move_j;

    // Iterate over all possible moves
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (game->grid[i][j] == EMPTY) {
                // Make the move
                game->grid[i][j] = PLAYER1;

                // Recursively call minimax
                int score = minimax(game, 0, 0);

                // Undo the move
                game->grid[i][j] = EMPTY;

                // Update the best score and move
                if (score > best_score) {
                    best_score = score;
                    best_move_i = i;
                    best_move_j = j;
                }
            }
        }
    }

    // Make the best move
    game->grid[best_move_i][best_move_j] = PLAYER1;
}

int main() {
    // Initialize the game
    Game game;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            game.grid[i][j] = EMPTY;
        }
    }
    game.current_player = PLAYER1;

    // Play the game
    while (1) {
        // Print the grid
        print_grid(&game);

        // Get the player's move
        int i, j;
        printf("Enter your move (row, column): ");
        scanf("%d %d", &i, &j);

        // Make the move
        game.grid[i][j] = PLAYER2;

        // Check if the player has won
        if (check_win(&game) == 1) {
            printf("You win!\n");
            break;
        }

        // Make the AI's move
        make_best_move(&game);

        // Check if the AI has won
        if (check_win(&game) == 1) {
            printf("AI wins!\n");
            break;
        }

        // Check if the game is a draw
        int draw = 1;
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (game.grid[i][j] == EMPTY) {
                    draw = 0;
                }
            }
        }
        if (draw) {
            printf("Draw!\n");
            break;
        }

        // Switch players
        game.current_player = (game.current_player == PLAYER1) ? PLAYER2 : PLAYER1;
    }

    return 0;
}