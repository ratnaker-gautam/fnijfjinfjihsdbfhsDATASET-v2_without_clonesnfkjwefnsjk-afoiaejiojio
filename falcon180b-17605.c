//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOMS 100

enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+'
};

struct room {
    int x, y;
    int h, w;
};

void generate_room(struct room *room, int r, int c) {
    room->x = r;
    room->y = c;
    room->h = rand() % (HEIGHT - 2) + 1;
    room->w = rand() % (WIDTH - 2) + 1;
}

void generate_map(char map[HEIGHT][WIDTH]) {
    srand(time(NULL));
    int rooms_generated = 0;
    struct room rooms[MAX_ROOMS];

    for (int i = 0; i < MAX_ROOMS; i++) {
        generate_room(&rooms[i], rand() % HEIGHT, rand() % WIDTH);
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = WALL;
            } else {
                for (int k = 0; k < rooms_generated; k++) {
                    if (i >= rooms[k].y && i < (rooms[k].y + rooms[k].h) &&
                        j >= rooms[k].x && j < (rooms[k].x + rooms[k].w)) {
                        map[i][j] = FLOOR;
                    }
                }
            }
        }
    }
}

void print_map(char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}