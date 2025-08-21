//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 100
#define MAX_WALLS 1000

struct Room {
    int x, y;
    int width, height;
    int walls[4][2];
};

struct Dungeon {
    int width, height;
    struct Room rooms[MAX_ROOMS];
};

void generate_dungeon(struct Dungeon *dungeon) {
    // Set the dimensions of the dungeon
    dungeon->width = 10;
    dungeon->height = 10;

    // Generate the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        int x = rand() % (dungeon->width - 1);
        int y = rand() % (dungeon->height - 1);
        int width = rand() % 3 + 3;
        int height = rand() % 3 + 3;
        int walls[4][2] = {{rand() % (dungeon->width - 1), rand() % (dungeon->height - 1)},
                        {rand() % (dungeon->width - 1), rand() % (dungeon->height - 1)},
                        {rand() % (dungeon->width - 1), rand() % (dungeon->height - 1)},
                        {rand() % (dungeon->width - 1), rand() % (dungeon->height - 1)}};
        dungeon->rooms[i].x = x;
        dungeon->rooms[i].y = y;
        dungeon->rooms[i].width = width;
        dungeon->rooms[i].height = height;
        for (int j = 0; j < 4; j++) {
            dungeon->rooms[i].walls[j][0] = walls[j][0];
            dungeon->rooms[i].walls[j][1] = walls[j][1];
        }
    }
}

int main() {
    // Initialize the dungeon
    struct Dungeon dungeon;
    dungeon.width = 10;
    dungeon.height = 10;

    // Generate the dungeon
    generate_dungeon(&dungeon);

    // Print the dungeon
    printf("Dungeon Dimensions: %d x %d\n", dungeon.width, dungeon.height);
    printf("Number of Rooms: %d\n", MAX_ROOMS);
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d:\n", i);
        printf("X: %d\n", dungeon.rooms[i].x);
        printf("Y: %d\n", dungeon.rooms[i].y);
        printf("Width: %d\n", dungeon.rooms[i].width);
        printf("Height: %d\n", dungeon.rooms[i].height);
        for (int j = 0; j < 4; j++) {
            printf("Wall %d:\n", j);
            printf("X: %d\n", dungeon.rooms[i].walls[j][0]);
            printf("Y: %d\n", dungeon.rooms[i].walls[j][1]);
        }
        printf("\n");
    }
    return 0;
}