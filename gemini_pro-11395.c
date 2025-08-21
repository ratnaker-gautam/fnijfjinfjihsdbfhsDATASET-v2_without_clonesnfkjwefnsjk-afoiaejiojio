//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 10

typedef struct {
    int x, y, w, h;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms = 0;

void generate_room(int x, int y, int w, int h) {
    rooms[num_rooms].x = x;
    rooms[num_rooms].y = y;
    rooms[num_rooms].w = w;
    rooms[num_rooms].h = h;
    num_rooms++;
}

void generate_dungeon() {
    int i, j, r;

    // Create the dungeon grid.
    char grid[WIDTH][HEIGHT];
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j] = '#';
        }
    }

    // Generate the rooms.
    for (i = 0; i < MAX_ROOMS; i++) {
        // Get a random room size.
        r = rand() % 10 + 5;

        // Generate a random room position.
        int x = rand() % (WIDTH - r - 1) + 1;
        int y = rand() % (HEIGHT - r - 1) + 1;

        // Create the room.
        generate_room(x, y, r, r);

        // Carve the room out of the dungeon grid.
        for (j = x; j < x + r; j++) {
            for (int k = y; k < y + r; k++) {
                grid[j][k] = '.';
            }
        }
    }

    // Connect the rooms with corridors.
    for (i = 0; i < num_rooms - 1; i++) {
        // Get the two rooms to connect.
        Room *r1 = &rooms[i];
        Room *r2 = &rooms[i + 1];

        // Get the midpoint of the two rooms.
        int x1 = r1->x + r1->w / 2;
        int y1 = r1->y + r1->h / 2;
        int x2 = r2->x + r2->w / 2;
        int y2 = r2->y + r2->h / 2;

        // Carve a corridor between the two rooms.
        for (j = x1; j < x2; j++) {
            grid[j][y1] = '.';
        }
        for (j = y1; j < y2; j++) {
            grid[x2][j] = '.';
        }
    }

    // Print the dungeon.
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Generate the dungeon.
    generate_dungeon();

    return 0;
}