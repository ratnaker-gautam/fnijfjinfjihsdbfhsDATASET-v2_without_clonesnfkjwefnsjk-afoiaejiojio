//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

typedef enum { PLAYER, WALL, DOOR, MONSTER, TREASURE } TileType;

void generate_map(int map[WIDTH][HEIGHT]) {
    srand(time(NULL));
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            map[x][y] = (rand() % 10 > 5) ? WALL : (x == WIDTH - 2 && y == HEIGHT - 2) ? DOOR : 0;

            if (map[x][y] == 0) {
                if (x < WIDTH - 1 && map[x + 1][y] == WALL)
                    map[x][y] = MONSTER;
                else if (x > 0 && map[x - 1][y] == WALL)
                    map[x][y] = TREASURE;
            }
        }
    }
}

void print_map(int map[WIDTH][HEIGHT], Position player) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y)
                printf("@");
            else
                switch (map[x][y]) {
                    case WALL:
                        printf("#");
                        break;
                    case DOOR:
                        printf("+");
                        break;
                    case MONSTER:
                        printf("M");
                        break;
                    case TREASURE:
                        printf("$");
                        break;
                    default:
                        printf(".");
                }
        }
        printf("\n");
    }
}

int main() {
    int map[WIDTH][HEIGHT];
    Position player = { WIDTH / 2, HEIGHT / 2 };

    generate_map(map);
    print_map(map, player);

    while (1) {
        // Game logic goes here
    }

    return 0;
}