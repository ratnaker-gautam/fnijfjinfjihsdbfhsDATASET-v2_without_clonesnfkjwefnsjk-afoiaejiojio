//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 20
#define MAX_BOARD_SIZE 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int position;
    int score;
} Player;

typedef struct {
    int size;
    int start_position;
    int end_position;
} Board;

typedef struct {
    Player players[MAX_PLAYERS];
    Board board;
    int current_player;
    int game_over;
} Game;

void initialize_game(Game *game) {
    int i;

    // Initialize players
    for (i = 0; i < MAX_PLAYERS; i++) {
        game->players[i].position = 0;
        game->players[i].score = 0;
    }

    // Initialize board
    game->board.size = MAX_BOARD_SIZE;
    game->board.start_position = 0;
    game->board.end_position = MAX_BOARD_SIZE - 1;

    // Set current player to 0
    game->current_player = 0;

    // Game is not over yet
    game->game_over = 0;
}

void print_board(Game *game) {
    int i;

    // Print the board
    for (i = 0; i < game->board.size; i++) {
        if (i == game->players[game->current_player].position) {
            printf("X ");
        } else {
            printf("- ");
        }
    }

    printf("\n");
}

void print_players(Game *game) {
    int i;

    // Print the players
    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", game->players[i].name, game->players[i].score);
    }
}

void roll_dice(Game *game) {
    int dice_roll;

    // Roll the dice
    dice_roll = rand() % 6 + 1;

    // Move the player
    game->players[game->current_player].position += dice_roll;

    // Check if the player has reached the end of the board
    if (game->players[game->current_player].position >= game->board.end_position) {
        // The player has reached the end of the board, so they win the game
        game->game_over = 1;
    }
}

void next_player(Game *game) {
    // Move to the next player
    game->current_player = (game->current_player + 1) % MAX_PLAYERS;
}

int main() {
    Game game;

    // Initialize the game
    initialize_game(&game);

    // Print the board
    print_board(&game);

    // Print the players
    print_players(&game);

    // Main game loop
    while (!game.game_over) {
        // Roll the dice
        roll_dice(&game);

        // Print the board
        print_board(&game);

        // Print the players
        print_players(&game);

        // Move to the next player
        next_player(&game);
    }

    // The game is over, so print the winner
    printf("The winner is: %s\n", game.players[game.current_player].name);

    return 0;
}