//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 3
#define MAX_MONSTERS 3

typedef struct {
    char name[20];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[20];
    int damage;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    Monster monsters[MAX_MONSTERS];
} Room;

Room rooms[MAX_ROOMS];
int currentRoom;
int playerHealth = 100;
Item playerItems[MAX_ITEMS];
int numItems = 0;

void initializeRooms() {
    strcpy(rooms[0].description, "You are at the entrance of the Mystic Maze.");
    strcpy(rooms[1].description, "You have entered a dark chamber, where shadows lurk.");
    strcpy(rooms[2].description, "You find yourself at a crossroad, each path weaving deeper into the maze.");
    strcpy(rooms[3].description, "A beautiful garden lies here, but it's guarded by a fierce monster.");
    
    strcpy(rooms[0].items[0].name, "Magic Potion");
    rooms[0].items[0].damage = 20;

    strcpy(rooms[1].monsters[0].name, "Shadow Beast");
    rooms[1].monsters[0].health = 50;
    rooms[1].monsters[0].attack = 10;

    strcpy(rooms[2].items[0].name, "Ancient Sword");
    rooms[2].items[0].damage = 15;

    strcpy(rooms[3].monsters[0].name, "Garden Guardian");
    rooms[3].monsters[0].health = 60;
    rooms[3].monsters[0].attack = 15;
}

void displayRoom() {
    printf("\n--- Room Description ---\n");
    printf("%s\n", rooms[currentRoom].description);
}

void addItemToInventory(Item item) {
    if (numItems < MAX_ITEMS) {
        playerItems[numItems++] = item;
        printf("You have acquired: %s\n", item.name);
    } else {
        printf("Your inventory is full!\n");
    }
}

void fightMonster(Monster *monster) {
    printf("A %s appears!\n", monster->name);
    while (monster->health > 0 && playerHealth > 0) {
        printf("You attack the %s!\n", monster->name);
        monster->health -= 15; // Player's damage
        printf("The %s is at %d health.\n", monster->name, monster->health);

        if (monster->health > 0) {
            printf("The %s attacks you!\n", monster->name);
            playerHealth -= monster->attack; // Monster's damage
            printf("You have %d health left.\n", playerHealth);
        }
    }
    if (playerHealth > 0) {
        printf("You defeated the %s!\n", monster->name);
    } else {
        printf("You have been defeated by the %s...\n", monster->name);
        exit(0);
    }
}

void exploreRoom() {
    if (currentRoom == 1 && rooms[currentRoom].monsters[0].health > 0) {
        fightMonster(&rooms[currentRoom].monsters[0]);
    } else if (currentRoom == 3 && rooms[currentRoom].monsters[0].health > 0) {
        fightMonster(&rooms[currentRoom].monsters[0]);
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(rooms[currentRoom].items[i].name, "") != 0) {
            addItemToInventory(rooms[currentRoom].items[i]);
        }
    }
}

void chooseAction() {
    char action[10];
    printf("\nChoose an action (explore, inventory, exit): ");
    scanf("%s", action);

    if (strcmp(action, "explore") == 0) {
        exploreRoom();
    } else if (strcmp(action, "inventory") == 0) {
        printf("\n--- Your Inventory ---\n");
        for (int i = 0; i < numItems; i++) {
            printf("%s\n", playerItems[i].name);
        }
    } else if (strcmp(action, "exit") == 0) {
        printf("You venture back to safety. Goodbye!\n");
        exit(0);
    } else {
        printf("Invalid action, try again.\n");
    }
}

int main() {
    srand(time(NULL));
    initializeRooms();
    currentRoom = 0;

    while (playerHealth > 0) {
        displayRoom();
        chooseAction();
    }

    return 0;
}