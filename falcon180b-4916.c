//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE WIDTH * HEIGHT

typedef enum {
    WALL = '#',
    FLOOR = '.',
    EXIT = 'E',
    PLAYER = '@',
    ENEMY = 'E',
    ITEM = '$'
} Tile;

void generate_map(Tile map[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            map[y][x] = WALL;
        }
    }

    map[0][0] = FLOOR;
    map[HEIGHT - 1][WIDTH - 1] = EXIT;
}

int main() {
    srand(time(NULL));
    Tile map[HEIGHT][WIDTH];
    generate_map(map);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        system("clear");

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", map[y][x]);
            }
            printf("\n");
        }

        printf("Score: %d\n", player_y * WIDTH + player_x);

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                if (player_y > 0 && map[player_y - 1][player_x] == FLOOR) {
                    player_y--;
                }
                break;
            case's':
                if (player_y < HEIGHT - 1 && map[player_y + 1][player_x] == FLOOR) {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && map[player_y][player_x - 1] == FLOOR) {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < WIDTH - 1 && map[player_y][player_x + 1] == FLOOR) {
                    player_x++;
                }
                break;
            default:
                break;
        }

        if (map[player_y][player_x] == ENEMY) {
            printf("You died!\n");
            return 0;
        } else if (map[player_y][player_x] == ITEM) {
            printf("You found an item!\n");
        }
    }

    return 0;
}