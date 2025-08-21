//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21

#define TILE_WALL '#'
#define TILE_FLOOR '.'
#define TILE_PLAYER '@'
#define TILE_MONSTER 'M'

typedef struct _dungeon {
    char tiles[DUNGEON_WIDTH][DUNGEON_HEIGHT];
    int player_x, player_y;
    int num_monsters;
    int monsters[10][2];
} dungeon_t;

void generate_dungeon(dungeon_t *dungeon) {
    int x, y, i;

    // Fill the dungeon with walls
    for (x = 0; x < DUNGEON_WIDTH; x++) {
        for (y = 0; y < DUNGEON_HEIGHT; y++) {
            dungeon->tiles[x][y] = TILE_WALL;
        }
    }

    // Create the player
    dungeon->player_x = DUNGEON_WIDTH / 2;
    dungeon->player_y = DUNGEON_HEIGHT / 2;
    dungeon->tiles[dungeon->player_x][dungeon->player_y] = TILE_PLAYER;

    // Create the monsters
    dungeon->num_monsters = 10;
    for (i = 0; i < dungeon->num_monsters; i++) {
        int monster_x, monster_y;
        do {
            monster_x = rand() % DUNGEON_WIDTH;
            monster_y = rand() % DUNGEON_HEIGHT;
        } while (dungeon->tiles[monster_x][monster_y] != TILE_FLOOR);
        dungeon->monsters[i][0] = monster_x;
        dungeon->monsters[i][1] = monster_y;
        dungeon->tiles[monster_x][monster_y] = TILE_MONSTER;
    }
}

void print_dungeon(dungeon_t *dungeon) {
    int x, y;

    for (y = 0; y < DUNGEON_HEIGHT; y++) {
        for (x = 0; x < DUNGEON_WIDTH; x++) {
            printf("%c", dungeon->tiles[x][y]);
        }
        printf("\n");
    }
}

int main() {
    dungeon_t dungeon;

    srand(time(NULL));

    generate_dungeon(&dungeon);
    print_dungeon(&dungeon);

    return 0;
}