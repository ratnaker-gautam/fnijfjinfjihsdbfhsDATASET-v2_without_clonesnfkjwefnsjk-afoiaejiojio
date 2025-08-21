//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUF 100
#define MAX_ITEMS 10

typedef struct {
    char name[MAX_BUF];
    int collected;
} Item;

typedef struct {
    char description[MAX_BUF];
    Item items[MAX_ITEMS];
    int num_items;
} Room;

void init_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in the entrance of a dark cave. There are rocks and shadows everywhere.");
    rooms[0].num_items = 0;

    strcpy(rooms[1].description, "You enter a room filled with ancient relics. You find a rusty sword here.");
    strcpy(rooms[1].items[0].name, "rusty sword");
    rooms[1].items[0].collected = 0;
    rooms[1].num_items = 1;

    strcpy(rooms[2].description, "You step into a treasure room that glitters with gold and jewels. There's a golden key on the floor.");
    strcpy(rooms[2].items[0].name, "golden key");
    rooms[2].items[0].collected = 0;
    rooms[2].num_items = 1;

    strcpy(rooms[3].description, "This room looks like an altar. It's quiet, and there is a healing potion on the table.");
    strcpy(rooms[3].items[0].name, "healing potion");
    rooms[3].items[0].collected = 0;
    rooms[3].num_items = 1;
}

void describe_room(Room room) {
    printf("%s\n", room.description);

    for (int i = 0; i < room.num_items; i++) {
        if (!room.items[i].collected) {
            printf("You see a %s here.\n", room.items[i].name);
        }
    }
}

void collect_item(Room *room, const char *item_name) {
    for (int i = 0; i < room->num_items; i++) {
        if (!room->items[i].collected && strcmp(room->items[i].name, item_name) == 0) {
            room->items[i].collected = 1;
            printf("You have collected the %s.\n", room->items[i].name);
            return;
        }
    }
    printf("There is no %s here to collect.\n", item_name);
}

int main() {
    Room rooms[4];
    init_rooms(rooms);

    int current_room = 0;
    char command[MAX_BUF];

    while (1) {
        describe_room(rooms[current_room]);
        
        printf("\nWhat do you want to do (collect <item>, move [next|previous], exit)? ");
        fgets(command, MAX_BUF, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "collect ", 8) == 0) {
            collect_item(&rooms[current_room], command + 8);
        } else if (strcmp(command, "move next") == 0) {
            if (current_room < 3) {
                current_room++;
                printf("\nYou move to the next room.\n");
            } else {
                printf("You are already in the last room.\n");
            }
        } else if (strcmp(command, "move previous") == 0) {
            if (current_room > 0) {
                current_room--;
                printf("\nYou move to the previous room.\n");
            } else {
                printf("You are already at the entrance.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the adventure game. Goodbye!\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}