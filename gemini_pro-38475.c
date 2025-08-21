//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21

typedef struct {
    int x, y;
} Point;

typedef enum {
    EMPTY,
    WALL,
    PLAYER,
    ENEMY
} Tile;

Tile dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

void generate_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = EMPTY;
        }
    }

    srand(time(NULL));

    for (int i = 0; i < DUNGEON_HEIGHT * DUNGEON_WIDTH / 10; i++) {
        int x = rand() % DUNGEON_WIDTH;
        int y = rand() % DUNGEON_HEIGHT;

        dungeon[y][x] = WALL;
    }

    Point player_pos;
    player_pos.x = rand() % DUNGEON_WIDTH;
    player_pos.y = rand() % DUNGEON_HEIGHT;
    dungeon[player_pos.y][player_pos.x] = PLAYER;

    for (int i = 0; i < DUNGEON_HEIGHT * DUNGEON_WIDTH / 20; i++) {
        int x = rand() % DUNGEON_WIDTH;
        int y = rand() % DUNGEON_HEIGHT;

        if (dungeon[y][x] == EMPTY) {
            dungeon[y][x] = ENEMY;
        }
    }
}

void print_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            switch (dungeon[y][x]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case PLAYER:
                    printf("@");
                    break;
                case ENEMY:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    generate_dungeon();
    print_dungeon();

    return 0;
}