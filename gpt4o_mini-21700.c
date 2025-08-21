//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5
#define BUFFER_SIZE 100

typedef struct {
    char *name;
    char *description;
    char *items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} House;

void initializeHouse(House *house) {
    house->currentRoom = 0;

    house->rooms[0].name = "Entrance Hall";
    house->rooms[0].description = "You are in a large entrance hall adorned with cobwebs and dimly lit candles.";
    house->rooms[0].items[0] = "Old Lantern";
    house->rooms[0].itemCount = 1;

    house->rooms[1].name = "Library";
    house->rooms[1].description = "The library is filled with dusty books and the faint smell of aged paper.";
    house->rooms[1].items[0] = "Ancient Book";
    house->rooms[1].itemCount = 1;

    house->rooms[2].name = "Dining Room";
    house->rooms[2].description = "An elegant dining room with a long table, untouched for years.";
    house->rooms[2].items[0] = "Silver Spoon";
    house->rooms[2].itemCount = 1;

    house->rooms[3].name = "Garden";
    house->rooms[3].description = "A serene garden with overgrown plants and colorful flowers blooming.";
    house->rooms[3].items[0] = "Mysterious Seed";
    house->rooms[3].itemCount = 1;

    house->rooms[4].name = "Attic";
    house->rooms[4].description = "The attic is filled with forgotten treasures and whimsical artifacts.";
    house->rooms[4].items[0] = "Musical Box";
    house->rooms[4].itemCount = 1;
}

void printRoomDescription(House *house) {
    Room *currentRoom = &house->rooms[house->currentRoom];
    printf("\nYou are in the %s.\n", currentRoom->name);
    printf("%s\n", currentRoom->description);
    if (currentRoom->itemCount > 0) {
        printf("You see: ");
        for (int i = 0; i < currentRoom->itemCount; i++) {
            printf("%s", currentRoom->items[i]);
            if (i < currentRoom->itemCount - 1) {
                printf(", ");
            }
        }
        printf(".\n");
    } else {
        printf("There are no items here.\n");
    }
}

void navigateHouse(House *house) {
    char command[BUFFER_SIZE];
    while (1) {
        printRoomDescription(house);
        printf("\nEnter command (go [room name] or exit to leave): ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "exit", 4) == 0) {
            printf("Thank you for visiting the peaceful haunted house. Goodbye!\n");
            break;
        }

        if (strncmp(command, "go ", 3) == 0) {
            if (strcmp(command + 3, "Entrance Hall") == 0) {
                house->currentRoom = 0;
            } else if (strcmp(command + 3, "Library") == 0) {
                house->currentRoom = 1;
            } else if (strcmp(command + 3, "Dining Room") == 0) {
                house->currentRoom = 2;
            } else if (strcmp(command + 3, "Garden") == 0) {
                house->currentRoom = 3;
            } else if (strcmp(command + 3, "Attic") == 0) {
                house->currentRoom = 4;
            } else {
                printf("The room '%s' does not exist here. Explore other rooms!\n", command + 3);
            }
        } else {
            printf("Invalid command. Type 'go [room name]' or 'exit'.\n");
        }
    }
}

int main() {
    House hauntHouse;
    initializeHouse(&hauntHouse);
    navigateHouse(&hauntHouse);
    return 0;
}