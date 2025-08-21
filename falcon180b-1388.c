//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 64
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

typedef struct {
    int num_players;
    Player players[MAX_PLAYERS];
    char messages[MAX_MESSAGE_LENGTH];
} GameState;

void start_game(GameState *game) {
    int i;
    for (i = 0; i < game->num_players; i++) {
        sprintf(game->messages, "Player %d has joined the game.", i + 1);
        send_message(game->messages);
    }
}

void send_message(char *message) {
    printf("%s\n", message);
}

int main() {
    GameState game;
    game.num_players = 0;

    char name[MAX_NAME_LENGTH];
    while (1) {
        printf("Enter your name: ");
        scanf("%s", name);

        if (game.num_players >= MAX_PLAYERS) {
            printf("The game is full.\n");
        } else {
            strcpy(game.players[game.num_players].name, name);
            game.players[game.num_players].score = 0;
            game.num_players++;
            break;
        }
    }

    start_game(&game);

    while (1) {
        char input[MAX_MESSAGE_LENGTH];
        fgets(input, MAX_MESSAGE_LENGTH, stdin);

        if (strncmp(input, "score", 5) == 0) {
            int player_id;
            sscanf(input, "score %d", &player_id);
            if (player_id >= 0 && player_id < game.num_players) {
                printf("Player %d's score is %d.\n", player_id + 1, game.players[player_id].score);
            } else {
                printf("Invalid player ID.\n");
            }
        } else if (strncmp(input, "quit", 4) == 0) {
            int player_id;
            sscanf(input, "quit %d", &player_id);
            if (player_id >= 0 && player_id < game.num_players) {
                game.players[player_id].name[0] = '\0';
                game.num_players--;
                printf("Player %d has left the game.\n", player_id + 1);
            } else {
                printf("Invalid player ID.\n");
            }
        } else {
            send_message(input);
        }
    }

    return 0;
}