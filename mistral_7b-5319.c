//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 25
#define HEIGHT 15
#define DEPTH 5
#define ROOM_MIN 5
#define ROOM_MAX 15

typedef struct {
    int x, y;
} Point;

char dungeon[WIDTH][HEIGHT][DEPTH + 1];

void generate_room(int x, int y, int z) {
    int room_width = rand() % (ROOM_MAX - ROOM_MIN + 1) + ROOM_MIN;
    int room_height = rand() % (ROOM_MAX - ROOM_MIN + 1) + ROOM_MIN;

    for (int rx = 0; rx < room_width; rx++) {
        for (int ry = 0; ry < room_height; ry++) {
            if (rx < room_width / 2 && ry < room_height / 2)
                dungeon[x + rx][y + ry][z] = '+'; // wall
            else
                dungeon[x + rx][y + ry][z] = ' '; // empty
        }
    }

    for (int i = 0; i < 3; i++) {
        int tx = x + rand() % (room_width + 2) - room_width / 2;
        int ty = y + rand() % (room_height + 2) - room_height / 2;
        int tz = z;

        if (tx >= 0 && tx < WIDTH && ty >= 0 && ty < HEIGHT && dungeon[tx][ty][tz] == ' ') {
            dungeon[tx][ty][tz] = 'E'; // door
            dungeon[x + room_width / 2][y + room_height / 2][z] = 'S'; // player start
        }
    }
}

void generate_dungeon() {
    srand(time(NULL));

    for (int z = 0; z < DEPTH; z++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                if (z == 0)
                    dungeon[x][y][z] = '.' == (x % 2) ? '#' : ' '; // floor
                else
                    generate_room(x, y, z);
            }
        }
    }
}

void print_dungeon() {
    for (int z = 0; z < DEPTH; z++) {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", dungeon[x][y][z]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    generate_dungeon();
    print_dungeon();

    return 0;
}