//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE (WIDTH * HEIGHT)
#define MAX_MONSTERS 20
#define MAX_ITEMS 50

typedef enum {
    TILE_WALL = '#',
    TILE_FLOOR = '.',
    TILE_DOOR = '+',
    TILE_ITEM = '$',
    TILE_MONSTER = 'M'
} TileType;

typedef struct {
    int x, y;
    TileType type;
} Tile;

Tile map[MAP_SIZE];
Tile player;

void init_map() {
    srand(time(NULL));

    for (int i = 0; i < MAP_SIZE; ++i) {
        map[i].x = i % WIDTH;
        map[i].y = i / WIDTH;
        map[i].type = TILE_WALL;
    }

    player.x = (rand() % WIDTH) + 1;
    player.y = (rand() % HEIGHT) + 1;
    player.type = TILE_FLOOR;

    map[player.y * WIDTH + player.x] = player;
}

void print_map() {
    for (int i = 0; i < MAP_SIZE; ++i) {
        if (map[i].type == TILE_WALL || map[i].type == TILE_DOOR) {
            printf("#");
        } else if (map[i].type == TILE_FLOOR) {
            printf(". ");
        } else if (map[i].type == TILE_ITEM) {
            printf("$");
        } else if (map[i].type == TILE_MONSTER) {
            printf("M");
        }
    }
}

int main() {
    init_map();

    while (1) {
        print_map();

        char command;
        scanf(" %c", &command);

        switch (command) {
            case 'w':
                if (player.y > 1 && map[player.y - 2].type == TILE_FLOOR) {
                    player.y -= 2;
                }
                break;
            case's':
                if (player.y < HEIGHT - 2 && map[player.y + 2].type == TILE_FLOOR) {
                    player.y += 2;
                }
                break;
            case 'a':
                if (player.x > 1 && map[player.x - 2].type == TILE_FLOOR) {
                    player.x -= 2;
                }
                break;
            case 'd':
                if (player.x < WIDTH - 2 && map[player.x + 2].type == TILE_FLOOR) {
                    player.x += 2;
                }
                break;
            default:
                break;
        }

        if (player.x == 1 && player.y == 1) {
            printf("You won!");
            return 0;
        }
    }

    return 0;
}