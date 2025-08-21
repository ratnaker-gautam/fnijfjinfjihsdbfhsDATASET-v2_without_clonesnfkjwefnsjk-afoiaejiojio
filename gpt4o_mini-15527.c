//GPT-4o-mini DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEM_LENGTH 20

typedef struct {
    char name[MAX_ITEM_LENGTH];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item item;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dark cave. There is a shiny gem here.");
    strcpy(rooms[0].item.name, "gem");
    rooms[0].item.collected = 0;

    strcpy(rooms[1].description, "You are in a forest clearing. There is an ancient sword here.");
    strcpy(rooms[1].item.name, "sword");
    rooms[1].item.collected = 0;

    strcpy(rooms[2].description, "You are by a tranquil lake. There is a fishing rod here.");
    strcpy(rooms[2].item.name, "fishing rod");
    rooms[2].item.collected = 0;

    strcpy(rooms[3].description, "You are on a mountain path. There is nothing here.");
    strcpy(rooms[3].item.name, "empty");
    rooms[3].item.collected = 0;

    strcpy(rooms[4].description, "You are in a castle hall. You can see a golden crown here.");
    strcpy(rooms[4].item.name, "crown");
    rooms[4].item.collected = 0;
}

void displayCurrentRoom() {
    printf("\n%s\n", rooms[currentRoom].description);
    if (!rooms[currentRoom].item.collected) {
        printf("You see a %s here.\n", rooms[currentRoom].item.name);
    }
}

void collectItem() {
    if (!rooms[currentRoom].item.collected) {
        printf("You have collected a %s!\n", rooms[currentRoom].item.name);
        rooms[currentRoom].item.collected = 1;
    } else {
        printf("There is nothing to collect here.\n");
    }
}

void moveToNextRoom() {
    if (currentRoom < MAX_ROOMS - 1) {
        currentRoom++;
        printf("You move to the next room.\n");
    } else {
        printf("You have reached the end of the adventure!\n");
    }
}

void moveToPreviousRoom() {
    if (currentRoom > 0) {
        currentRoom--;
        printf("You move to the previous room.\n");
    } else {
        printf("You are already at the start of the adventure!\n");
    }
}

int main() {
    char command[20];
    initializeRooms();

    printf("Welcome to the Adventure Game!\n");
    printf("Commands: look, collect, forward, back, quit\n");

    while (1) {
        displayCurrentRoom();
        printf("Enter a command: ");
        scanf("%s", command);

        if (strcmp(command, "look") == 0) {
            displayCurrentRoom();
        } else if (strcmp(command, "collect") == 0) {
            collectItem();
        } else if (strcmp(command, "forward") == 0) {
            moveToNextRoom();
        } else if (strcmp(command, "back") == 0) {
            moveToPreviousRoom();
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    return 0;
}