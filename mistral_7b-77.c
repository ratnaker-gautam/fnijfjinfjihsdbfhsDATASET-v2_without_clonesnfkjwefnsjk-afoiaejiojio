//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 11
#define DEPTH 5
#define TOTAL_CELLS (WIDTH * HEIGHT * DEPTH)

typedef struct {
    int x, y, z;
} cell;

int dungeon[TOTAL_CELLS];

void init_dungeon() {
    int i;
    for (i = 0; i < TOTAL_CELLS; i++) {
        dungeon[i] = 0;
    }
}

void generate_room(int x, int y, int z) {
    int room_x, room_y, room_w, room_h, i;

    room_x = x + rand() % (WIDTH - 3) + 1;
    room_y = y + rand() % (HEIGHT - 3) + 1;
    room_w = 1 + rand() % 6;
    room_h = 1 + rand() % 6;

    for (i = 0; i < room_w * room_h; i++) {
        int rx = room_x + i % room_w, ry = room_y + i / room_w;
        if (rx < WIDTH && ry < HEIGHT && ry >= 0 && rx >= 0 && z >= 0) {
            dungeon[rx + ry * WIDTH + z * WIDTH * HEIGHT] = 1;
        }
    }
}

void generate_dungeon() {
    int i, room_count = 0;

    srand(time(NULL));

    init_dungeon();

    for (i = 0; i < DEPTH; i++) {
        int x = rand() % WIDTH, y = rand() % HEIGHT;
        generate_room(x, y, i);
        room_count++;
    }

    dungeon[WIDTH * HEIGHT * DEPTH / 2] = 2; // Place player in the middle
}

void print_dungeon() {
    int i, x, y, z;

    for (z = 0; z < DEPTH; z++) {
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                int index = x + y * WIDTH + z * WIDTH * HEIGHT;
                if (index < 0 || index >= TOTAL_CELLS) continue;
                if (dungeon[index] == 0) printf(" . ");
                else if (dungeon[index] == 1) printf("## ");
                else if (dungeon[index] == 2) printf("@ ");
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