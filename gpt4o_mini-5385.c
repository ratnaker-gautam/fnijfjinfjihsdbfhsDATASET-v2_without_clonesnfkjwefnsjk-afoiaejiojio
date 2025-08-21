//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    char description[100];
    int is_taken;
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int num_items;
} Room;

void initialize_rooms(Room rooms[]);
void display_room(Room room);
void take_item(Room *room);
void display_inventory(Item inventory[], int num_items);
void interact_with_room(Room *room, Item inventory[], int *inventory_count);

int main() {
    Room rooms[MAX_ROOMS];
    Item inventory[MAX_ITEMS];
    int inventory_count = 0, current_room = 0;
    char choice[10];

    srand(time(NULL));
    initialize_rooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");

    while (1) {
        display_room(rooms[current_room]);
        
        printf("\nWhat would you like to do? (take, inventory, exit) ");
        scanf("%s", choice);

        if (strcmp(choice, "take") == 0) {
            take_item(&rooms[current_room]);
            if (inventory_count > MAX_ITEMS) {
                inventory_count = MAX_ITEMS;
            }
        } else if (strcmp(choice, "inventory") == 0) {
            display_inventory(inventory, inventory_count);
        } else if (strcmp(choice, "exit") == 0) {
            printf("Exiting the Haunted House Simulator. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].name, "Living Room");
    strcpy(rooms[0].description, "A dusty living room full of cobwebs and dim light.");
    strcpy(rooms[0].items[0].name, "Ancient Key");
    strcpy(rooms[0].items[0].description, "An old key that looks like it belongs to a chest.");
    rooms[0].items[0].is_taken = 0;
    rooms[0].num_items = 1;

    strcpy(rooms[1].name, "Kitchen");
    strcpy(rooms[1].description, "A dilapidated kitchen with rotting food and broken utensils.");
    strcpy(rooms[1].items[0].name, "Mysterious Potion");
    strcpy(rooms[1].items[0].description, "A potion that glows faintly with an eerie light.");
    rooms[1].items[0].is_taken = 0;
    rooms[1].num_items = 1;

    strcpy(rooms[2].name, "Library");
    strcpy(rooms[2].description, "Shelves of dusty books fill the room, along with a strange silence.");
    strcpy(rooms[2].items[0].name, "Cursed Book");
    strcpy(rooms[2].items[0].description, "An old book that whispers when you're near.");
    rooms[2].items[0].is_taken = 0;
    rooms[2].num_items = 1;

    strcpy(rooms[3].name, "Basement");
    strcpy(rooms[3].description, "A dark basement filled with strange noises.");
    strcpy(rooms[3].items[0].name, "Ghostly Figure");
    strcpy(rooms[3].items[0].description, "A figure that seems to float, watching you curiously.");
    rooms[3].items[0].is_taken = 0;
    rooms[3].num_items = 1;

    strcpy(rooms[4].name, "Attic");
    strcpy(rooms[4].description, "Dusty and eerily quiet, the attic holds unknown secrets.");
    strcpy(rooms[4].items[0].name, "Old Photo");
    strcpy(rooms[4].items[0].description, "A faded photograph that shows a family long gone.");
    rooms[4].items[0].is_taken = 0;
    rooms[4].num_items = 1;
}

void display_room(Room room) {
    printf("\nYou are in the %s.\n", room.name);
    printf("%s\n", room.description);
    for (int i = 0; i < room.num_items; i++) {
        if (!room.items[i].is_taken) {
            printf("You see a %s: %s\n", room.items[i].name, room.items[i].description);
        }
    }
}

void take_item(Room *room) {
    for (int i = 0; i < room->num_items; i++) {
        if (!room->items[i].is_taken) {
            room->items[i].is_taken = 1;
            printf("You have taken the %s.\n", room->items[i].name);
            return;
        }
    }
    printf("There are no items left to take!\n");
}

void display_inventory(Item inventory[], int num_items) {
    if (num_items == 0) {
        printf("Your inventory is empty.\n");
        return;
    }
    printf("\nYour Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("- %s: %s\n", inventory[i].name, inventory[i].description);
    }
}