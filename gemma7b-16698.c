//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GHOULS 5
#define MAX_ITEMS 10

typedef struct Ghost {
    char name[20];
    int room_num;
    int behavior;
    int chance_of_appearing;
} Ghost;

typedef struct Item {
    char name[20];
    int location;
    int value;
} Item;

Ghost ghosts[MAX_GHOULS] = {
    {"Mr. Jones", 1, 3, 20},
    {"Mrs. Smith", 2, 2, 15},
    {"Mr. Brown", 3, 1, 10},
    {"Ms. Johnson", 4, 2, 12},
    {"Mr. Gray", 5, 3, 18}
};

Item items[MAX_ITEMS] = {
    {"Gold Coin", 1, 100},
    {"Silver Coin", 2, 50},
    {"Bronze Coin", 3, 25},
    {"Ruby", 4, 200},
    {"Emerald", 5, 150},
    {"Diamond", 1, 500},
    {"Pearl", 2, 250},
    {"Sapphire", 3, 125},
    {"Topaz", 4, 100},
    {"Opal", 5, 75}
};

int main() {
    srand(time(NULL));

    // Choose a random ghost and item
    int ghost_num = rand() % MAX_GHOULS;
    int item_num = rand() % MAX_ITEMS;

    // Create a haunted house
    int house_num = rand() % 5 + 1;

    // Display the haunted house
    printf("You have entered the haunted house of %s.\n", ghosts[ghost_num].name);
    printf("The house is in room %d.\n", ghosts[ghost_num].room_num);

    // Check if the ghost is present
    if (rand() % ghosts[ghost_num].chance_of_appearing == 0) {
        printf("The ghost is present!\n");
    }

    // Display the item
    printf("The item is: %s\n", items[item_num].name);
    printf("The item is worth %d.\n", items[item_num].value);

    return 0;
}