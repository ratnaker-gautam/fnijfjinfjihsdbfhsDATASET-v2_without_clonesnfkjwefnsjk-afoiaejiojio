//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 10
#define HALLWAY_WIDTH 1

typedef struct {
    int x, y;
} point;

char dungeon[HEIGHT][WIDTH];

bool in_bounds(point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT;
}

void carve_room(point center) {
    int x = center.x, y = center.y;
    int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            dungeon[y + i][x + j] = '.' ;
        }
    }

    if (width > 2) {
        int exit_x = x + rand() % (width - 1) + 1;
        int exit_y = y + rand() % (height - 1) + 1;
        dungeon[exit_y][exit_x] = 'X';

        carve_hallway(center, (point){x + width, y + height});
        carve_hallway((point){x + width, y + height}, center);
    }
}

void carve_hallway(point start, point end) {
    int dx = abs(start.x - end.x);
    int dy = abs(start.y - end.y);

    int sx = start.x < end.x ? 1 : -1;
    int sy = start.y < end.y ? 1 : -1;

    for (int i = 0; i < dx + dy; i++) {
        point curr = (point){start.x + sx * i, start.y + sy * i};
        if (!in_bounds(curr)) continue;

        if (dungeon[curr.y][curr.x] != '.' && dungeon[curr.y][curr.x] != 'X') {
            dungeon[curr.y][curr.x] = '.';
            carve_room((point){curr.x + rand() % 2 - 1, curr.y + rand() % 2 - 1});
        }
    }
}

void init_dungeon() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = '#';
        }
    }

    carve_room((point){rand() % WIDTH, rand() % HEIGHT});
}

void print_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init_dungeon();
    print_dungeon();

    return 0;
}