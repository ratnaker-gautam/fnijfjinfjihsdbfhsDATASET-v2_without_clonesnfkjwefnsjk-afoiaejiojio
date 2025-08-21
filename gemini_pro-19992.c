//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 32

typedef struct player {
    char name[MAX_NAME_LENGTH];
    int score;
} player_t;

typedef struct game {
    player_t players[MAX_PLAYERS];
    int num_players;
    int current_player;
} game_t;

void *player_thread(void *arg) {
    game_t *game = (game_t *)arg;

    while (1) {
        // Wait for turn
        while (game->current_player != game->num_players) {
            sleep(1);
        }

        // Get input
        char input[1024];
        printf("%s, enter your guess: ", game->players[game->current_player].name);
        fgets(input, sizeof(input), stdin);

        // Validate input
        int guess;
        if (sscanf(input, "%d", &guess) != 1) {
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        // Check guess
        if (guess == game->num_players) {
            printf("%s wins!\n", game->players[game->current_player].name);
            exit(0);
        } else {
            printf("Sorry, %s, that's incorrect.\n", game->players[game->current_player].name);
        }

        // Increment current player
        game->current_player++;
        if (game->current_player == game->num_players) {
            game->current_player = 0;
        }
    }

    return NULL;
}

int main() {
    // Create game
    game_t game;
    game.num_players = 0;
    game.current_player = 0;

    // Get player names
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter player %d's name: ", i + 1);
        fgets(game.players[i].name, sizeof(game.players[i].name), stdin);

        // Remove newline character
        game.players[i].name[strcspn(game.players[i].name, "\n")] = '\0';

        // Increment number of players
        game.num_players++;
    }

    // Create player threads
    pthread_t threads[MAX_PLAYERS];
    for (int i = 0; i < game.num_players; i++) {
        if (pthread_create(&threads[i], NULL, player_thread, &game) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // Join player threads
    for (int i = 0; i < game.num_players; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    return 0;
}