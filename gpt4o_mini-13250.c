//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOM 5
#define MAX_NAME 20

typedef struct {
    char name[MAX_NAME];
    int isTreasure;
} Item;

typedef struct {
    char name[MAX_NAME];
    char description[100];
    Item treasure;
    int visited;
} Room;

Room dungeon[MAX_ROOM];
int currentRoom = 0;

// Function prototypes
void initializeDungeon();
void describeRoom();
void moveRoom(int direction);
void pickUpTreasure();
void encounterMonster();

int main() {
    char command[50];
    initializeDungeon();

    printf("Welcome to the Dungeon Adventure!\n");
    
    while (1) {
        describeRoom();
        printf("What do you want to do? (move <direction>, pick, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strncmp(command, "move", 4) == 0) {
            if (strcmp(command + 5, "north") == 0) {
                moveRoom(0);
            } else if (strcmp(command + 5, "south") == 0) {
                moveRoom(1);
            } else if (strcmp(command + 5, "east") == 0) {
                moveRoom(2);
            } else if (strcmp(command + 5, "west") == 0) {
                moveRoom(3);
            } else {
                printf("Invalid direction!\n");
            }
        } else if (strcmp(command, "pick") == 0) {
            pickUpTreasure();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting game. Goodbye!\n");
            break;
        } else {
            printf("Unknown command.\n");
        }
    }

    return 0;
}

void initializeDungeon() {
    srand(time(NULL));

    strcpy(dungeon[0].name, "Entrance Hall");
    strcpy(dungeon[0].description, "A dimly lit hall filled with echoes.");
    dungeon[0].treasure.isTreasure = rand() % 2;
    strcpy(dungeon[0].treasure.name, "Old Key");

    strcpy(dungeon[1].name, "Library");
    strcpy(dungeon[1].description, "Stacks of dusty books surround you.");
    dungeon[1].treasure.isTreasure = rand() % 2;
    strcpy(dungeon[1].treasure.name, "Ancient Scroll");

    strcpy(dungeon[2].name, "Treasure Chamber");
    strcpy(dungeon[2].description, "Gold glitters in every corner, a pirate's dream.");
    dungeon[2].treasure.isTreasure = 1;
    strcpy(dungeon[2].treasure.name, "Gold Coins");

    strcpy(dungeon[3].name, "Dark Cave");
    strcpy(dungeon[3].description, "You hear distant growls in the darkness.");
    dungeon[3].treasure.isTreasure = rand() % 2;
    strcpy(dungeon[3].treasure.name, "Mysterious Amulet");

    strcpy(dungeon[4].name, "Monster Den");
    strcpy(dungeon[4].description, "A foul smell fills the air, monsters lurk here.");
    dungeon[4].treasure.isTreasure = 0;

    for (int i = 0; i < MAX_ROOM; i++) {
        dungeon[i].visited = 0;
    }
}

void describeRoom() {
    Room *room = &dungeon[currentRoom];
    printf("\nYou are in %s.\n", room->name);
    printf("%s\n", room->description);
    if (!room->visited) {
        room->visited = 1;
    }
    if (room->treasure.isTreasure) {
        printf("You see a treasure here: %s\n", room->treasure.name);
    }
}

void moveRoom(int direction) {
    if (direction == 0 && currentRoom != 0) { // North
        currentRoom--;
    } else if (direction == 1 && currentRoom != 4) { // South
        currentRoom++;
    } else if (direction == 2 && currentRoom == 0) {
        currentRoom = 1; // Entrance to Library
    } else if (direction == 3 && currentRoom == 1) {
        currentRoom = 2; // Library to Treasure Chamber
    } else {
        printf("You can't go that way!\n");
    }

    if (currentRoom == 4) {
        encounterMonster();
    }
}

void pickUpTreasure() {
    Room *room = &dungeon[currentRoom];
    if (room->treasure.isTreasure) {
        printf("You picked up %s!\n", room->treasure.name);
        room->treasure.isTreasure = 0; // Remove the treasure after picking
    } else {
        printf("There's no treasure here!\n");
    }
}

void encounterMonster() {
    printf("A monster appears!\n");
    // Simple battle logic
    printf("You have been defeated by the monster! Game Over.\n");
    exit(0);
}