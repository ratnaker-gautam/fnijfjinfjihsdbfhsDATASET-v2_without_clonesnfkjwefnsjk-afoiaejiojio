//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ROOMS 20

typedef struct {
    int x;
    int y;
    char symbol;
} Cell;

typedef struct {
    int x;
    int y;
    char symbol;
} Object;

Cell map[HEIGHT][WIDTH];
Cell player;
Object objects[MAX_ROOMS];
int num_objects;

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j].symbol = '.';
        }
    }
}

void generate_room(int x, int y) {
    int w = rand() % 5 + 3;
    int h = rand() % 5 + 3;

    for (int i = x; i < x + w; i++) {
        for (int j = y; j < y + h; j++) {
            map[j][i].symbol = '#';
        }
    }
}

void generate_objects() {
    srand(time(NULL));

    int num_rooms = rand() % MAX_ROOMS + 1;

    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;

        while (map[y][x].symbol!= '.') {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        }

        generate_room(x, y);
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
    generate_objects();

    player.x = rand() % HEIGHT;
    player.y = rand() % WIDTH;
    player.symbol = '@';

    map[player.y][player.x].symbol = player.symbol;

    print_map();

    return 0;
}