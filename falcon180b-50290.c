//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_ITEMS 5
#define NUM_GHOSTS 3

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    char name[20];
    int room;
} Ghost;

Item items[NUM_ITEMS];
Ghost ghosts[NUM_GHOSTS];
int rooms[NUM_ROOMS];

void initItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].value = 0;
    }
}

void initGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
    }
}

void initRooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i] = -1;
    }
}

void generateItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        sprintf(items[i].name, "Item %d", i+1);
        items[i].value = rand() % 100;
    }
}

void generateGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        sprintf(ghosts[i].name, "Ghost %d", i+1);
        ghosts[i].room = rand() % NUM_ROOMS;
    }
}

void generateRooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i] = rand() % NUM_ROOMS;
    }
}

void printItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("%s (%d)\n", items[i].name, items[i].value);
    }
}

void printGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        printf("%s (Room %d)\n", ghosts[i].name, ghosts[i].room);
    }
}

void printRooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d\n", i+1);
    }
}

int main() {
    srand(time(NULL));

    initItems();
    initGhosts();
    initRooms();

    generateItems();
    generateGhosts();
    generateRooms();

    printItems();
    printGhosts();
    printRooms();

    return 0;
}