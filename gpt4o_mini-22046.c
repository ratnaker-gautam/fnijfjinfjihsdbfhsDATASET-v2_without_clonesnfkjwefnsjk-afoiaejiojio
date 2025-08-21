//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct {
    char name[20];
    int value;
} Item;

typedef struct {
    char name[20];
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    char name[20];
    int health;
    Room *current_room;
} Player;

void initialize_rooms(Room *rooms) {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You are in the entrance hall of an old mansion. There's a door to the east and a staircase leading down.");
    rooms[0].item_count = 0;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "You are in a dusty library filled with ancient books. There's a door to the west.");
    rooms[1].item_count = 0;

    strcpy(rooms[2].name, "Basement");
    strcpy(rooms[2].description, "You find yourself in a dark basement. A faint light flickers to the north. There is a door back to the entrance.");
    rooms[2].item_count = 0;
}

void initialize_items(Room *rooms) {
    // Initialize items in the rooms
    strcpy(rooms[0].items[0].name, "Ancient Key");
    rooms[0].items[0].value = 1;
    rooms[0].item_count++;

    strcpy(rooms[1].items[0].name, "Old Book");
    rooms[1].items[0].value = 5;
    rooms[1].item_count++;
}

void print_room_description(Room *room) {
    printf("\nRoom: %s\n", room->name);
    printf("%s\n", room->description);
    if (room->item_count > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < room->item_count; i++) {
            printf("  %s (value: %d)\n", room->items[i].name, room->items[i].value);
        }
    }
}

void move_player(Player *player, Room *rooms, const char *direction) {
    if (strcmp(direction, "east") == 0 && player->current_room == &rooms[0]) {
        player->current_room = &rooms[1];
    } else if (strcmp(direction, "west") == 0 && player->current_room == &rooms[1]) {
        player->current_room = &rooms[0];
    } else if (strcmp(direction, "down") == 0 && player->current_room == &rooms[0]) {
        player->current_room = &rooms[2];
    } else if (strcmp(direction, "north") == 0 && player->current_room == &rooms[2]) {
        printf("The door is locked!\n");
    } else if (strcmp(direction, "back") == 0 && player->current_room == &rooms[2]) {
        player->current_room = &rooms[0];
    } else {
        printf("You can't go that way!\n");
    }
}

void pick_item(Player *player, Room *room, const char *item_name) {
    for (int i = 0; i < room->item_count; i++) {
        if (strcmp(room->items[i].name, item_name) == 0) {
            printf("You picked up: %s\n", room->items[i].name);
            room->item_count--;
            for (int j = i; j < room->item_count; j++) {
                room->items[j] = room->items[j + 1];
            }
            return;
        }
    }
    printf("Item not found!\n");
}

int main() {
    Room rooms[3];
    Player player;

    // Initialize player and rooms
    strcpy(player.name, "Hero");
    player.health = 100;
    player.current_room = &rooms[0];

    initialize_rooms(rooms);
    initialize_items(rooms);

    char command[20];
    int playing = 1;

    printf("Welcome to the Mansion Adventure!\n");
    printf("Commands: move <direction>, pick <item>, look, quit\n");

    while (playing) {
        print_room_description(player.current_room);
        printf("\nWhat will you do? ");
        scanf("%s", command);

        if (strcmp(command, "look") == 0) {
            print_room_description(player.current_room);
        } else if (strncmp(command, "move", 4) == 0) {
            char direction[10];
            sscanf(command + 5, "%s", direction);
            move_player(&player, rooms, direction);
        } else if (strncmp(command, "pick", 4) == 0) {
            char item_name[20];
            sscanf(command + 5, "%s", item_name);
            pick_item(&player, player.current_room, item_name);
        } else if (strcmp(command, "quit") == 0) {
            playing = 0;
            printf("Thanks for playing!\n");
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}