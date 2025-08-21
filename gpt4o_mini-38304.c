//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int isFound;
} Item;

typedef struct {
    char description[256];
    Item items[MAX_ITEMS];
    int numItems;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    // Initialization of rooms
    strcpy(rooms[0].description, "You're in a spooky forest. You see a path ahead.");
    rooms[0].numItems = 2;
    strcpy(rooms[0].items[0].name, "magic stone");
    rooms[0].items[0].isFound = 0;
    strcpy(rooms[0].items[1].name, "ancient rune");
    rooms[0].items[1].isFound = 0;

    strcpy(rooms[1].description, "You entered a dark cave. It's eerily quiet.");
    rooms[1].numItems = 1;
    strcpy(rooms[1].items[0].name, "glowing crystal");
    rooms[1].items[0].isFound = 0;

    strcpy(rooms[2].description, "You find yourself in a castle's grand hall. Chills run down your spine.");
    rooms[2].numItems = 0;

    strcpy(rooms[3].description, "You've stepped into a wizard's laboratory. The air is thick with magic.");
    rooms[3].numItems = 1;
    strcpy(rooms[3].items[0].name, "spell book");
    rooms[3].items[0].isFound = 0;

    strcpy(rooms[4].description, "You are in a beautiful garden full of enchanted flowers.");
    rooms[4].numItems = 2;
    strcpy(rooms[4].items[0].name, "enchanted flower");
    rooms[4].items[0].isFound = 0;
    strcpy(rooms[4].items[1].name, "wooden staff");
    rooms[4].items[1].isFound = 0;
}

void printRoom() {
    printf("\nCurrent Location: %s\n", rooms[currentRoom].description);
    for (int i = 0; i < rooms[currentRoom].numItems; i++) {
        if (!rooms[currentRoom].items[i].isFound) {
            printf("You see a %s.\n", rooms[currentRoom].items[i].name);
        }
    }
}

void collectItem() {
    for (int i = 0; i < rooms[currentRoom].numItems; i++) {
        if (!rooms[currentRoom].items[i].isFound) {
            printf("You have collected the %s!\n", rooms[currentRoom].items[i].name);
            rooms[currentRoom].items[i].isFound = 1;
            return;
        }
    }
    printf("There are no items to collect here!\n");
}

void moveRoom(char direction) {
    switch (direction) {
        case 'n':
            if (currentRoom < MAX_ROOMS - 1) {
                currentRoom++;
                printf("You move to the next room.\n");
            } else {
                printf("You cannot move North anymore.\n");
            }
            break;
        case 's':
            if (currentRoom > 0) {
                currentRoom--;
                printf("You move back to the previous room.\n");
            } else {
                printf("You cannot move South anymore.\n");
            }
            break;
        default:
            printf("Invalid move! Use 'n' for North or 's' for South.\n");
    }
}

int main() {
    char command[20];

    initializeRooms();
    printf("Welcome to the enchanted adventure game!\n");

    while (1) {
        printRoom();
        printf("What would you like to do? (collect/move/quit): ");
        scanf("%s", command);

        if (strcmp(command, "collect") == 0) {
            collectItem();
        } else if (strcmp(command, "move") == 0) {
            printf("Which direction? (n/s): ");
            char direction;
            scanf(" %c", &direction);
            moveRoom(direction);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("I didn't understand that command. Please try again.\n");
        }
    }
    return 0;
}