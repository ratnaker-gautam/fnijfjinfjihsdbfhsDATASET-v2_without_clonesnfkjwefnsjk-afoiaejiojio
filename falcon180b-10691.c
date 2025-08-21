//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 10
#define MAX_GHOSTS 20
#define MAX_OBJECTS 50

typedef struct {
    int x, y;
} Vector2D;

typedef struct {
    char name[50];
    Vector2D position;
    int isOccupied;
} Room;

typedef struct {
    char name[50];
    Vector2D position;
    int isVisible;
} Object;

typedef struct {
    char name[50];
    Vector2D position;
    int isVisible;
    int isAggressive;
} Ghost;

Room rooms[ROOMS];
Object objects[MAX_OBJECTS];
Ghost ghosts[MAX_GHOSTS];

void generateHauntedHouse() {
    srand(time(NULL));

    for (int i = 0; i < ROOMS; i++) {
        rooms[i].isOccupied = 0;
        rooms[i].position.x = rand() % 100;
        rooms[i].position.y = rand() % 100;
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        objects[i].isVisible = 0;
        objects[i].position.x = rand() % 100;
        objects[i].position.y = rand() % 100;
    }

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].isVisible = 0;
        ghosts[i].position.x = rand() % 100;
        ghosts[i].position.y = rand() % 100;
        ghosts[i].isAggressive = rand() % 2;
    }
}

void printHauntedHouse() {
    for (int i = 0; i < ROOMS; i++) {
        printf("Room %d: %s\n", i + 1, rooms[i].name);
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (objects[i].isVisible) {
            printf("Object %d: %s\n", i + 1, objects[i].name);
        }
    }

    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].isVisible) {
            printf("Ghost %d: %s\n", i + 1, ghosts[i].name);
        }
    }
}

int main() {
    generateHauntedHouse();
    printHauntedHouse();

    return 0;
}