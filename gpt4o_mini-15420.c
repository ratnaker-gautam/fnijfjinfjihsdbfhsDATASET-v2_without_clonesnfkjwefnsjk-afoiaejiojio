//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define MAX_ITEMS 5

typedef struct {
    char name[MAX_LEN];
    int value;
} Item;

typedef struct {
    char description[MAX_LEN];
    Item items[MAX_ITEMS];
    int itemCount;
} Location;

Location forest, cave, castle;
char playerName[MAX_LEN];
int health = 100;
int treasuresFound = 0;

void initializeLocations() {
    // Initialize forest
    strcpy(forest.description, "You are in a dark and mysterious forest. Paths lead north and south.");
    strcpy(forest.items[0].name, "Mysterious Amulet");
    forest.items[0].value = 50;
    forest.itemCount = 1;

    // Initialize cave
    strcpy(cave.description, "You have entered a damp cave. There's a faint light to the east.");
    strcpy(cave.items[0].name, "Shiny Gem");
    cave.items[0].value = 100;
    cave.itemCount = 1;

    // Initialize castle
    strcpy(castle.description, "You've reached an ancient castle. The treasure is here!");
    castle.itemCount = 0; // No items
}

void printGameStatus() {
    printf("Health: %d | Treasures Found: %d\n", health, treasuresFound);
}

void exploreForest() {
    printf("You are exploring the forest.\n");
    printf("%s\n", forest.description);
    
    if (forest.itemCount > 0) {
        printf("You found an item: %s (Value: %d)\n", forest.items[0].name, forest.items[0].value);
        treasuresFound += forest.items[0].value;
        forest.itemCount = 0; // Item is taken
    }
    
    char choice;
    printf("Do you want to go (n)orth to the Cave or (s)outh back? ");
    scanf(" %c", &choice);
    
    if (choice == 'n') {
        exploreCave();
    } else {
        printf("You returned south to the starting point.\n");
    }
}

void exploreCave() {
    printf("You are exploring the cave.\n");
    printf("%s\n", cave.description);

    if (cave.itemCount > 0) {
        printf("You found an item: %s (Value: %d)\n", cave.items[0].name, cave.items[0].value);
        treasuresFound += cave.items[0].value;
        cave.itemCount = 0; // Item is taken
    }
    
    char choice;
    printf("Do you want to go (e)ast to the Castle or (w)est back? ");
    scanf(" %c", &choice);
    
    if (choice == 'e') {
        exploreCastle();
    } else {
        exploreForest();
    }
}

void exploreCastle() {
    printf("You are in the castle.\n");
    printf("%s\n", castle.description);
    
    treasuresFound += 200; // You find the main treasure
    printf("Congratulations! You've found the treasure worth 200 points.\n");
    
    char choice;
    printf("Do you want to (r)eturn to the cave or (e)xit the game? ");
    scanf(" %c", &choice);
    
    if (choice == 'r') {
        exploreCave();
    } else {
        printf("Thank you for playing, %s! You found a total of %d treasures.\n", playerName, treasuresFound);
        exit(0);
    }
}

int main() {
    printf("Welcome to the Mysterious Forest Adventure!\n");
    printf("Enter your name: ");
    scanf("%s", playerName);
    
    initializeLocations();
    
    while (health > 0) {
        printGameStatus();
        exploreForest();
    }
    
    printf("Game Over! You have succumbed to your wounds.\n");
    return 0;
}