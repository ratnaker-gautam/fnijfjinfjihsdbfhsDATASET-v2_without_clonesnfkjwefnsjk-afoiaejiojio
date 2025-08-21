//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_ITEMS 5
#define NUM_GHOSTS 3

typedef struct {
    char name[50];
    int value;
} Item;

typedef struct {
    char name[50];
    int speed;
} Ghost;

void initItems() {
    Item items[NUM_ITEMS];
    for (int i = 0; i < NUM_ITEMS; i++) {
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].value = rand() % 100;
    }
}

void initGhosts() {
    Ghost ghosts[NUM_GHOSTS];
    for (int i = 0; i < NUM_GHOSTS; i++) {
        sprintf(ghosts[i].name, "Ghost %d", i + 1);
        ghosts[i].speed = rand() % 10 + 1;
    }
}

void initRooms() {
    int numItems = rand() % NUM_ITEMS + 1;
    int numGhosts = rand() % NUM_GHOSTS + 1;
    printf("You are in room 1. There are %d items and %d ghosts.\n", numItems, numGhosts);
    Item items[NUM_ITEMS];
    Ghost ghosts[NUM_GHOSTS];
    initItems();
    initGhosts();
    for (int i = 0; i < numItems; i++) {
        printf("You found %s. Its value is %d.\n", items[i].name, items[i].value);
    }
    for (int i = 0; i < numGhosts; i++) {
        printf("You encountered %s. It moves at a speed of %d.\n", ghosts[i].name, ghosts[i].speed);
    }
}

int main() {
    srand(time(NULL));
    initRooms();
    return 0;
}