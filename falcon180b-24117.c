//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

enum tile_type {
    EMPTY,
    WALL,
    PLAYER,
    ENEMY,
    POWERUP
};

void generate_map(char map[MAP_HEIGHT][MAP_WIDTH], int player_x, int player_y) {
    srand(time(0));
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            map[i][j] = rand() % 5? WALL : EMPTY;
        }
    }
    map[player_y][player_x] = PLAYER;
}

void print_map(const char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            switch (map[i][j]) {
                case EMPTY:
                    printf(".");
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
                case POWERUP:
                    printf("*");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    char map[MAP_HEIGHT][MAP_WIDTH];
    generate_map(map, 0, 0);
    print_map(map);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");
        print_map(map);

        char key;
        scanf("%c", &key);

        switch (key) {
            case 'w':
                if (player_y > 0 && map[player_y - 1][player_x] == EMPTY) {
                    --player_y;
                }
                break;
            case's':
                if (player_y < MAP_HEIGHT - 1 && map[player_y + 1][player_x] == EMPTY) {
                    ++player_y;
                }
                break;
            case 'a':
                if (player_x > 0 && map[player_y][player_x - 1] == EMPTY) {
                    --player_x;
                }
                break;
            case 'd':
                if (player_x < MAP_WIDTH - 1 && map[player_y][player_x + 1] == EMPTY) {
                    ++player_x;
                }
                break;
            default:
                continue;
        }

        if (map[player_y][player_x] == POWERUP) {
            map[player_y][player_x] = EMPTY;
            printf("You found a power-up!\n");
        }
    }

    return 0;
}