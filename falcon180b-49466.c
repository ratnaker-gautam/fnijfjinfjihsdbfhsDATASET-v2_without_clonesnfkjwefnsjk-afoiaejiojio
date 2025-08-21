//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure for the haunted house
struct hauntedHouse {
    int numRooms;
    int numDoors;
    int numWindows;
    int numGhosts;
};

// Function to generate a random haunted house
struct hauntedHouse generateHouse() {
    struct hauntedHouse house;

    // Randomly choose the number of rooms
    house.numRooms = rand() % 10 + 1;

    // Randomly choose the number of doors
    house.numDoors = rand() % (house.numRooms * 2) + 1;

    // Randomly choose the number of windows
    house.numWindows = rand() % (house.numRooms * 3) + 1;

    // Randomly choose the number of ghosts
    house.numGhosts = rand() % (house.numRooms * 2) + 1;

    return house;
}

// Function to print the haunted house details
void printHouse(struct hauntedHouse house) {
    printf("Haunted House Details:\n");
    printf("Number of Rooms: %d\n", house.numRooms);
    printf("Number of Doors: %d\n", house.numDoors);
    printf("Number of Windows: %d\n", house.numWindows);
    printf("Number of Ghosts: %d\n", house.numGhosts);
}

// Function to simulate a haunted house
void hauntedHouseSimulator(struct hauntedHouse house) {
    // Initialize the random seed
    srand(time(NULL));

    // Simulate the haunted house
    printf("You enter the haunted house...\n");
    for (int i = 1; i <= house.numRooms; i++) {
        int numDoors = rand() % house.numDoors + 1;
        int numWindows = rand() % house.numWindows + 1;
        int numGhosts = rand() % house.numGhosts + 1;

        printf("You enter Room %d.\n", i);
        printf("There are %d doors and %d windows in this room.\n", numDoors, numWindows);
        if (numGhosts > 0) {
            printf("You see %d ghost%s in this room.\n", numGhosts, numGhosts > 1? "s" : "");
        }
    }
}

int main() {
    struct hauntedHouse house = generateHouse();
    printHouse(house);
    hauntedHouseSimulator(house);

    return 0;
}