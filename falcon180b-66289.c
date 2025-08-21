//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Donald Knuth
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
    Item items[NUM_ITEMS] = {
        {"Copper Coin", 1},
        {"Silver Coin", 5},
        {"Gold Coin", 10},
        {"Ruby", 20},
        {"Diamond", 50}
    };
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_ROOMS; i++) {
        int j;
        int num_items = rand() % 3 + 1;
        printf("Room %d contains:\n", i + 1);
        for (j = 0; j < num_items; j++) {
            int k;
            int item_index = rand() % NUM_ITEMS;
            printf("- %s (%d)\n", items[item_index].name, items[item_index].value);
        }
    }
}

void init_ghosts() {
    Ghost ghosts[NUM_GHOSTS] = {
        {"Weak Ghost", 10, 2},
        {"Medium Ghost", 20, 5},
        {"Strong Ghost", 30, 10}
    };
    int i;
    printf("You encounter a ghost!\n");
    for (i = 0; i < NUM_GHOSTS; i++) {
        printf("- %s (Health: %d, Attack: %d)\n", ghosts[i].name, ghosts[i].health, ghosts[i].attack);
    }
}

int main() {
    init_items();
    init_ghosts();
    return 0;
}