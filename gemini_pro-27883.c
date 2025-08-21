//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: Ken Thompson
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

char *inventory[MAX_ITEMS];
int inventory_size = 0;

int current_room = 0;

void print_room() {
    printf("%s\n", rooms[current_room].name);
    printf("%s\n", rooms[current_room].description);
}

void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < inventory_size; i++) {
        printf(" - %s\n", inventory[i]);
    }
}

void add_item(char *item_name) {
    if (inventory_size >= MAX_ITEMS) {
        printf("Inventory is full.\n");
        return;
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(item_name, items[i].name) == 0) {
            inventory[inventory_size] = items[i].name;
            inventory_size++;
            printf("Added %s to inventory.\n", item_name);
            return;
        }
    }

    printf("Item not found.\n");
}

void remove_item(char *item_name) {
    for (int i = 0; i < inventory_size; i++) {
        if (strcmp(item_name, inventory[i]) == 0) {
            for (int j = i; j < inventory_size - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            inventory_size--;
            printf("Removed %s from inventory.\n", item_name);
            return;
        }
    }

    printf("Item not found.\n");
}

void move(char *direction) {
    int next_room;

    if (strcmp(direction, "north") == 0) {
        next_room = rooms[current_room].north;
    } else if (strcmp(direction, "south") == 0) {
        next_room = rooms[current_room].south;
    } else if (strcmp(direction, "east") == 0) {
        next_room = rooms[current_room].east;
    } else if (strcmp(direction, "west") == 0) {
        next_room = rooms[current_room].west;
    } else {
        printf("Invalid direction.\n");
        return;
    }

    if (next_room == -1) {
        printf("You can't go that way.\n");
        return;
    }

    current_room = next_room;
    print_room();
}

int main() {
    // Initialize rooms
    rooms[0] = (Room) {
        .name = "The Lobby",
        .description = "You are in a large, open room with a high ceiling. The walls are lined with paintings and sculptures. A grand staircase leads up to a balcony overlooking the room.",
        .north = 1,
        .south = -1,
        .east = -1,
        .west = -1,
    };

    rooms[1] = (Room) {
        .name = "The Ballroom",
        .description = "You are in a large, open room with a high ceiling. The walls are lined with mirrors and chandeliers. A dance floor takes up most of the space in the room.",
        .north = -1,
        .south = 0,
        .east = -1,
        .west = -1,
    };

    // Initialize items
    items[0] = (Item) {
        .name = "Key",
        .description = "A small, golden key."
    };

    items[1] = (Item) {
        .name = "Sword",
        .description = "A long, sharp sword."
    };

    // Start game
    print_room();
    print_inventory();

    while (1) {
        char input[256];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "quit\n") == 0) {
            break;
        } else if (strcmp(input, "look\n") == 0) {
            print_room();
        } else if (strcmp(input, "inventory\n") == 0) {
            print_inventory();
        } else if (strcmp(input, "get key\n") == 0) {
            add_item("Key");
        } else if (strcmp(input, "drop key\n") == 0) {
            remove_item("Key");
        } else if (strcmp(input, "north\n") == 0) {
            move("north");
        } else if (strcmp(input, "south\n") == 0) {
            move("south");
        } else if (strcmp(input, "east\n") == 0) {
            move("east");
        } else if (strcmp(input, "west\n") == 0) {
            move("west");
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}