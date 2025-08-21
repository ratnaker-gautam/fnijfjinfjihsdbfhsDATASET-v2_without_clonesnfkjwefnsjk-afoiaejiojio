//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define MAX_MONSTERS 10
#define MAX_ITEMS 10

typedef enum {
    WALL = '#',
    FLOOR = '. ',
    PLAYER = '@',
    MONSTER = 'M',
    ITEM = '*',
    EXIT = 'E'
} tile_t;

typedef struct {
    int x;
    int y;
} point_t;

void generate_map(tile_t map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j] = WALL;
        }
    }

    map[0][0] = FLOOR;
    map[HEIGHT - 1][WIDTH - 1] = EXIT;
}

void generate_monsters(tile_t map[HEIGHT][WIDTH], point_t monsters[MAX_MONSTERS]) {
    srand(time(NULL));

    for (int i = 0; i < MAX_MONSTERS; ++i) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (map[x][y]!= FLOOR);

        monsters[i] = (point_t) {x, y};
        map[x][y] = MONSTER;
    }
}

void generate_items(tile_t map[HEIGHT][WIDTH], point_t items[MAX_ITEMS]) {
    srand(time(NULL));

    for (int i = 0; i < MAX_ITEMS; ++i) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (map[x][y]!= FLOOR);

        items[i] = (point_t) {x, y};
        map[x][y] = ITEM;
    }
}

int main() {
    tile_t map[HEIGHT][WIDTH];
    point_t player = (point_t) {0, 0};
    point_t monsters[MAX_MONSTERS];
    point_t items[MAX_ITEMS];

    generate_map(map);
    generate_monsters(map, monsters);
    generate_items(map, items);

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        printf("You see %d monsters and %d items.\n", MAX_MONSTERS, MAX_ITEMS);

        getchar();
    }

    return 0;
}