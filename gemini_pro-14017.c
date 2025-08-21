//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21
#define MAX_ROOMS 10

struct Room {
    int x1, y1, x2, y2;
};

struct Dungeon {
    char grid[DUNGEON_HEIGHT][DUNGEON_WIDTH];
    struct Room rooms[MAX_ROOMS];
    int num_rooms;
};

void generate_dungeon(struct Dungeon *dungeon) {
    // Clear the dungeon grid
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon->grid[i][j] = '#';
        }
    }

    // Generate random rooms
    srand(time(NULL));
    dungeon->num_rooms = rand() % MAX_ROOMS + 1;
    for (int i = 0; i < dungeon->num_rooms; i++) {
        int x1 = rand() % (DUNGEON_WIDTH - 4) + 2;
        int y1 = rand() % (DUNGEON_HEIGHT - 4) + 2;
        int x2 = rand() % (DUNGEON_WIDTH - x1 - 2) + x1 + 2;
        int y2 = rand() % (DUNGEON_HEIGHT - y1 - 2) + y1 + 2;

        dungeon->rooms[i].x1 = x1;
        dungeon->rooms[i].y1 = y1;
        dungeon->rooms[i].x2 = x2;
        dungeon->rooms[i].y2 = y2;

        // Carve out the room
        for (int j = y1; j <= y2; j++) {
            for (int k = x1; k <= x2; k++) {
                dungeon->grid[j][k] = '.';
            }
        }
    }

    // Connect the rooms
    for (int i = 0; i < dungeon->num_rooms - 1; i++) {
        int x1 = dungeon->rooms[i].x1 + rand() % (dungeon->rooms[i].x2 - dungeon->rooms[i].x1);
        int y1 = dungeon->rooms[i].y1 + rand() % (dungeon->rooms[i].y2 - dungeon->rooms[i].y1);

        int x2 = dungeon->rooms[i + 1].x1 + rand() % (dungeon->rooms[i + 1].x2 - dungeon->rooms[i + 1].x1);
        int y2 = dungeon->rooms[i + 1].y1 + rand() % (dungeon->rooms[i + 1].y2 - dungeon->rooms[i + 1].y1);

        // Carve out the corridor
        for (int j = y1; j != y2; j += (y2 - y1) / abs(y2 - y1)) {
            dungeon->grid[j][x1] = '.';
        }

        for (int j = x1; j != x2; j += (x2 - x1) / abs(x2 - x1)) {
            dungeon->grid[y2][j] = '.';
        }
    }

    // Add the player
    dungeon->grid[1][1] = '@';
}

void print_dungeon(struct Dungeon *dungeon) {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            printf("%c", dungeon->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    struct Dungeon dungeon;
    generate_dungeon(&dungeon);
    print_dungeon(&dungeon);
    return 0;
}