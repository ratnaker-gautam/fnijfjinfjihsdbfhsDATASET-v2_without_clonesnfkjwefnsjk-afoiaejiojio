//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

typedef struct Location {
    int x;
    int y;
} Location;

Location currentLocation;
Location destinationLocation;

void initializeMap() {
    // Allocates memory for the map
    currentLocation.x = rand() % MAP_WIDTH;
    currentLocation.y = rand() % MAP_HEIGHT;
    destinationLocation.x = rand() % MAP_WIDTH;
    destinationLocation.y = rand() % MAP_HEIGHT;
}

void displayMap() {
    // Prints the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == currentLocation.x && y == currentLocation.y) {
                printf("X ");
            } else if (x == destinationLocation.x && y == destinationLocation.y) {
                printf("D ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    initializeMap();
    displayMap();

    // Simulates navigation by moving the current location towards the destination
    for (int i = 0; currentLocation.x != destinationLocation.x || currentLocation.y != destinationLocation.y; i++) {
        int dx = destinationLocation.x - currentLocation.x;
        int dy = destinationLocation.y - currentLocation.y;

        // Move in the direction of the destination
        if (dx > 0) {
            currentLocation.x++;
        } else if (dx < 0) {
            currentLocation.x--;
        }

        if (dy > 0) {
            currentLocation.y++;
        } else if (dy < 0) {
            currentLocation.y--;
        }

        displayMap();
    }

    // Displays the final location
    printf("Congratulations! You have reached your destination!\n");

    return 0;
}