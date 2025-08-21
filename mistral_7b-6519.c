//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define NUM_ROOMS 5

typedef struct {
    char description[MAX_LINE];
    char *exits;
} Room;

typedef struct {
    Room rooms[NUM_ROOMS];
    int current_room;
} Game;

void create_game(Game *game);
void describe_room(Game *game);
void move_room(Game *game, char *direction);

int main() {
    Game game;
    create_game(&game);

    char command[MAX_LINE];

    while (1) {
        describe_room(&game);
        printf("> ");
        fgets(command, MAX_LINE, stdin);
        command[strlen(command) - 1] = '\0';

        if (strlen(command) == 0)
            continue;

        if (strchr(command, 'quit') != NULL)
            break;

        move_room(&game, strtok(command, " "));
    }

    return 0;
}

void create_game(Game *game) {
    strcpy(game->rooms[0].description, "You are in a small room with a door to the north.\n");
    game->rooms[0].exits = "north";

    strcpy(game->rooms[1].description, "You are in a large room with doors to the east and west.\n");
    game->rooms[1].exits = "east west";

    strcpy(game->rooms[2].description, "You are in a dark room with a rusty key on the ground.\n");
    game->rooms[2].exits = NULL;

    strcpy(game->rooms[3].description, "You are in a room with a sleeping dragon.\n");
    game->rooms[3].exits = NULL;

    strcpy(game->rooms[4].description, "You are in a large treasure room!\n");
    game->rooms[4].exits = NULL;

    game->current_room = 0;
}

void describe_room(Game *game) {
    printf("%s", game->rooms[game->current_room].description);
}

void move_room(Game *game, char *direction) {
    char *token;
    int next_room = -1;

    token = strtok(game->rooms[game->current_room].exits, " ");

    if (token != NULL && strcmp(direction, token) == 0) {
        next_room = game->current_room + 1;
    }

    if (next_room >= 0 && next_room < NUM_ROOMS) {
        game->current_room = next_room;
    } else {
        printf("You cannot go that way.\n");
    }
}