//GPT-4o-mini DATASET v1.0 Category: Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

typedef struct {
    char name[20];
    char description[100];
    int is_taken;
} Item;

typedef struct {
    char name[20];
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
    struct Room *next_room;
} Room;

Room createRoom(char* name, char* description) {
    Room room;
    strcpy(room.name, name);
    strcpy(room.description, description);
    room.item_count = 0;
    room.next_room = NULL;
    return room;
}

void addItemToRoom(Room *room, char* item_name, char* item_description) {
    if (room->item_count < MAX_ITEMS) {
        strcpy(room->items[room->item_count].name, item_name);
        strcpy(room->items[room->item_count].description, item_description);
        room->items[room->item_count].is_taken = 0;
        room->item_count++;
    } else {
        printf("Room is full of items!\n");
    }
}

void inspectItem(Room *room, char* item_name) {
    for (int i = 0; i < room->item_count; i++) {
        if (strcmp(room->items[i].name, item_name) == 0) {
            if (room->items[i].is_taken) {
                printf("You already have the %s.\n", item_name);
            } else {
                printf("%s: %s\n", room->items[i].name, room->items[i].description);
            }
            return;
        }
    }
    printf("There is no %s here.\n", item_name);
}

void takeItem(Room *room, char* item_name) {
    for (int i = 0; i < room->item_count; i++) {
        if (strcmp(room->items[i].name, item_name) == 0) {
            if (room->items[i].is_taken) {
                printf("You already have the %s.\n", item_name);
            } else {
                room->items[i].is_taken = 1;
                printf("You took the %s!\n", item_name);
            }
            return;
        }
    }
    printf("There is no %s to take.\n", item_name);
}

void moveToNextRoom(Room **current_room) {
    if ((*current_room)->next_room != NULL) {
        *current_room = (*current_room)->next_room;
        printf("You have moved to the %s.\n", (*current_room)->name);
        printf("%s\n", (*current_room)->description);
    } else {
        printf("There is no room to move into!\n");
    }
}

void showAvailableActions() {
    printf("Available actions: \n");
    printf("1. inspect <item_name> \n");
    printf("2. take <item_name> \n");
    printf("3. move \n");
    printf("4. exit \n");
}

int main() {
    Room room1 = createRoom("Entrance", "You are at the entrance of a dark cave.");
    addItemToRoom(&room1, "torch", "A wooden torch that can illuminate dark places.");

    Room room2 = createRoom("Hallway", "You are in a long, dimly lit hallway.");
    addItemToRoom(&room2, "key", "A rusty old key.");
    
    Room room3 = createRoom("Treasure Room", "This room is filled with gold and jewels.");
    addItemToRoom(&room3, "chest", "A large chest filled with treasure.");
    
    room1.next_room = &room2;
    room2.next_room = &room3;

    Room *current_room = &room1;
    char command[50];

    printf("Welcome to the Adventure Game!\n");
    printf("You are in the %s.\n", current_room->name);
    printf("%s\n", current_room->description);

    while (1) {
        showAvailableActions();
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "take ", 5) == 0) {
            takeItem(current_room, command + 5);
        } else if (strncmp(command, "inspect ", 8) == 0) {
            inspectItem(current_room, command + 8);
        } else if (strcmp(command, "move") == 0) {
            moveToNextRoom(&current_room);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}