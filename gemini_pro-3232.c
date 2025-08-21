//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5

typedef struct {
    char name[20];
    char description[80];
    int north, south, east, west;
    int item;
} room;

typedef struct {
    char name[20];
    char description[80];
} item;

room rooms[MAX_ROOMS];
item items[MAX_ITEMS];
int num_rooms = 0;
int num_items = 0;
int player_loc = 0;
int player_inventory[MAX_ITEMS] = { 0 };

void add_room(char *name, char *description, int north, int south, int east, int west, int item) {
    strcpy(rooms[num_rooms].name, name);
    strcpy(rooms[num_rooms].description, description);
    rooms[num_rooms].north = north;
    rooms[num_rooms].south = south;
    rooms[num_rooms].east = east;
    rooms[num_rooms].west = west;
    rooms[num_rooms].item = item;
    num_rooms++;
}

void add_item(char *name, char *description) {
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    num_items++;
}

void print_room() {
    printf("%s\n", rooms[player_loc].name);
    printf("%s\n", rooms[player_loc].description);
    if (rooms[player_loc].item != -1) {
        printf("You see %s here.\n", items[rooms[player_loc].item].name);
    }
}

void move(char *direction) {
    int new_loc;
    if (!strcmp(direction, "north")) {
        new_loc = rooms[player_loc].north;
    } else if (!strcmp(direction, "south")) {
        new_loc = rooms[player_loc].south;
    } else if (!strcmp(direction, "east")) {
        new_loc = rooms[player_loc].east;
    } else if (!strcmp(direction, "west")) {
        new_loc = rooms[player_loc].west;
    } else {
        printf("Invalid direction.\n");
        return;
    }
    if (new_loc == -1) {
        printf("You can't go that way.\n");
    } else {
        player_loc = new_loc;
        print_room();
    }
}

void take(char *item_name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (!strcmp(item_name, items[i].name) && rooms[player_loc].item == i) {
            player_inventory[i] = 1;
            rooms[player_loc].item = -1;
            printf("You took %s.\n", item_name);
            return;
        }
    }
    printf("You can't take that.\n");
}

void drop(char *item_name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (!strcmp(item_name, items[i].name) && player_inventory[i]) {
            rooms[player_loc].item = i;
            player_inventory[i] = 0;
            printf("You dropped %s.\n", item_name);
            return;
        }
    }
    printf("You don't have that.\n");
}

void use(char *item_name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (!strcmp(item_name, items[i].name) && player_inventory[i]) {
            printf("%s\n", items[i].description);
            return;
        }
    }
    printf("You don't have that.\n");
}

int main() {
    // Add rooms
    add_room("Foyer", "You are in the foyer of a large house.", 1, 2, 3, -1, -1);
    add_room("Living Room", "You are in a large living room.", -1, 0, -1, 4, -1);
    add_room("Kitchen", "You are in a large kitchen.", -1, 0, -1, 5, -1);
    add_room("Dining Room", "You are in a large dining room.", 0, -1, -1, 6, -1);
    add_room("Bedroom", "You are in a large bedroom.", 0, -1, -1, 7, -1);
    add_room("Bathroom", "You are in a large bathroom.", -1, -1, -1, 8, -1);

    // Add items
    add_item("Key", "A small, golden key.");
    add_item("Sword", "A sharp, steel sword.");
    add_item("Potion", "A small, red potion.");
    add_item("Book", "A large, leather-bound book.");
    add_item("Map", "A small, torn map.");

    // Start game
    print_room();
    while (1) {
        char input[80];
        printf("> ");
        gets(input);
        if (!strcmp(input, "quit")) {
            break;
        } else if (!strcmp(input, "look")) {
            print_room();
        } else if (!strncmp(input, "go ", 3)) {
            move(input + 3);
        } else if (!strncmp(input, "take ", 5)) {
            take(input + 5);
        } else if (!strncmp(input, "drop ", 5)) {
            drop(input + 5);
        } else if (!strncmp(input, "use ", 4)) {
            use(input + 4);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}