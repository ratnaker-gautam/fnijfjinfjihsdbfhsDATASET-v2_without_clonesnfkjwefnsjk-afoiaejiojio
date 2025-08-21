//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAP_SIZE 5
#define USER_SYMBOL 'U'
#define EMPTY_SYMBOL '.'
#define OBSTACLE_SYMBOL '#'
#define TARGET_SYMBOL 'T'

void displayMap(char map[MAP_SIZE][MAP_SIZE], int userX, int userY) {
    system("clear"); // Clear the terminal for a fresh display

    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == userX && j == userY) {
                printf("%c ", USER_SYMBOL);
            } else {
                printf("%c ", map[i][j]);
            }
        }
        printf("\n");
    }
}

void initializeMap(char map[MAP_SIZE][MAP_SIZE], int *targetX, int *targetY) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            map[i][j] = EMPTY_SYMBOL;
        }
    }

    // Place some obstacles
    map[1][2] = OBSTACLE_SYMBOL;
    map[2][1] = OBSTACLE_SYMBOL;
    map[3][3] = OBSTACLE_SYMBOL;

    // Place a target at a random position
    *targetX = rand() % MAP_SIZE;
    *targetY = rand() % MAP_SIZE;

    // Ensure target is placed on an empty space
    while (map[*targetX][*targetY] != EMPTY_SYMBOL) {
        *targetX = rand() % MAP_SIZE;
        *targetY = rand() % MAP_SIZE;
    }

    map[*targetX][*targetY] = TARGET_SYMBOL;
}

int main() {
    char map[MAP_SIZE][MAP_SIZE];
    int userX = 0, userY = 0; // Starting position of the user
    int targetX, targetY;
    char command[3];

    srand(time(NULL)); // Seed the random number generator
    initializeMap(map, &targetX, &targetY);
    
    while (1) {
        displayMap(map, userX, userY);

        if (userX == targetX && userY == targetY) {
            printf("Congratulations! You've reached the target!\n");
            break;
        }

        printf("Enter command (W/A/S/D to move, Q to quit): ");
        fgets(command, sizeof(command), stdin);
        
        if (command[0] == 'Q' || command[0] == 'q') {
            printf("Quitting the simulation. Goodbye!\n");
            break;
        } else if (command[0] == 'W' || command[0] == 'w') {
            if (userX > 0 && map[userX - 1][userY] != OBSTACLE_SYMBOL) {
                userX--;
            } else {
                printf("Can't move up! Obstacle or boundary encountered.\n");
            }
        } else if (command[0] == 'S' || command[0] == 's') {
            if (userX < MAP_SIZE - 1 && map[userX + 1][userY] != OBSTACLE_SYMBOL) {
                userX++;
            } else {
                printf("Can't move down! Obstacle or boundary encountered.\n");
            }
        } else if (command[0] == 'A' || command[0] == 'a') {
            if (userY > 0 && map[userX][userY - 1] != OBSTACLE_SYMBOL) {
                userY--;
            } else {
                printf("Can't move left! Obstacle or boundary encountered.\n");
            }
        } else if (command[0] == 'D' || command[0] == 'd') {
            if (userY < MAP_SIZE - 1 && map[userX][userY + 1] != OBSTACLE_SYMBOL) {
                userY++;
            } else {
                printf("Can't move right! Obstacle or boundary encountered.\n");
            }
        } else {
            printf("Invalid command! Please use W/A/S/D or Q.\n");
        }

        usleep(500000); // Pause for half a second for clarity
    }

    return 0;
}