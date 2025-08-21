//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: happy
// Generate a unique C Procedurally Generated Maze example program in a happy style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define TOTAL_ROOMS 5

// Structure to represent a room
struct Room {
    int x;
    int y;
    int size;
};

// Function to generate a random room
void generateRoom(struct Room *room) {
    room->x = rand() % WIDTH;
    room->y = rand() % HEIGHT;
    room->size = rand() % 3 + 1;
}

// Function to draw a maze
void drawMaze(struct Room rooms[TOTAL_ROOMS]) {
    // Draw walls around each room
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        struct Room room = rooms[i];
        for (int j = 0; j < room.size; j++) {
            for (int k = 0; k < room.size; k++) {
                printf("|");
            }
            printf("\n");
        }
    }
}

// Function to connect two rooms
void connectRooms(struct Room room1, struct Room room2) {
    // Randomly select a wall to connect
    int wallIndex = rand() % 4;
    switch (wallIndex) {
        case 0:
            // Connect the top wall
            for (int i = 0; i < room1.size; i++) {
                for (int j = 0; j < room2.size; j++) {
                    if (i == 0 || j == 0) {
                        printf("|");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 1:
            // Connect the bottom wall
            for (int i = 0; i < room1.size; i++) {
                for (int j = 0; j < room2.size; j++) {
                    if (i == room1.size - 1 || j == room2.size - 1) {
                        printf("|");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 2:
            // Connect the left wall
            for (int i = 0; i < room1.size; i++) {
                for (int j = 0; j < room2.size; j++) {
                    if (j == 0 || i == 0) {
                        printf("|");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 3:
            // Connect the right wall
            for (int i = 0; i < room1.size; i++) {
                for (int j = 0; j < room2.size; j++) {
                    if (j == room2.size - 1 || i == room1.size - 1) {
                        printf("|");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
    }
}

int main() {
    srand(time(NULL));

    // Generate a random maze
    struct Room rooms[TOTAL_ROOMS];
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        generateRoom(&rooms[i]);
    }

    // Connect the rooms
    for (int i = 0; i < TOTAL_ROOMS; i++) {
        for (int j = 0; j < TOTAL_ROOMS; j++) {
            if (i != j) {
                connectRooms(rooms[i], rooms[j]);
            }
        }
    }

    // Draw the maze
    drawMaze(rooms);

    return 0;
}