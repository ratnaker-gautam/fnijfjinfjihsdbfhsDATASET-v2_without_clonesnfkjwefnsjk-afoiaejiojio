//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int isCollected;
} Item;

typedef struct {
    char name[MAX_NAME_LEN];
    int health;
} Creature;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Inventory;

void initializeInventory(Inventory *inventory) {
    strcpy(inventory->items[0].name, "Magic Stone");
    strcpy(inventory->items[1].name, "Healing Potion");
    inventory->itemCount = 0;
}

void initializeCreature(Creature *creature) {
    strcpy(creature->name, "Enchanted Fox");
    creature->health = 100;
}

void displayInventory(Inventory *inventory) {
    printf("Your inventory:\n");
    for (int i = 0; i < inventory->itemCount; i++) {
        printf("- %s\n", inventory->items[i].name);
    }
    if (inventory->itemCount == 0) {
        printf("Your inventory is empty.\n");
    }
}

void collectItem(Inventory *inventory, char *itemName) {
    if (inventory->itemCount < MAX_ITEMS) {
        strcpy(inventory->items[inventory->itemCount].name, itemName);
        inventory->itemCount++;
        printf("You have collected a %s!\n", itemName);
    } else {
        printf("Your inventory is full. You cannot collect more items.\n");
    }
}

void encounterCreature(Creature *creature, Inventory *inventory) {
    printf("You encounter a %s!\n", creature->name);

    char choice[10];
    printf("Do you want to (1) Fight, (2) Flee, or (3) Talk? ");
    scanf("%s", choice);

    if (strcmp(choice, "1") == 0) {
        printf("You bravely decide to fight!\n");
        creature->health -= 50;
        printf("You dealt 50 damage. The %s has %d health left.\n", creature->name, creature->health);

        if (creature->health <= 0) {
            printf("You defeated the %s!\n", creature->name);
            collectItem(inventory, "Enchanted Fur");
        } else {
            printf("The %s retaliates!\n", creature->name);
        }
    } else if (strcmp(choice, "2") == 0) {
        printf("You quickly flee from the %s!\n", creature->name);
    } else if (strcmp(choice, "3") == 0) {
        printf("You try to talk to the %s...\n", creature->name);
        printf("The %s seems surprised and offers you a Healing Potion!\n", creature->name);
        collectItem(inventory, "Healing Potion");
    } else {
        printf("Invalid choice.\n");
    }
}

void startAdventure() {
    Inventory inventory;
    Creature creature;
    
    initializeInventory(&inventory);
    initializeCreature(&creature);

    printf("Welcome to the Mystic Forest Adventure!\n");
    printf("You are standing at the edge of a dark and mysterious forest.\n");

    char choice[10];
    while (1) {
        printf("Do you want to (1) Explore the forest, (2) Check your inventory, or (3) Exit? ");
        scanf("%s", choice);

        if (strcmp(choice, "1") == 0) {
            encounterCreature(&creature, &inventory);
        } else if (strcmp(choice, "2") == 0) {
            displayInventory(&inventory);
        } else if (strcmp(choice, "3") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }
}

int main() {
    startAdventure();
    return 0;
}