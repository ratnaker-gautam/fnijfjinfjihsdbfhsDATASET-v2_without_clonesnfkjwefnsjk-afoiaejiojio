//GPT-4o-mini DATASET v1.0 Category: Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5
#define MAX_NAME_LENGTH 50
#define MAX_DESC_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

void init_rooms(Room rooms[]) {
    // Initialize rooms with names and descriptions
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "A cold and damp entrance hall, with a flickering torch on the wall.");
    rooms[0].item_count = 0;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "A dusty library filled with ancient books and secrets.");
    rooms[1].item_count = 0;

    strcpy(rooms[2].name, "Armory");
    strcpy(rooms[2].description, "An armory filled with old weapons and armor, echoing the sounds of battles long past.");
    rooms[2].item_count = 0;

    strcpy(rooms[3].name, "Treasure Room");
    strcpy(rooms[3].description, "A glittering room filled with treasures beyond your wildest dreams.");
    rooms[3].item_count = 0;

    strcpy(rooms[4].name, "Dark Chamber");
    strcpy(rooms[4].description, "A dark chamber that sends chills down your spine, where dangers lurk in the shadows.");
    rooms[4].item_count = 0;
}

void add_item_to_room(Room *room, const char *item_name, const char *item_desc) {
    if (room->item_count < MAX_ITEMS) {
        strcpy(room->items[room->item_count].name, item_name);
        strcpy(room->items[room->item_count].description, item_desc);
        room->item_count++;
    }
}

void display_room(const Room *room) {
    printf("You are in: %s\n", room->name);
    printf("%s\n", room->description);
    if (room->item_count > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < room->item_count; i++) {
            printf("- %s: %s\n", room->items[i].name, room->items[i].description);
        }
    } else {
        printf("The room is empty.\n");
    }
}

void play_game() {
    Room rooms[MAX_ROOMS];
    init_rooms(rooms);

    // Adding some items to rooms
    add_item_to_room(&rooms[0], "Ancient Key", "A rusty key covered in strange symbols.");
    add_item_to_room(&rooms[1], "Spell Book", "An ancient spell book with powerful incantations.");
    add_item_to_room(&rooms[2], "Sword of Destiny", "A blessed sword said to defeat darkness.");
    add_item_to_room(&rooms[3], "Golden Crown", "A golden crown adorned with jewels.");
    add_item_to_room(&rooms[4], "Mystery Box", "A box that hums with energy, enticing you to open it.");

    int current_room_index = 0;
    char command[20];

    printf("Welcome to the Dungeon Adventure!\n");

    while (1) {
        display_room(&rooms[current_room_index]);

        printf("Enter command (look, inventory, exit): ");
        scanf("%s", command);

        if (strcmp(command, "look") == 0) {
            // Just redisplay the room
            display_room(&rooms[current_room_index]);
        } else if (strcmp(command, "inventory") == 0) {
            printf("You have no items right now.\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        // Basic room navigation logic (not implemented for simplicity)
        // Here you can add options to move between rooms.
    }
}

int main() {
    srand(time(NULL)); // Seed random generator for future expansions.
    play_game();
    return 0;
}