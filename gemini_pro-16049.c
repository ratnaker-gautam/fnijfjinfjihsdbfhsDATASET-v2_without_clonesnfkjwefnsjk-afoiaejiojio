//GEMINI-pro DATASET v1.0 Category: Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <assert.h>

// Defines the dimensions of the game board.
#define BOARD_WIDTH 8
#define BOARD_HEIGHT 8

// Defines the number of mines on the game board.
#define NUM_MINES 10

// Defines the maximum number of guesses that the player can make.
#define MAX_GUESSES 50

// Defines the different cell states.
typedef enum {
    CELL_STATE_EMPTY,
    CELL_STATE_FLAGGED,
    CELL_STATE_OPEN,
    CELL_STATE_MINE
} cell_state_t;

// Defines the game board structure.
typedef struct {
    cell_state_t cells[BOARD_WIDTH][BOARD_HEIGHT];
    int num_mines_remaining;
} game_board_t;

// Defines the player structure.
typedef struct {
    int x;
    int y;
    int num_guesses;
} player_t;

// Function to initialize the game board.
void initialize_game_board(game_board_t *game_board) {
    // Set all cells to be empty.
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            game_board->cells[i][j] = CELL_STATE_EMPTY;
        }
    }

    // Place the mines on the game board.
    for (int i = 0; i < NUM_MINES; i++) {
        int x = rand() % BOARD_WIDTH;
        int y = rand() % BOARD_HEIGHT;
        while (game_board->cells[x][y] == CELL_STATE_MINE) {
            x = rand() % BOARD_WIDTH;
            y = rand() % BOARD_HEIGHT;
        }
        game_board->cells[x][y] = CELL_STATE_MINE;
    }

    // Set the number of mines remaining.
    game_board->num_mines_remaining = NUM_MINES;
}

// Function to print the game board.
void print_game_board(game_board_t *game_board) {
    // Print the top border of the game board.
    printf("   ");
    for (int i = 0; i < BOARD_WIDTH; i++) {
        printf("%d ", i);
    }
    printf("\n");

    // Print the game board.
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_WIDTH; j++) {
            switch (game_board->cells[i][j]) {
                case CELL_STATE_EMPTY:
                    printf(". ");
                    break;
                case CELL_STATE_FLAGGED:
                    printf("F ");
                    break;
                case CELL_STATE_OPEN:
                    printf("%d ", game_board->cells[i][j]);
                    break;
                case CELL_STATE_MINE:
                    printf("* ");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to get the player's input.
void get_player_input(player_t *player) {
    // Get the player's guess.
    int x, y;
    printf("Enter your guess (x, y): ");
    scanf("%d %d", &x, &y);

    // Validate the player's guess.
    assert(x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT);

    // Set the player's guess.
    player->x = x;
    player->y = y;
}

// Function to check if the player has won the game.
int has_player_won(game_board_t *game_board) {
    // Check if all cells have been opened except the mines.
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (game_board->cells[i][j] != CELL_STATE_OPEN && game_board->cells[i][j] != CELL_STATE_MINE) {
                return 0;
            }
        }
    }

    // The player has won the game.
    return 1;
}

// Function to check if the player has lost the game.
int has_player_lost(game_board_t *game_board, player_t *player) {
    // Check if the player has guessed a mine.
    if (game_board->cells[player->x][player->y] == CELL_STATE_MINE) {
        return 1;
    }

    // The player has not lost the game.
    return 0;
}

// Function to play the game.
void play_game() {
    // Initialize the game board.
    game_board_t game_board;
    initialize_game_board(&game_board);

    // Initialize the player.
    player_t player;
    player.x = 0;
    player.y = 0;
    player.num_guesses = 0;

    // Play the game.
    while (!has_player_won(&game_board) && !has_player_lost(&game_board, &player)) {
        // Print the game board.
        print_game_board(&game_board);

        // Get the player's input.
        get_player_input(&player);

        // Increment the number of guesses.
        player.num_guesses++;

        // Open the cell.
        game_board.cells[player.x][player.y] = CELL_STATE_OPEN;

        // Check if the player has won the game.
        if (has_player_won(&game_board)) {
            printf("Congratulations! You won the game in %d guesses.\n", player.num_guesses);
            return;
        }

        // Check if the player has lost the game.
        if (has_player_lost(&game_board, &player)) {
            printf("Sorry, you lost the game.\n");
            return;
        }
    }
}

// Function to main.
int main() {
    //srand((unsigned)time(NULL));

    // Play the game.
    play_game();

    return 0;
}