//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct Item {
    char name[20];
    int is_taken;
} Item;

typedef struct Room {
    char description[256];
    Item items[MAX_ITEMS];
    int num_items;
    struct Room *next;
} Room;

void init_rooms(Room rooms[]);
void enter_room(Room *room);
void take_item(Room *room);
void show_inventory(Item inventory[], int inventory_count);
void print_welcome();

int main() {
    Room rooms[MAX_ROOMS];
    Item inventory[MAX_ITEMS];
    int inventory_count = 0;
    int current_room_index = 0;
    char command[20];

    print_welcome();
    init_rooms(rooms);

    while (1) {
        enter_room(&rooms[current_room_index]);

        printf("Enter command (explore, take, inventory, exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            current_room_index = (current_room_index + 1) % MAX_ROOMS;
        } else if (strcmp(command, "take") == 0) {
            take_item(&rooms[current_room_index]);
        } else if (strcmp(command, "inventory") == 0) {
            show_inventory(inventory, inventory_count);
        } else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}

void print_welcome() {
    printf("Welcome to the Dungeon Adventure!\n");
    printf("Explore rooms, collect items, and survive!\n");
}

void init_rooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        snprintf(rooms[i].description, sizeof(rooms[i].description),
                 "You are in room %d. A dim light flickers overhead.", i + 1);
        rooms[i].num_items = 0;
        rooms[i].next = (i < MAX_ROOMS - 1) ? &rooms[i + 1] : NULL;

        // Adding items to rooms
        if (i == 0) {
            strcpy(rooms[i].items[0].name, "Ancient Key");
            rooms[i].items[0].is_taken = 0;
            rooms[i].num_items++;
        } else if (i == 1) {
            strcpy(rooms[i].items[0].name, "Magic Potion");
            rooms[i].items[0].is_taken = 0;
            rooms[i].num_items++;
            strcpy(rooms[i].items[1].name, "Mysterious Scroll");
            rooms[i].items[1].is_taken = 0;
            rooms[i].num_items += 2;
        } else if (i == 2) {
            strcpy(rooms[i].items[0].name, "Shiny Gem");
            rooms[i].items[0].is_taken = 0;
            rooms[i].num_items++;
        } else if (i == 3) {
            strcpy(rooms[i].items[0].name, "Enchanted Shield");
            rooms[i].items[0].is_taken = 0;
            rooms[i].num_items++;
        } else if (i == 4) {
            strcpy(rooms[i].items[0].name, "Wizard's Wand");
            rooms[i].items[0].is_taken = 0;
            rooms[i].num_items++;
            strcpy(rooms[i].items[1].name, "Golden Crown");
            rooms[i].items[1].is_taken = 0;
            rooms[i].num_items += 2;
        }
    }
}

void enter_room(Room *room) {
    printf("\n%s\n", room->description);
    for (int i = 0; i < room->num_items; i++) {
        if (!room->items[i].is_taken) {
            printf("There is a %s here.\n", room->items[i].name);
        }
    }
}

void take_item(Room *room) {
    char item_name[20];
    printf("Enter the name of the item to take: ");
    scanf("%s", item_name);
    
    for (int i = 0; i < room->num_items; i++) {
        if (strcmp(room->items[i].name, item_name) == 0 && !room->items[i].is_taken) {
            room->items[i].is_taken = 1;
            printf("You have taken the %s.\n", room->items[i].name);
            return;
        }
    }
    printf("Item not found or already taken.\n");
}

void show_inventory(Item inventory[], int inventory_count) {
    printf("You have the following items:\n");
    for (int i = 0; i < inventory_count; i++) {
        printf("- %s\n", inventory[i].name);
    }
}