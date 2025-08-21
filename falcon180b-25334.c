//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of rooms in the house
#define MAX_ROOMS 10

// Define the structure of a room
typedef struct {
    char name[50];
    int isHaunted;
} Room;

// Define the structure of the house
typedef struct {
    Room rooms[MAX_ROOMS];
    int numRooms;
} House;

// Function to initialize the house with random haunted rooms
void initHouse(House *house) {
    srand(time(NULL));
    house->numRooms = rand() % MAX_ROOMS + 1;

    for (int i = 0; i < house->numRooms; i++) {
        house->rooms[i].isHaunted = rand() % 2;
        if (house->rooms[i].isHaunted) {
            sprintf(house->rooms[i].name, "Haunted Room %d", i + 1);
        } else {
            sprintf(house->rooms[i].name, "Normal Room %d", i + 1);
        }
    }
}

// Function to display the current state of the house
void displayHouse(House *house) {
    printf("The house has %d rooms:\n", house->numRooms);

    for (int i = 0; i < house->numRooms; i++) {
        printf("%s - %s\n", house->rooms[i].name, house->rooms[i].isHaunted? "haunted" : "not haunted");
    }
}

// Function to simulate a night in the house
void simulateNight(House *house) {
    for (int i = 0; i < house->numRooms; i++) {
        if (house->rooms[i].isHaunted) {
            printf("Something strange happened in %s during the night...\n", house->rooms[i].name);
        }
    }
}

int main() {
    House house;
    initHouse(&house);
    displayHouse(&house);
    simulateNight(&house);

    return 0;
}