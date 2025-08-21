//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MAP_SIZE 20
#define MAX_MONSTERS 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char *name;
    Position pos;
    int health;
} Character;

typedef struct {
    char map[MAX_MAP_SIZE][MAX_MAP_SIZE];
    Character player;
    Character monsters[MAX_MONSTERS];
    int monster_count;
} Game;

void initialize_map(Game *game) {
    for (int i = 0; i < MAX_MAP_SIZE; i++) {
        for (int j = 0; j < MAX_MAP_SIZE; j++) {
            game->map[i][j] = '.';
        }
    }
}

void place_player(Game *game) {
    game->player.pos.x = MAX_MAP_SIZE / 2;
    game->player.pos.y = MAX_MAP_SIZE / 2;
    game->map[game->player.pos.y][game->player.pos.x] = '@';
}

void spawn_monsters(Game *game) {
    game->monster_count = MAX_MONSTERS;
    for (int i = 0; i < game->monster_count; i++) {
        game->monsters[i].name = (char *)malloc(10 * sizeof(char));
        sprintf(game->monsters[i].name, "Monster%d", i + 1);
        game->monsters[i].health = 10;
        do {
            game->monsters[i].pos.x = rand() % MAX_MAP_SIZE;
            game->monsters[i].pos.y = rand() % MAX_MAP_SIZE;
        } while (game->map[game->monsters[i].pos.y][game->monsters[i].pos.x] != '.');
        game->map[game->monsters[i].pos.y][game->monsters[i].pos.x] = 'M';
    }
}

void display_map(Game *game) {
    for (int i = 0; i < MAX_MAP_SIZE; i++) {
        for (int j = 0; j < MAX_MAP_SIZE; j++) {
            printf("%c ", game->map[i][j]);
        }
        printf("\n");
    }
}

void move_player(Game *game, char direction) {
    int new_x = game->player.pos.x;
    int new_y = game->player.pos.y;

    switch (direction) {
        case 'w': new_y--; break; // up
        case 's': new_y++; break; // down
        case 'a': new_x--; break; // left
        case 'd': new_x++; break; // right
    }

    if (new_x >= 0 && new_x < MAX_MAP_SIZE && new_y >= 0 && new_y < MAX_MAP_SIZE) {
        game->map[game->player.pos.y][game->player.pos.x] = '.';
        game->player.pos.x = new_x;
        game->player.pos.y = new_y;

        if (game->map[game->player.pos.y][game->player.pos.x] == 'M') {
            printf("Encountered %s!\n", game->monsters[0].name);
        }
        game->map[game->player.pos.y][game->player.pos.x] = '@';
    }
}

int main() {
    srand(time(NULL));
    Game game;
    initialize_map(&game);
    place_player(&game);
    spawn_monsters(&game);

    char command;
    while (1) {
        display_map(&game);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        if (command == 'q') {
            break;
        }
        move_player(&game, command);
    }

    for (int i = 0; i < game.monster_count; i++) {
        free(game.monsters[i].name);
    }

    return 0;
}