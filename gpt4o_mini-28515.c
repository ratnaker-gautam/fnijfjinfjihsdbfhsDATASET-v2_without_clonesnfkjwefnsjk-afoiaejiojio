//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5

typedef struct {
    char name[50];
    char description[200];
} Room;

typedef struct {
    char name[50];
    char effect[200];
} Item;

Room house[MAX_ROOMS];
Item items[MAX_ITEMS];
int currentRoom = 0;
int inventory[MAX_ITEMS];
int item_count = 0;

void initializeHouse() {
    strcpy(house[0].name, "Entrance");
    strcpy(house[0].description, "You stand at the entrance of a dark, eerie mansion. The air is thick with a sense of foreboding.");

    strcpy(house[1].name, "Living Room");
    strcpy(house[1].description, "You enter a dusty living room filled with cobwebs. A faint cry echoes as shadows flicker across the walls.");

    strcpy(house[2].name, "Kitchen");
    strcpy(house[2].description, "You find yourself in a cold, clattering kitchen. Dishes are stacked high, and a ghostly fog clings to your ankles.");

    strcpy(house[3].name, "Basement");
    strcpy(house[3].description, "Descending into the basement, an ancient spirit moans. It seems like the walls are closing in around you.");

    strcpy(house[4].name, "Cemetery");
    strcpy(house[4].description, "Before you lies a graveyard littered with old tombstones. You feel a chilling breeze whispering secrets...");

    // Initialize items
    strcpy(items[0].name, "Ancient Key");
    strcpy(items[0].effect, "It might just be the key to escape the haunted house!");

    strcpy(items[1].name, "Ghostly Candle");
    strcpy(items[1].effect, "This candle burns with an eerie light, illuminating the way forward.");

    strcpy(items[2].name, "Potion of Courage");
    strcpy(items[2].effect, "A strange concoction that gives you the courage to face your fears.");

    // Initialize inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory[i] = 0;
    }
}

void showRoom() {
    printf("\n=== You are in the %s ===\n", house[currentRoom].name);
    printf("%s\n", house[currentRoom].description);
}

void showInventory() {
    printf("\nYour Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i]) {
            printf("- %s\n", items[i].name);
        }
    }
}

void getRandomEvent() {
    int event = rand() % 3;
    switch(event) {
        case 0:
            printf("A ghost appears! You quiver in fear.\n");
            break;
        case 1:
            printf("You hear a spine-chilling laugh echoing through the room!\n");
            break;
        case 2:
            printf("A sudden cold breeze rushes past, making the hairs on your neck stand!\n");
            break;
        default:
            break;
    }
}

void pickItem() {
    if (item_count < MAX_ITEMS) {
        int randItem = rand() % 3;
        if(inventory[randItem] == 0) {
            inventory[randItem] = 1;
            printf("You found a %s! %s\n", items[randItem].name, items[randItem].effect);
        } else {
            printf("No items to pick here.\n");
        }
    } else {
        printf("Your inventory is full!\n");
    }
}

void moveRoom(char direction) {
    if (direction == 'n' || direction == 'N') {
        if (currentRoom < MAX_ROOMS - 1) {
            currentRoom++;
            getRandomEvent();
            pickItem();
        } else {
            printf("You cannot move further! You have reached the end of the house.\n");
        }
    } else if (direction == 's' || direction == 'S') {
        if (currentRoom > 0) {
            currentRoom--;
            getRandomEvent();
            pickItem();
        } else {
            printf("You cannot go back! You are at the entrance.\n");
        }
    } else {
        printf("Invalid direction! Please use 'n' to move north or 's' to move south.\n");
    }
}

int main() {
    srand(time(NULL));
    initializeHouse();
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Prepare yourself for a terrifying adventure!\n");

    while (1) {
        showRoom();
        showInventory();
        printf("Choose your action (n to move north, s to move south, q to quit): ");
        char action;
        scanf(" %c", &action);
        if (action == 'q' || action == 'Q') {
            printf("Thank you for playing! You escaped the haunted house!\n");
            break;
        } else {
            moveRoom(action);
        }
    }

    return 0;
}