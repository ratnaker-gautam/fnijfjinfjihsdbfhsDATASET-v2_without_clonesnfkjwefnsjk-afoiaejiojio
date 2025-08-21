//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5

typedef struct {
    char name[20];
    int has_item;
} Room;

typedef struct {
    char name[20];
    int collected;
} Item;

void initialize_rooms(Room rooms[]) {
    const char *room_names[] = {"Living Room", "Kitchen", "Attic", "Basement", "Hallway"};
    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, room_names[i]);
        rooms[i].has_item = (rand() % 2);
    }
}

void initialize_items(Item items[]) {
    const char *item_names[] = {"Old Key", "Ghostly Portrait", "Cursed Doll", "Ancient Tome", "Haunted Mirror"};
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, item_names[i]);
        items[i].collected = 0;
    }
}

void print_intro() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are trapped in a haunted house filled with eerie rooms and mysterious items.\n");
    printf("Your goal is to explore the rooms and collect the haunted items!\n\n");
}

void print_room_info(Room room) {
    printf("You are in the %s.\n", room.name);
    if (room.has_item) {
        printf("There's a mysterious item here!\n");
    } else {
        printf("The room is empty.\n");
    }
}

void print_inventory(Item items[]) {
    printf("\nYour collected items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].collected) {
            printf("- %s\n", items[i].name);
        }
    }
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];
    int current_room = 0;
    int running = 1;
    char command[20];

    initialize_rooms(rooms);
    initialize_items(items);
    print_intro();

    while (running) {
        print_room_info(rooms[current_room]);

        printf("\nWhat do you want to do? (explore/collect/inventory/exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            current_room = (current_room + 1) % MAX_ROOMS;
            printf("You explore to the next room.\n");

        } else if (strcmp(command, "collect") == 0) {
            if (rooms[current_room].has_item) {
                printf("You collected an item from the %s!\n", rooms[current_room].name);
                rooms[current_room].has_item = 0; // Item collected
                items[current_room].collected = 1; // Mark item as collected
            } else {
                printf("There's nothing to collect in this room.\n");
            }

        } else if (strcmp(command, "inventory") == 0) {
            print_inventory(items);

        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Haunted House Simulator. Goodbye!\n");
            running = 0;

        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}