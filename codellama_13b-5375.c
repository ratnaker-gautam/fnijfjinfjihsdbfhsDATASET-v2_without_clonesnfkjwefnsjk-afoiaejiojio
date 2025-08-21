//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: rigorous
/*
 * C Haunted House Simulator
 *
 * This program simulates a haunted house by generating a random path for the player to follow,
 * with obstacles and hidden rooms that can be accessed by finding the correct path.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_OBSTACLES 5
#define MAX_ROOM_SIZE 10
#define MAX_PATH_LENGTH 50

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position start;
    Position end;
    int obstacles;
} Room;

int main() {
    srand(time(NULL));

    // Initialize the rooms and obstacles
    Room rooms[MAX_ROOMS];
    int obstacles[MAX_OBSTACLES];
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].start.x = rand() % MAX_PATH_LENGTH;
        rooms[i].start.y = rand() % MAX_PATH_LENGTH;
        rooms[i].end.x = rand() % MAX_PATH_LENGTH;
        rooms[i].end.y = rand() % MAX_PATH_LENGTH;
        rooms[i].obstacles = rand() % MAX_OBSTACLES;
        for (int j = 0; j < rooms[i].obstacles; j++) {
            obstacles[j] = rand() % MAX_PATH_LENGTH;
        }
    }

    // Initialize the player's position
    Position player;
    player.x = rooms[0].start.x;
    player.y = rooms[0].start.y;

    // Print the initial position of the player
    printf("You are in room %d at position (%d, %d).\n", 0, player.x, player.y);

    // Loop until the player reaches the end of the path
    while (player.x != rooms[MAX_ROOMS - 1].end.x && player.y != rooms[MAX_ROOMS - 1].end.y) {
        // Generate a random direction to move
        int direction = rand() % 4;

        // Check if the player can move in that direction
        if (direction == 0 && player.x > 0) {
            player.x--;
        } else if (direction == 1 && player.x < MAX_PATH_LENGTH - 1) {
            player.x++;
        } else if (direction == 2 && player.y > 0) {
            player.y--;
        } else if (direction == 3 && player.y < MAX_PATH_LENGTH - 1) {
            player.y++;
        }

        // Check if the player has reached a room
        for (int i = 0; i < MAX_ROOMS; i++) {
            if (player.x == rooms[i].start.x && player.y == rooms[i].start.y) {
                // Print the room number and position
                printf("You are in room %d at position (%d, %d).\n", i, player.x, player.y);

                // Check if the room has obstacles
                if (rooms[i].obstacles > 0) {
                    // Print the obstacles
                    printf("Obstacles: ");
                    for (int j = 0; j < rooms[i].obstacles; j++) {
                        printf("%d ", obstacles[j]);
                    }
                    printf("\n");
                }

                // Check if the player has found all the hidden rooms
                if (i == MAX_ROOMS - 1) {
                    printf("You have found all the hidden rooms!\n");
                    break;
                }

                // Update the player's position to the end of the room
                player.x = rooms[i].end.x;
                player.y = rooms[i].end.y;
                break;
            }
        }
    }

    return 0;
}