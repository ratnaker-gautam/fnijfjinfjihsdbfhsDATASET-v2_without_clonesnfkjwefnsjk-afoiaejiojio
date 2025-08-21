//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10
#define TRAPS 5
#define TREASURES 3

typedef struct {
    int x, y;
} Room;

Room hauntedHouse[ROOMS];

void initializeHauntedHouse() {
    int i;
    for (i = 0; i < ROOMS; i++) {
        hauntedHouse[i].x = rand() % 10;
        hauntedHouse[i].y = rand() % 10;
    }
}

void printHauntedHouse() {
    int i;
    for (i = 0; i < ROOMS; i++) {
        printf("Room %d: (%d, %d)\n", i + 1, hauntedHouse[i].x, hauntedHouse[i].y);
    }
}

void addTraps() {
    int i;
    for (i = 0; i < TRAPS; i++) {
        int roomIndex = rand() % ROOMS;
        hauntedHouse[roomIndex].x = -1;
        hauntedHouse[roomIndex].y = -1;
    }
}

void addTreasures() {
    int i;
    for (i = 0; i < TREASURES; i++) {
        int roomIndex = rand() % ROOMS;
        hauntedHouse[roomIndex].x = -2;
        hauntedHouse[roomIndex].y = -2;
    }
}

int main() {
    srand(time(NULL));
    initializeHauntedHouse();
    addTraps();
    addTreasures();
    printHauntedHouse();
    return 0;
}