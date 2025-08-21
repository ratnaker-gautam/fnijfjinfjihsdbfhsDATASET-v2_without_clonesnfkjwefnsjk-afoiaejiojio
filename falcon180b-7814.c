//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: mathematical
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
    int health;
    int speed;
} Ghost;

void initItems() {
    Item items[NUM_ITEMS] = {{"Gold Coin", 10}, {"Silver Coin", 5}, {"Bronze Coin", 1}, {"Gemstone", 15}, {"Antique Vase", 20}};
    int i;
    for (i = 0; i < NUM_ITEMS; i++) {
        printf("Item %d: %s (%d)\n", i+1, items[i].name, items[i].value);
    }
}

void initGhosts() {
    Ghost ghosts[NUM_GHOSTS] = {{"Casper", 10, 2}, {"Boo", 15, 3}, {"Wraith", 20, 4}};
    int i;
    for (i = 0; i < NUM_GHOSTS; i++) {
        printf("Ghost %d: %s (%d health, %d speed)\n", i+1, ghosts[i].name, ghosts[i].health, ghosts[i].speed);
    }
}

void initRooms() {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d contains:\n", i+1);
        initItems();
        initGhosts();
    }
}

int main() {
    srand(time(NULL));

    initRooms();

    return 0;
}