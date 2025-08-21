//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
#define MAX_ROOMS 10
#define MAX_DOORS 5
#define MAX_CREATURES 5

int numRooms, numDoors, numCreatures;
int roomMap[MAX_ROOMS][MAX_ROOMS];
int doorMap[MAX_ROOMS][MAX_DOORS];
int creatureMap[MAX_ROOMS][MAX_CREATURES];
char *roomNames[MAX_ROOMS] = {
    "Foyer",
    "Living Room",
    "Dining Room",
    "Kitchen",
    "Master Bedroom",
    "Guest Bedroom",
    "Bathroom",
    "Library",
    "Secret Room",
    "Basement"
};
char *doorNames[MAX_DOORS] = {
    "Front Door",
    "Back Door",
    "Side Door",
    "Secret Passage",
    "Staircase"
};
char *creatureNames[MAX_CREATURES] = {
    "Ghost",
    "Zombie",
    "Vampire",
    "Werewolf",
    "Mummy"
};

// Function prototypes
void generateMap();
void printMap();
void placeCreatures();
void moveCreature(int room, int creature);

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate the map
    generateMap();

    // Print the map
    printMap();

    // Place the creatures
    placeCreatures();

    // Move the creatures
    while (1) {
        for (int i = 0; i < numCreatures; i++) {
            moveCreature(rand() % numRooms, i);
        }
    }

    return 0;
}

// Function to generate the map
void generateMap() {
    // Set the number of rooms, doors, and creatures
    numRooms = rand() % (MAX_ROOMS - 1) + 2;
    numDoors = rand() % (MAX_DOORS - 1) + 2;
    numCreatures = rand() % (MAX_CREATURES - 1) + 2;

    // Create the room map
    for (int i = 0; i < numRooms; i++) {
        for (int j = 0; j < numRooms; j++) {
            if (i == j) {
                roomMap[i][j] = 0;
            } else {
                roomMap[i][j] = rand() % 2;
            }
        }
    }

    // Create the door map
    for (int i = 0; i < numRooms; i++) {
        for (int j = 0; j < numDoors; j++) {
            if (rand() % 2) {
                doorMap[i][j] = 1;
            } else {
                doorMap[i][j] = 0;
            }
        }
    }

    // Create the creature map
    for (int i = 0; i < numRooms; i++) {
        for (int j = 0; j < numCreatures; j++) {
            if (rand() % 2) {
                creatureMap[i][j] = 1;
            } else {
                creatureMap[i][j] = 0;
            }
        }
    }
}

// Function to print the map
void printMap() {
    // Print the room names
    printf("Rooms:\n");
    for (int i = 0; i < numRooms; i++) {
        printf("%d: %s\n", i, roomNames[i]);
    }

    // Print the door map
    printf("Doors:\n");
    for (int i = 0; i < numRooms; i++) {
        for (int j = 0; j < numDoors; j++) {
            if (doorMap[i][j]) {
                printf("%d-%d: %s\n", i, j, doorNames[j]);
            }
        }
    }

    // Print the creature map
    printf("Creatures:\n");
    for (int i = 0; i < numRooms; i++) {
        for (int j = 0; j < numCreatures; j++) {
            if (creatureMap[i][j]) {
                printf("%d-%d: %s\n", i, j, creatureNames[j]);
            }
        }
    }
}

// Function to place the creatures
void placeCreatures() {
    for (int i = 0; i < numCreatures; i++) {
        int room = rand() % numRooms;
        creatureMap[room][i] = 1;
    }
}

// Function to move a creature
void moveCreature(int room, int creature) {
    // Get the current room of the creature
    int currentRoom = creatureMap[creature][0];

    // Check if the creature can move to the new room
    if (roomMap[currentRoom][room]) {
        // Move the creature to the new room
        creatureMap[currentRoom][creature] = 0;
        creatureMap[room][creature] = 1;
    }
}