//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Cell;

void init_map(Cell map[20][40], int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            map[i][j].symbol = '.';
            map[i][j].color = 0;
        }
    }
}

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int rand_bool() {
    return rand() % 2;
}

void generate_dungeon(Cell map[20][40], int width, int height) {
    int start_x = rand_int(0, width - 1);
    int start_y = rand_int(0, height - 1);
    map[start_x][start_y].symbol = '@';
    map[start_x][start_y].color = 1;

    for (int i = 0; i < 10; i++) {
        Point p = {start_x, start_y};
        int count = 0;
        while (count < 100) {
            int dx = rand_int(-1, 1);
            int dy = rand_int(-1, 1);
            if (dx == 0 && dy == 0) {
                dx = rand_int(-1, 1);
                dy = rand_int(-1, 1);
            }
            p.x += dx;
            p.y += dy;
            if (p.x >= 0 && p.x < width && p.y >= 0 && p.y < height) {
                if (map[p.x][p.y].symbol == '.') {
                    map[p.x][p.y].symbol = '#';
                    count++;
                }
            }
        }
    }
}

void print_map(Cell map[20][40], int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cell map[20][40];
    init_map(map, 20, 40);

    generate_dungeon(map, 20, 40);

    print_map(map, 20, 40);

    return 0;
}