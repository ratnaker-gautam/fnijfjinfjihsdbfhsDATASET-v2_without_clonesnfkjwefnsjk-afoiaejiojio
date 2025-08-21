//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_CHARACTERS 5
#define BUFFER_SIZE 100

typedef struct {
    char name[20];
    char description[100];
} Item;

typedef struct {
    char name[20];
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Character;

void initCharacters(Character characters[]) {
    strcpy(characters[0].name, "Wise Owl");
    strcpy(characters[0].description, "An old owl who knows the secrets of the forest.");
    characters[0].itemCount = 0;

    strcpy(characters[1].name, "Sneaky Fox");
    strcpy(characters[1].description, "A cunning fox that loves to trick travelers.");
    characters[1].itemCount = 0;

    strcpy(characters[2].name, "Magical Deer");
    strcpy(characters[2].description, "A mystical deer said to grant wishes.");
    characters[2].itemCount = 0;

    strcpy(characters[3].name, "Chatty Parrot");
    strcpy(characters[3].description, "A parrot that talks too much and loves shiny things.");
    characters[3].itemCount = 0;

    strcpy(characters[4].name, "Grumpy Bear");
    strcpy(characters[4].description, "A bear that doesn't like to be disturbed.");
    characters[4].itemCount = 0;
}

void initItems(Item items[]) {
    strcpy(items[0].name, "Golden Acorn");
    strcpy(items[0].description, "A shiny acorn that glitters in the sunlight.");

    strcpy(items[1].name, "Enchanted Feather");
    strcpy(items[1].description, "A feather that shines with magic.");

    strcpy(items[2].name, "Mystic Stone");
    strcpy(items[2].description, "A stone that hums a mysterious tune.");
}

void printGameIntro() {
    printf("Welcome to the Mysterious Forest Adventure!\n");
    printf("Explore the forest, meet characters, and collect magical items.\n");
}

void exploreForest(Character characters[], Item items[]) {
    int choice;
    printf("You see the following characters in the forest:\n");

    for (int i = 0; i < MAX_CHARACTERS; i++) {
        printf("%d. %s - %s\n", i+1, characters[i].name, characters[i].description);
    }

    printf("Choose a character (1-%d) to interact with or (0) to exit: ", MAX_CHARACTERS);
    scanf("%d", &choice);

    if (choice < 1 || choice > MAX_CHARACTERS) {
        printf("Exiting the adventure! Thanks for playing!\n");
        exit(0);
    }

    Character selected = characters[choice - 1];

    printf("You approach the %s...\n", selected.name);

    // Random item interaction
    if (rand() % 2 == 0) {
        Item foundItem;
        int itemIndex = rand() % 3;
        foundItem = items[itemIndex];
        printf("You found a %s!\n", foundItem.name);
        selected.items[selected.itemCount++] = foundItem;
        printf("The %s accepts the item.\n", selected.name);
    } else {
        printf("The %s has nothing to give you right now.\n", selected.name);
    }

    printf("\n");
    exploreForest(characters, items);
}

int main() {
    srand(time(NULL));
    Character characters[MAX_CHARACTERS];
    Item items[3];
    
    initCharacters(characters);
    initItems(items);
    printGameIntro();
    exploreForest(characters, items);
    
    return 0;
}