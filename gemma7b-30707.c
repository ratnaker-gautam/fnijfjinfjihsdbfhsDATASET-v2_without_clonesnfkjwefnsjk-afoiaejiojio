//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 100

typedef struct Location {
    int x;
    int y;
} Location;

Location currentLocation;
Location destinationLocation;

void initializeMap() {
    // Allocate memory for the map
    currentLocation.x = destinationLocation.x = rand() % MAP_WIDTH;
    currentLocation.y = destinationLocation.y = rand() % MAP_HEIGHT;
}

void printMap() {
    // Draw the map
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

void moveCar() {
    // Calculate the direction of travel
    int dx = destinationLocation.x - currentLocation.x;
    int dy = destinationLocation.y - currentLocation.y;

    // Move the car in that direction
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
}

int main() {
    // Initialize the map
    initializeMap();

    // Print the map
    printMap();

    // Move the car
    moveCar();

    // Print the map again
    printMap();

    return 0;
}