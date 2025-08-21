//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4

struct player {
    char name[20];
    int score;
};

struct game {
    struct player players[MAX_PLAYERS];
    int num_players;
};

void add_player(struct game *game, char *name) {
    if (game->num_players < MAX_PLAYERS) {
        strcpy(game->players[game->num_players].name, name);
        game->players[game->num_players].score = 0;
        game->num_players++;
    }
}

void remove_player(struct game *game, char *name) {
    int i;
    for (i = 0; i < game->num_players; i++) {
        if (strcmp(game->players[i].name, name) == 0) {
            game->num_players--;
            memmove(&game->players[i], &game->players[i+1], (game->num_players - i) * sizeof(struct player));
            break;
        }
    }
}

void set_score(struct game *game, char *name, int score) {
    int i;
    for (i = 0; i < game->num_players; i++) {
        if (strcmp(game->players[i].name, name) == 0) {
            game->players[i].score = score;
            break;
        }
    }
}

int get_score(struct game *game, char *name) {
    int i;
    for (i = 0; i < game->num_players; i++) {
        if (strcmp(game->players[i].name, name) == 0) {
            return game->players[i].score;
        }
    }
    return -1;
}

void print_game(struct game *game) {
    int i;
    for (i = 0; i < game->num_players; i++) {
        printf("%s: %d\n", game->players[i].name, game->players[i].score);
    }
}

int main() {
    struct game game;
    char input[100];
    int score;

    game.num_players = 0;

    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        if (strncmp(input, "add ", 4) == 0) {
            add_player(&game, input + 4);
        } else if (strncmp(input, "remove ", 7) == 0) {
            remove_player(&game, input + 7);
        } else if (strncmp(input, "set ", 4) == 0) {
            sscanf(input + 4, "%s %d", input, &score);
            set_score(&game, input, score);
        } else if (strncmp(input, "get ", 4) == 0) {
            score = get_score(&game, input + 4);
            if (score == -1) {
                printf("Player not found\n");
            } else {
                printf("%s: %d\n", input + 4, score);
            }
        } else if (strncmp(input, "print", 5) == 0) {
            print_game(&game);
        } else if (strncmp(input, "exit", 4) == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}