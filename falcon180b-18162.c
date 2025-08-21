//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_ROOMS 10

enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+',
    PLAYER = '@',
    ENEMY = 'E'
};

void generate_room(int x, int y, int w, int h, char room[HEIGHT][WIDTH]) {
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (i == 0 || i == h - 1 || j == 0 || j == w - 1) {
                room[i][j] = WALL;
            } else {
                room[i][j] = FLOOR;
            }
        }
    }
}

void generate_dungeon(char dungeon[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = rand() % 2? WALL : FLOOR;
        }
    }

    int num_rooms = rand() % (HEIGHT / 2) + 1;
    int room_size = WIDTH / num_rooms;

    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % (HEIGHT / 2) * 2 + 1;
        int y = rand() % (HEIGHT / 2) * 2 + 1;
        int w = room_size - 1;
        int h = room_size - 1;

        while (w + x >= WIDTH || h + y >= HEIGHT) {
            w--;
            h--;
        }

        generate_room(x, y, w, h, dungeon);
    }
}

void print_dungeon(const char dungeon[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char dungeon[HEIGHT][WIDTH];
    generate_dungeon(dungeon);
    print_dungeon(dungeon);

    return 0;
}