//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    bool collected;
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You are at the entrance of a dark mansion. There's a door leading deeper inside.");
    rooms[0].item_count = 1;
    strcpy(rooms[0].items[0].name, "Flashlight");
    rooms[0].items[0].collected = false;

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You enter a dusty living room filled with old furniture and eerie silence.");
    rooms[1].item_count = 1;
    strcpy(rooms[1].items[0].name, "Key");
    rooms[1].items[0].collected = false;

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "The kitchen is dark and filled with strange noises. Beware of the lingering shadows.");
    rooms[2].item_count = 0;

    strcpy(rooms[3].name, "Library");
    strcpy(rooms[3].description, "Bookshelves tower over you; the scent of old paper fills the air.");
    rooms[3].item_count = 2;
    strcpy(rooms[3].items[0].name, "Spell Book");
    strcpy(rooms[3].items[1].name, "Potion");
    rooms[3].items[0].collected = false;
    rooms[3].items[1].collected = false;

    strcpy(rooms[4].name, "Basement");
    strcpy(rooms[4].description, "You may have found untold treasures, or perhaps, doom.");
    rooms[4].item_count = 1;
    strcpy(rooms[4].items[0].name, "Treasure Chest");
    rooms[4].items[0].collected = false;
}

void print_room(Room room) {
    printf("\nYou are in the %s\n", room.name);
    printf("%s\n", room.description);
    if (room.item_count > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < room.item_count; i++) {
            if (!room.items[i].collected) {
                printf("- %s\n", room.items[i].name);
            }
        }
    }
}

void collect_item(Room* room) {
    for (int i = 0; i < room->item_count; i++) {
        if (!room->items[i].collected) {
            printf("You collected: %s\n", room->items[i].name);
            room->items[i].collected = true;
            return;
        }
    }
    printf("There are no items left to collect in this room.\n");
}

void navigate_rooms(Room rooms[], int* current_room) {
    char command[30];
    while (true) {
        print_room(rooms[*current_room]);
        printf("What do you want to do? (collect / move [room_number] / exit): ");
        scanf("%s", command);

        if (strcmp(command, "collect") == 0) {
            collect_item(&rooms[*current_room]);
        } else if (strncmp(command, "move", 4) == 0) {
            int room_number;
            sscanf(command + 5, "%d", &room_number);
            if (room_number >= 0 && room_number < MAX_ROOMS) {
                *current_room = room_number;
            } else {
                printf("Invalid room number.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else {
            printf("Invalid command.\n");
        }
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int current_room = 0;

    initialize_rooms(rooms);
    navigate_rooms(rooms, &current_room);

    return 0;
}