//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    char north[20];
    char south[20];
    char east[20];
    char west[20];
    Item item;
} Room;

Room rooms[5];
Item inventory[MAX_INVENTORY];
int inventory_count = 0;
int current_room;

void setup_rooms() {
    strcpy(rooms[0].description, "You are in a dark cave. A faint light can be seen to the north.");
    strcpy(rooms[0].north, "1");
    strcpy(rooms[0].south, " ");
    strcpy(rooms[0].east, " ");
    strcpy(rooms[0].west, " ");
    strcpy(rooms[0].item.name, "Mysterious Crystal");
    rooms[0].item.collected = 0;

    strcpy(rooms[1].description, "You are in a forest clearing. There’s a path going back south.");
    strcpy(rooms[1].north, " ");
    strcpy(rooms[1].south, "0");
    strcpy(rooms[1].east, "2");
    strcpy(rooms[1].west, " ");
    strcpy(rooms[1].item.name, "Ancient Map");
    rooms[1].item.collected = 0;

    strcpy(rooms[2].description, "You arrive at a rocky shoreline. Waves crash against the rocks to the south.");
    strcpy(rooms[2].north, " ");
    strcpy(rooms[2].south, " ");
    strcpy(rooms[2].east, " ");
    strcpy(rooms[2].west, "1");
    strcpy(rooms[2].item.name, "Golden Key");
    rooms[2].item.collected = 0;

    strcpy(rooms[3].description, "You are in an old castle. Secrets lie everywhere, but you hear a roaring noise.");
    strcpy(rooms[3].north, "4");
    strcpy(rooms[3].south, "2");
    strcpy(rooms[3].east, " ");
    strcpy(rooms[3].west, " ");
    strcpy(rooms[3].item.name, "Castle Gem");
    rooms[3].item.collected = 0;

    strcpy(rooms[4].description, "You found the treasure room filled with gold and jewels!");
    strcpy(rooms[4].north, " ");
    strcpy(rooms[4].south, "3");
    strcpy(rooms[4].east, " ");
    strcpy(rooms[4].west, " ");
    strcpy(rooms[4].item.name, "Treasure");
    rooms[4].item.collected = 0;
}

void show_current_room() {
    printf("\n%s\n", rooms[current_room].description);
    
    if (!rooms[current_room].item.collected) {
        printf("There’s a %s here!\n", rooms[current_room].item.name);
    }

    printf("Available exits: ");
    if (strcmp(rooms[current_room].north, " ") != 0) printf("North  ");
    if (strcmp(rooms[current_room].south, " ") != 0) printf("South  ");
    if (strcmp(rooms[current_room].east, " ") != 0) printf("East   ");
    if (strcmp(rooms[current_room].west, " ") != 0) printf("West   ");
    printf("\n");
}

void collect_item() {
    if (!rooms[current_room].item.collected) {
        if (inventory_count < MAX_INVENTORY) {
            inventory[inventory_count] = rooms[current_room].item;
            inventory[inventory_count].collected = 1;
            printf("You collected a %s!\n", rooms[current_room].item.name);
            rooms[current_room].item.collected = 1;
            inventory_count++;
        } else {
            printf("Your inventory is full! You can't carry any more items.\n");
        }
    } else {
        printf("You've already collected the %s.\n", rooms[current_room].item.name);
    }
}

void show_inventory() {
    printf("Your Inventory:\n");
    for (int i = 0; i < inventory_count; i++) {
        printf(" - %s\n", inventory[i].name);
    }
}

void move(char direction) {
    if (direction == 'n' && strcmp(rooms[current_room].north, " ") != 0) {
        current_room = atoi(rooms[current_room].north);
    } else if (direction == 's' && strcmp(rooms[current_room].south, " ") != 0) {
        current_room = atoi(rooms[current_room].south);
    } else if (direction == 'e' && strcmp(rooms[current_room].east, " ") != 0) {
        current_room = atoi(rooms[current_room].east);
    } else if (direction == 'w' && strcmp(rooms[current_room].west, " ") != 0) {
        current_room = atoi(rooms[current_room].west);
    } else {
        printf("You can't go that way!\n");
    }
}

int main() {
    char command[20];

    setup_rooms();
    current_room = 0;

    printf("Welcome to 'The Quest for the Lost Treasure'!\n");
    printf("Navigate the rooms, collect items, and find the treasure.\n");

    while (1) {
        show_current_room();
        printf("Enter command (move [n/s/e/w], collect, inventory, exit): ");
        fgets(command, 20, stdin);
        command[strcspn(command, "\n")] = 0;

        if (strstr(command, "exit") != NULL) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else if (strstr(command, "move") != NULL) {
            char direction = command[5];
            move(direction);
        } else if (strstr(command, "collect") != NULL) {
            collect_item();
        } else if (strstr(command, "inventory") != NULL) {
            show_inventory();
        } else {
            printf("Unknown command!\n");
        }

        if (current_room == 4) {
            printf("Congratulations! You found the treasure! Game Over.\n");
            break;
        }
    }

    return 0;
}