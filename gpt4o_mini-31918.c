//GPT-4o-mini DATASET v1.0 Category: Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[20];
    int is_found;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    char name[20];
    Room *current_room;
} Player;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark room. There is a door to the north.");
    rooms[0].item_count = 1;
    strcpy(rooms[0].items[0].name, "torch");
    rooms[0].items[0].is_found = 0;

    strcpy(rooms[1].description, "You enter a room filled with treasure. There's a door to the south.");
    rooms[1].item_count = 2;
    strcpy(rooms[1].items[0].name, "gold coin");
    rooms[1].items[0].is_found = 0;
    strcpy(rooms[1].items[1].name, "crown");
    rooms[1].items[1].is_found = 0;

    strcpy(rooms[2].description, "This room has walls covered in strange symbols. There's a door to the south.");
    rooms[2].item_count = 1;
    strcpy(rooms[2].items[0].name, "amulet");
    rooms[2].items[0].is_found = 0;

    strcpy(rooms[3].description, "You find yourself in a hallway with flickering torches. There's a door to the north and south.");
    rooms[3].item_count = 0;

    strcpy(rooms[4].description, "You've entered the room of the dragon. It is very dark and dangerous here. There's a door to the north.");
    rooms[4].item_count = 0; // No items here
}

void print_room(Room room) {
    printf("%s\n", room.description);
    for (int i = 0; i < room.item_count; i++) {
        if (!room.items[i].is_found) {
            printf("You see a %s here.\n", room.items[i].name);
        }
    }
}

void print_inventory(Player player) {
    printf("Items in your inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (player.current_room->items[i].is_found) {
            printf("- %s\n", player.current_room->items[i].name);
        }
    }
}

void find_item(Player *player, const char *item_name) {
    for (int i = 0; i < player->current_room->item_count; i++) {
        if (strcmp(player->current_room->items[i].name, item_name) == 0 && !player->current_room->items[i].is_found) {
            player->current_room->items[i].is_found = 1; // Mark item as found
            printf("You have picked up a %s!\n", item_name);
            return;
        }
    }
    printf("There's no %s here!\n", item_name);
}

void move_player(Player *player, int room_index, Room rooms[]) {
    if (room_index >= 0 && room_index < MAX_ROOMS) {
        player->current_room = &rooms[room_index];
        print_room(*player->current_room);
    } else {
        printf("You cannot go that way!\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);

    Player player;
    strcpy(player.name, "Adventurer");
    player.current_room = &rooms[0]; // Start in the first room

    char command[50];
    int playing = 1;

    printf("Welcome to the dungeon, %s!\n", player.name);
    print_room(*player.current_room);

    while (playing) {
        printf("\nEnter a command (look, pickup <item>, move <room index>, inventory, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "look", 4) == 0) {
            print_room(*player.current_room);
        } 
        else if (strncmp(command, "pickup ", 7) == 0) {
            find_item(&player, command + 7);
        } 
        else if (strncmp(command, "move ", 5) == 0) {
            int room_index = atoi(command + 5); // Get the room index from the command
            move_player(&player, room_index, rooms);
        } 
        else if (strcmp(command, "inventory") == 0) {
            print_inventory(player);
        } 
        else if (strcmp(command, "exit") == 0) {
            playing = 0;
        } 
        else {
            printf("Invalid command!\n");
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}