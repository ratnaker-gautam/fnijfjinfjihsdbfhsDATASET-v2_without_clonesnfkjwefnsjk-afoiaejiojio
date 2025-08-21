//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10

typedef struct {
    char name[50];
    int numItems;
    int numEnemies;
    int numTraps;
} Room;

int randInt(int min, int max) {
    return min + (rand() % (max - min + 1));
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    int numRooms = MAX_ROOMS;

    for (int i = 0; i < numRooms; i++) {
        strcpy(rooms[i].name, "Room ");
        sprintf(rooms[i].name + strlen(rooms[i].name), "%d", i + 1);
        sprintf(rooms[i].name + strlen(rooms[i].name), ": ");

        rooms[i].numItems = randInt(1, 5);
        rooms[i].numEnemies = randInt(1, 3);
        rooms[i].numTraps = randInt(1, 3);
    }

    int numPlayers = randInt(1, 5);

    int numSteps = randInt(100, 200);

    printf("Welcome to the Haunted House Simulator!\n\n");
    printf("Number of rooms: %d\n", numRooms);
    printf("Number of players: %d\n", numPlayers);
    printf("Number of steps: %d\n\n", numSteps);

    for (int i = 0; i < numSteps; i++) {
        int currentRoom = randInt(0, numRooms - 1);
        int currentItem = randInt(0, rooms[currentRoom].numItems - 1);
        int currentEnemy = randInt(0, rooms[currentRoom].numEnemies - 1);
        int currentTrap = randInt(0, rooms[currentRoom].numTraps - 1);

        if (currentItem == 0) {
            printf("You found a %s in Room %d!\n", rooms[currentRoom].name, currentRoom);
        } else if (currentEnemy == 0) {
            printf("You encountered an enemy in Room %d!\n", currentRoom);
        } else if (currentTrap == 0) {
            printf("You triggered a trap in Room %d!\n", currentRoom);
        }
    }

    return 0;
}