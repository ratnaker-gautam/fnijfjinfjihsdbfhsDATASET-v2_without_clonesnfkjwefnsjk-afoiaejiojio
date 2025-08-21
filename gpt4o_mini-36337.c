//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10

typedef struct {
    int roomNumber;
    int spookyFactor; // 1 to 10
    char description[100];
} Room;

void initializeRooms(Room rooms[]) {
    for (int i = 0; i < ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].spookyFactor = rand() % 10 + 1; // Random spooky factor between 1 and 10
        snprintf(rooms[i].description, sizeof(rooms[i].description), "This is room number %d with a spooky factor of %d.", rooms[i].roomNumber, rooms[i].spookyFactor);
    }
}

void displayRoom(Room room) {
    printf("You enter %s\n", room.description);
    printf("Spooky factor: %d\n", room.spookyFactor);
}

void simulateHaunt(Room rooms[]) {
    int totalSpookiness = 0;
    int maxSpookyFactor = 0;
    int minSpookyFactor = 10; // Min spooky factor initialized to the highest possible
    
    for (int i = 0; i < ROOMS; i++) {
        totalSpookiness += rooms[i].spookyFactor;
        if (rooms[i].spookyFactor > maxSpookyFactor) {
            maxSpookyFactor = rooms[i].spookyFactor;
        }
        if (rooms[i].spookyFactor < minSpookyFactor) {
            minSpookyFactor = rooms[i].spookyFactor;
        }
    }
    
    printf("\n--- Haunted House Simulation Summary ---\n");
    printf("Total Spookiness: %d\n", totalSpookiness);
    printf("Average Spooky Factor: %.2f\n", totalSpookiness / (float) ROOMS);
    printf("Max Spooky Factor: %d\n", maxSpookyFactor);
    printf("Min Spooky Factor: %d\n", minSpookyFactor);
}

int main() {
    srand(time(NULL));
    Room rooms[ROOMS];
    
    initializeRooms(rooms);
    
    for (int i = 0; i < ROOMS; i++) {
        displayRoom(rooms[i]);
        printf("\n");
    }
    
    simulateHaunt(rooms);
    
    return 0;
}