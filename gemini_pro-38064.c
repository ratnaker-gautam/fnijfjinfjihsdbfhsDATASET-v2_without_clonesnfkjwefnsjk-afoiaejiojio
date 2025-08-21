//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21
#define MAX_ROOMS 10

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

Room rooms[MAX_ROOMS];
int num_rooms = 0;

void generate_dungeon() {
    // Create the root room
    rooms[0].x = DUNGEON_WIDTH / 2;
    rooms[0].y = DUNGEON_HEIGHT / 2;
    rooms[0].width = 10;
    rooms[0].height = 10;
    num_rooms++;

    // Generate the remaining rooms
    for (int i = 1; i < MAX_ROOMS; i++) {
        // Choose a random room to connect to
        int parent_room = rand() % num_rooms;

        // Determine the direction of the new room
        int direction = rand() % 4;
        int dx, dy;
        switch (direction) {
            case 0:  // North
                dx = 0;
                dy = -1;
                break;
            case 1:  // East
                dx = 1;
                dy = 0;
                break;
            case 2:  // South
                dx = 0;
                dy = 1;
                break;
            case 3:  // West
                dx = -1;
                dy = 0;
                break;
        }

        // Calculate the position of the new room
        rooms[i].x = rooms[parent_room].x + dx * (rooms[parent_room].width + rand() % 10);
        rooms[i].y = rooms[parent_room].y + dy * (rooms[parent_room].height + rand() % 10);

        // Calculate the size of the new room
        rooms[i].width = rand() % 10 + 5;
        rooms[i].height = rand() % 10 + 5;

        // Add the new room to the array
        num_rooms++;
    }
}

void print_dungeon() {
    // Create a 2D array to represent the dungeon
    char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

    // Initialize the dungeon to all walls
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '#';
        }
    }

    // Draw the rooms
    for (int i = 0; i < num_rooms; i++) {
        for (int y = rooms[i].y; y < rooms[i].y + rooms[i].height; y++) {
            for (int x = rooms[i].x; x < rooms[i].x + rooms[i].width; x++) {
                dungeon[y][x] = '.';
            }
        }
    }

    // Print the dungeon
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the dungeon
    generate_dungeon();

    // Print the dungeon
    print_dungeon();

    return 0;
}