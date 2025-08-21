//GPT-4o-mini DATASET v1.0 Category: Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

// Struct for holding item's information
typedef struct {
    char name[20];
    int is_found;
} Item;

// Struct for holding room's information
typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
} Room;

// Function to initialize rooms and items
void init_rooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(rooms[i].description, "You are in room %d. It's dark and eerie.", i + 1);
        for (int j = 0; j < MAX_ITEMS; j++) {
            sprintf(rooms[i].items[j].name, "Magic Item %d", j + 1);
            rooms[i].items[j].is_found = 0;
        }
    }
}

// Function to display the current room
void display_room(Room *room) {
    printf("\n%s\n", room->description);
    printf("Items in this room:\n");
    for (int j = 0; j < MAX_ITEMS; j++) {
        if (!room->items[j].is_found) {
            printf("- %s\n", room->items[j].name);
        }
    }
}

// Function to find a random item
void find_random_item(Room *room) {
    srand(time(NULL));
    int item_index = rand() % MAX_ITEMS;
    if (!room->items[item_index].is_found) {
        printf("Surprise! You found a %s!\n", room->items[item_index].name);
        room->items[item_index].is_found = 1;
    } else {
        printf("Empty! No new surprises here...\n");
    }
}

// Main game loop
int main() {
    Room rooms[MAX_ROOMS];
    char command[20];
    int current_room = 0;

    init_rooms(rooms);

    printf("Welcome to the Dungeon Adventure!\n");
    printf("You must find all the magical items to escape. Type 'look' to examine your surroundings, or 'exit' to leave!\n");

    while (1) {
        display_room(&rooms[current_room]);
        printf("What do you want to do? ");
        scanf("%s", command);

        // Surprising command actions
        if (strcmp(command, "look") == 0) {
            find_random_item(&rooms[current_room]);
        } else if (strcmp(command, "next") == 0) {
            current_room = (current_room + 1) % MAX_ROOMS;
            printf("You moved to the next room.\n");
        } else if (strcmp(command, "prev") == 0) {
            current_room = (current_room - 1 + MAX_ROOMS) % MAX_ROOMS;
            printf("You moved to the previous room.\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("You have bravely escaped the dungeon! Goodbye!\n");
            break;
        } else {
            printf("Surprising choice! The command '%s' is unknown in this realm.\n", command);
        }

        // Check for a cheeky surprise
        if (rand() % 10 < 2) { 
            printf("Suddenly, a ghost appears! It's friendly and offers you a tip!\n");
            printf("Ghost: 'Don't forget to explore every corner!'\n");
        }
    }

    return 0;
}