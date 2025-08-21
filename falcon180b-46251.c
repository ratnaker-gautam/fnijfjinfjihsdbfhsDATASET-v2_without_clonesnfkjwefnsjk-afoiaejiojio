//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: funny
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
    int health;
    int attack;
} Ghost;

void init_items() {
    Item items[NUM_ITEMS] = {{"Candy", 10}, {"Potion", 20}, {"Gold", 50}, {"Sword", 75}, {"Shield", 100}};
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("Initializing item %d: %s (%d)\n", i, items[i].name, items[i].value);
    }
}

void init_ghosts() {
    Ghost ghosts[NUM_GHOSTS] = {{"Casper", 50, 10}, {"Boo", 75, 20}, {"Moaning Myrtle", 100, 30}};
    for (int i = 0; i < NUM_GHOSTS; i++) {
        printf("Initializing ghost %d: %s (%d health, %d attack)\n", i, ghosts[i].name, ghosts[i].health, ghosts[i].attack);
    }
}

void generate_rooms() {
    printf("Generating %d rooms...\n", NUM_ROOMS);
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d: ", i);
        if (rand() % 2 == 0) {
            printf("Empty\n");
        } else {
            printf("Contains a %s\n", (rand() % NUM_ITEMS)? "ghost" : "item");
        }
    }
}

int main() {
    srand(time(NULL));
    init_items();
    init_ghosts();
    generate_rooms();

    return 0;
}