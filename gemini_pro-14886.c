//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 10

typedef struct {
    char name[20];
    char description[80];
    int north;
    int south;
    int east;
    int west;
    int item;
} room;

typedef struct {
    char name[20];
    char description[80];
    int takeable;
} item;

room rooms[MAX_ROOMS];
item items[MAX_ITEMS];

int player_room = 0;
int player_inventory[MAX_ITEMS];

void print_room() {
    printf("%s\n", rooms[player_room].description);
    if (rooms[player_room].north != -1) printf("To the north, you see %s.\n", rooms[rooms[player_room].north].name);
    if (rooms[player_room].south != -1) printf("To the south, you see %s.\n", rooms[rooms[player_room].south].name);
    if (rooms[player_room].east != -1) printf("To the east, you see %s.\n", rooms[rooms[player_room].east].name);
    if (rooms[player_room].west != -1) printf("To the west, you see %s.\n", rooms[rooms[player_room].west].name);
    if (rooms[player_room].item != -1) printf("You see %s here.\n", items[rooms[player_room].item].name);
}

void take_item(int item_index) {
    if (items[item_index].takeable == 1) {
        player_inventory[item_index] = 1;
        rooms[player_room].item = -1;
        printf("You take the %s.\n", items[item_index].name);
    } else {
        printf("You can't take that.\n");
    }
}

int main() {
    // Initialize rooms
    strcpy(rooms[0].name, "Foyer");
    strcpy(rooms[0].description, "You are in the foyer of a large house. There is a door to the north, a door to the east, and a door to the west.");
    rooms[0].north = 1;
    rooms[0].east = 2;
    rooms[0].west = 3;
    rooms[0].item = -1;

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You are in the living room. There is a door to the south, a door to the east, and a door to the west.");
    rooms[1].south = 0;
    rooms[1].east = 4;
    rooms[1].west = 5;
    rooms[1].item = -1;

    strcpy(rooms[2].name, "Dining Room");
    strcpy(rooms[2].description, "You are in the dining room. There is a door to the west.");
    rooms[2].west = 0;
    rooms[2].item = -1;

    strcpy(rooms[3].name, "Kitchen");
    strcpy(rooms[3].description, "You are in the kitchen. There is a door to the east.");
    rooms[3].east = 0;
    rooms[3].item = 6;

    strcpy(rooms[4].name, "Library");
    strcpy(rooms[4].description, "You are in the library. There is a door to the west.");
    rooms[4].west = 1;
    rooms[4].item = 7;

    strcpy(rooms[5].name, "Study");
    strcpy(rooms[5].description, "You are in the study. There is a door to the east.");
    rooms[5].east = 1;
    rooms[5].item = 8;

    // Initialize items
    strcpy(items[0].name, "Sword");
    strcpy(items[0].description, "A sharp, double-edged sword.");
    items[0].takeable = 1;

    strcpy(items[1].name, "Shield");
    strcpy(items[1].description, "A large, wooden shield.");
    items[1].takeable = 1;

    strcpy(items[2].name, "Key");
    strcpy(items[2].description, "A small, golden key.");
    items[2].takeable = 1;

    strcpy(items[3].name, "Potion");
    strcpy(items[3].description, "A small, red potion.");
    items[3].takeable = 1;

    strcpy(items[4].name, "Book");
    strcpy(items[4].description, "A large, leather-bound book.");
    items[4].takeable = 1;

    strcpy(items[5].name, "Scroll");
    strcpy(items[5].description, "A long, parchment scroll.");
    items[5].takeable = 1;

    strcpy(items[6].name, "Knife");
    strcpy(items[6].description, "A small, sharp knife.");
    items[6].takeable = 1;

    strcpy(items[7].name, "Map");
    strcpy(items[7].description, "A large, detailed map.");
    items[7].takeable = 1;

    strcpy(items[8].name, "Compass");
    strcpy(items[8].description, "A small, brass compass.");
    items[8].takeable = 1;

    // Game loop
    while (1) {
        print_room();
        printf("> ");
        char input[80];
        fgets(input, 80, stdin);
        if (strncmp(input, "north", 5) == 0) {
            if (rooms[player_room].north != -1) {
                player_room = rooms[player_room].north;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strncmp(input, "south", 5) == 0) {
            if (rooms[player_room].south != -1) {
                player_room = rooms[player_room].south;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strncmp(input, "east", 4) == 0) {
            if (rooms[player_room].east != -1) {
                player_room = rooms[player_room].east;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strncmp(input, "west", 4) == 0) {
            if (rooms[player_room].west != -1) {
                player_room = rooms[player_room].west;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strncmp(input, "take", 4) == 0) {
            if (rooms[player_room].item != -1) {
                take_item(rooms[player_room].item);
            } else {
                printf("There's nothing here to take.\n");
            }
        } else if (strncmp(input, "quit", 4) == 0) {
            break;
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}