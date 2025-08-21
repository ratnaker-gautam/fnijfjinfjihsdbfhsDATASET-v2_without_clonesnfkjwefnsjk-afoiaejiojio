//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_MONSTERS 20
#define MAX_ITEMS 100

typedef enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+',
    PLAYER = '@',
    MONSTER = 'M',
    ITEM = '$'
} tile_t;

typedef struct {
    int x, y;
    char symbol;
} tile_data_t;

tile_data_t map[HEIGHT][WIDTH];
tile_data_t player;
tile_data_t monsters[MAX_MONSTERS];
tile_data_t items[MAX_ITEMS];
int num_monsters = 0;
int num_items = 0;

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j].symbol = WALL;
        }
    }

    player.symbol = PLAYER;
    player.x = 0;
    player.y = HEIGHT / 2;

    map[player.y][player.x] = player;

    srand(time(NULL));
    for (int i = 0; i < num_monsters; i++) {
        monsters[i].symbol = MONSTER;
        monsters[i].x = rand() % WIDTH;
        monsters[i].y = rand() % HEIGHT;

        map[monsters[i].y][monsters[i].x] = monsters[i];
    }

    for (int i = 0; i < num_items; i++) {
        items[i].symbol = ITEM;
        items[i].x = rand() % WIDTH;
        items[i].y = rand() % HEIGHT;

        map[items[i].y][items[i].x] = items[i];
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    init_map();
    print_map();

    return 0;
}