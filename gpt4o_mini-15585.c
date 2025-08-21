//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_SIZE 10

// Define the Map and Player structures
typedef struct {
    char grid[MAP_SIZE][MAP_SIZE];
    int playerX;
    int playerY;
} Map;

typedef struct {
    char name[50];
} Player;

// Function to initialize the map with boundaries and empty spaces
void initializeMap(Map *map) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == 0 || i == MAP_SIZE - 1 || j == 0 || j == MAP_SIZE - 1) {
                map->grid[i][j] = '#'; // Boundary
            } else {
                map->grid[i][j] = '.'; // Empty space
            }
        }
    }
    map->playerX = 1;
    map->playerY = 1;
    map->grid[map->playerX][map->playerY] = 'P'; // P represents the Player
}

// Function to display the map
void displayMap(Map *map) {
    printf("\nCurrent Map:\n");
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map->grid[i][j]);
        }
        printf("\n");
    }
}

// Function to move the player in a specific direction
void movePlayer(Map *map, char direction) {
    int newX = map->playerX;
    int newY = map->playerY;

    switch (direction) {
        case 'w': // Move up
            newX--;
            break;
        case 's': // Move down
            newX++;
            break;
        case 'a': // Move left
            newY--;
            break;
        case 'd': // Move right
            newY++;
            break;
        default:
            printf("Invalid direction! Use w (up), s (down), a (left), or d (right).\n");
            return;
    }

    // Check for boundaries
    if (newX < 1 || newX >= MAP_SIZE - 1 || newY < 1 || newY >= MAP_SIZE - 1) {
        printf("You can't move outside the boundaries!\n");
    } else {
        map->grid[map->playerX][map->playerY] = '.'; // Clear previous position
        map->playerX = newX;
        map->playerY = newY;
        map->grid[map->playerX][map->playerY] = 'P'; // Set new position
    }
}

// Main function to run the GPS Navigation Simulation
int main() {
    Map map;
    Player player;

    printf("Welcome to the GPS Navigation Simulator!\n");
    printf("Enter your name: ");
    fgets(player.name, sizeof(player.name), stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline character

    initializeMap(&map);
    displayMap(&map);

    char command;
    while (1) {
        printf("%s, enter your command (w/a/s/d to move, q to quit): ", player.name);
        scanf(" %c", &command); // Read a single character

        if (command == 'q') {
            printf("Thank you for using the GPS Navigation Simulator, %s! Goodbye!\n", player.name);
            break;
        }

        movePlayer(&map, command);
        displayMap(&map);
    }

    return 0;
}