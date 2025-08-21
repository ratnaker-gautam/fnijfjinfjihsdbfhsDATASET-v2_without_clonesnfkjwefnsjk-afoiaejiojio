//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[100];
    int north;
    int south;
    int east;
    int west;
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int location;
} Item;

Room rooms[MAX_ROOMS];
Item items[10];

int numRooms = 0;
int numItems = 0;

int playerLocation = 0;

void addRoom(char *name, char *description, int north, int south, int east, int west) {
    strcpy(rooms[numRooms].name, name);
    strcpy(rooms[numRooms].description, description);
    rooms[numRooms].north = north;
    rooms[numRooms].south = south;
    rooms[numRooms].east = east;
    rooms[numRooms].west = west;
    numRooms++;
}

void addItem(char *name, int location) {
    strcpy(items[numItems].name, name);
    items[numItems].location = location;
    numItems++;
}

void printWelcome() {
    printf("Welcome to the Happy Adventure Game!\n");
    printf("You are in a dark room. There is a door to the north.\n");
}

void printOptions() {
    printf("\nWhat would you like to do?\n");
    printf("1. Go north\n");
    printf("2. Go south\n");
    printf("3. Go east\n");
    printf("4. Go west\n");
    printf("5. Examine the room\n");
    printf("6. Take an item\n");
    printf("7. Quit\n");
}

void examineRoom() {
    printf("\nYou are in %s.\n", rooms[playerLocation].name);
    printf("%s\n", rooms[playerLocation].description);

    if (rooms[playerLocation].north != -1) {
        printf("There is a door to the north.\n");
    }
    if (rooms[playerLocation].south != -1) {
        printf("There is a door to the south.\n");
    }
    if (rooms[playerLocation].east != -1) {
        printf("There is a door to the east.\n");
    }
    if (rooms[playerLocation].west != -1) {
        printf("There is a door to the west.\n");
    }

    for (int i = 0; i < numItems; i++) {
        if (items[i].location == playerLocation) {
            printf("There is a %s here.\n", items[i].name);
        }
    }
}

void takeItem(char *name) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            if (items[i].location == playerLocation) {
                printf("You take the %s.\n", items[i].name);
                items[i].location = -1;
            } else {
                printf("There is no %s here.\n", items[i].name);
            }
            return;
        }
    }

    printf("There is no %s here.\n", name);
}

int main() {
    addRoom("Foyer", "This is a small foyer. There is a door to the north.", 1, -1, -1, -1);
    addRoom("Living Room", "This is a large living room. There is a door to the south.", -1, 0, -1, -1);
    addRoom("Dining Room", "This is a large dining room. There is a door to the east.", -1, -1, 3, -1);
    addRoom("Kitchen", "This is a small kitchen. There is a door to the west.", -1, -1, -1, 2);

    addItem("Sword", 1);
    addItem("Shield", 2);
    addItem("Crown", 3);

    printWelcome();

    while (1) {
        printOptions();

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (rooms[playerLocation].north != -1) {
                playerLocation = rooms[playerLocation].north;
            } else {
                printf("There is no door to the north.\n");
            }
            break;
        case 2:
            if (rooms[playerLocation].south != -1) {
                playerLocation = rooms[playerLocation].south;
            } else {
                printf("There is no door to the south.\n");
            }
            break;
        case 3:
            if (rooms[playerLocation].east != -1) {
                playerLocation = rooms[playerLocation].east;
            } else {
                printf("There is no door to the east.\n");
            }
            break;
        case 4:
            if (rooms[playerLocation].west != -1) {
                playerLocation = rooms[playerLocation].west;
            } else {
                printf("There is no door to the west.\n");
            }
            break;
        case 5:
            examineRoom();
            break;
        case 6:
            char itemName[MAX_NAME_LENGTH];
            printf("What item would you like to take?\n");
            scanf(" %s", itemName);
            takeItem(itemName);
            break;
        case 7:
            printf("Thank you for playing!\n");
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
        }
    }

    return 0;
}