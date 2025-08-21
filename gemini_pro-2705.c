//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
    char *name;
    char *description;
    int north;
    int south;
    int east;
    int west;
} Room;

typedef struct {
    char *name;
    char *description;
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];

int currentRoom;
int inventory[MAX_ITEMS];

void initGame() {
    // Create rooms
    rooms[0].name = "The Hall of Mirrors";
    rooms[0].description = "You are in a large hall with mirrors on all sides.";
    rooms[0].north = 1;
    rooms[0].south = -1;
    rooms[0].east = -1;
    rooms[0].west = -1;

    rooms[1].name = "The Throne Room";
    rooms[1].description = "You are in a grand throne room with a large throne in the center.";
    rooms[1].north = -1;
    rooms[1].south = 0;
    rooms[1].east = 2;
    rooms[1].west = -1;

    rooms[2].name = "The Treasure Room";
    rooms[2].description = "You are in a small room filled with gold and jewels.";
    rooms[2].north = -1;
    rooms[2].south = -1;
    rooms[2].east = -1;
    rooms[2].west = 1;

    // Create items
    items[0].name = "The Sword of Destiny";
    items[0].description = "This sword is said to be able to cut through anything.";

    items[1].name = "The Chalice of Life";
    items[1].description = "This chalice is said to be able to heal any wound.";

    // Initialize current room
    currentRoom = 0;

    // Initialize inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory[i] = -1;
    }
}

void printRoom() {
    printf("You are in %s.\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);
    if (rooms[currentRoom].north != -1) {
        printf("There is a door to the north.\n");
    }
    if (rooms[currentRoom].south != -1) {
        printf("There is a door to the south.\n");
    }
    if (rooms[currentRoom].east != -1) {
        printf("There is a door to the east.\n");
    }
    if (rooms[currentRoom].west != -1) {
        printf("There is a door to the west.\n");
    }
}

void printInventory() {
    printf("Your inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i] != -1) {
            printf("  %s\n", items[inventory[i]].name);
        }
    }
}

void move(char direction) {
    switch (direction) {
        case 'n':
            if (rooms[currentRoom].north != -1) {
                currentRoom = rooms[currentRoom].north;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 's':
            if (rooms[currentRoom].south != -1) {
                currentRoom = rooms[currentRoom].south;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 'e':
            if (rooms[currentRoom].east != -1) {
                currentRoom = rooms[currentRoom].east;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        case 'w':
            if (rooms[currentRoom].west != -1) {
                currentRoom = rooms[currentRoom].west;
            } else {
                printf("You cannot go that way.\n");
            }
            break;
        default:
            printf("Invalid direction.\n");
    }
}

void takeItem(char *itemName) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemName) == 0) {
            for (int j = 0; j < MAX_ITEMS; j++) {
                if (inventory[j] == -1) {
                    inventory[j] = i;
                    printf("You have taken %s.\n", itemName);
                    return;
                }
            }
            printf("Your inventory is full.\n");
            return;
        }
    }
    printf("That item is not here.\n");
}

void dropItem(char *itemName) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemName) == 0) {
            for (int j = 0; j < MAX_ITEMS; j++) {
                if (inventory[j] == i) {
                    inventory[j] = -1;
                    printf("You have dropped %s.\n", itemName);
                    return;
                }
            }
            printf("You do not have that item.\n");
            return;
        }
    }
    printf("That item is not in your inventory.\n");
}

void useItem(char *itemName) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemName) == 0) {
            for (int j = 0; j < MAX_ITEMS; j++) {
                if (inventory[j] == i) {
                    printf("%s\n", items[i].description);
                    return;
                }
            }
            printf("You do not have that item.\n");
            return;
        }
    }
    printf("That item is not in your inventory.\n");
}

int main() {
    initGame();

    while (1) {
        printRoom();
        printInventory();

        char input[100];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        char *command = strtok(input, " ");
        char *argument = strtok(NULL, " ");

        if (strcmp(command, "move") == 0) {
            move(*argument);
        } else if (strcmp(command, "take") == 0) {
            takeItem(argument);
        } else if (strcmp(command, "drop") == 0) {
            dropItem(argument);
        } else if (strcmp(command, "use") == 0) {
            useItem(argument);
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}