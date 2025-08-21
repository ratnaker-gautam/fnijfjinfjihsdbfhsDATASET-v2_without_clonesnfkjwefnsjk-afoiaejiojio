//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define WALL 1
#define FLOOR 0

int dungeon[WIDTH][HEIGHT];

void init_dungeon() {
    int x, y;

    srand(time(NULL));

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            dungeon[x][y] = FLOOR;
        }
    }

    dungeon[rand() % WIDTH][rand() % HEIGHT] = WALL; // Set a random wall as entrance

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (dungeon[x][y] == FLOOR && (x > 0 && dungeon[x - 1][y] == WALL) ||
                (x < WIDTH - 1 && dungeon[x + 1][y] == WALL) ||
                (y > 0 && dungeon[x][y - 1] == WALL) ||
                (y < HEIGHT - 1 && dungeon[x][y + 1] == WALL)) {
                dungeon[x][y] = WALL; // Generate random walls around the floor
            }
        }
    }
}

void print_dungeon() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%d", dungeon[x][y]);
        }
        printf("\n");
    }
}

int main() {
    init_dungeon();
    print_dungeon();

    return 0;
}