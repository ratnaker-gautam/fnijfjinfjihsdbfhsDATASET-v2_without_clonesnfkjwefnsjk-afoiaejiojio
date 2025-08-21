//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char name[30];
    char description[100];
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    Room *current_room;
} Player;

void initialize_rooms(Room *rooms) {
    // Room 1
    strcpy(rooms[0].name, "Cavern Entrance");
    strcpy(rooms[0].description, "A dark, damp cave entrance. The sound of dripping water echoes through the cavern.");
    rooms[0].item_count = 2;
    strcpy(rooms[0].items[0].name, "Torch");
    strcpy(rooms[0].items[0].description, "A flickering flame that can illuminate dark places.");
    strcpy(rooms[0].items[1].name, "Map");
    strcpy(rooms[0].items[1].description, "A tattered map showing the layout of the cave.");

    // Room 2
    strcpy(rooms[1].name, "Hall of Echoes");
    strcpy(rooms[1].description, "This hall amplifies even the slightest sound. You feel as though you are being watched.");
    rooms[1].item_count = 1;
    strcpy(rooms[1].items[0].name, "Ancient Scroll");
    strcpy(rooms[1].items[0].description, "A scroll that hints at treasures hidden deeper in the cave.");

    // Room 3
    strcpy(rooms[2].name, "Treasure Chamber");
    strcpy(rooms[2].description, "The walls shimmer with glinting gold and jewels scattered across the floor.");
    rooms[2].item_count = 0; // No items in this room
}

void display_room(Player *player) {
    printf("\nYou are in: %s\n", player->current_room->name);
    printf("%s\n", player->current_room->description);
    if (player->current_room->item_count > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < player->current_room->item_count; i++) {
            printf("- %s: %s\n", player->current_room->items[i].name, player->current_room->items[i].description);
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void take_item(Player *player, char *item_name) {
    for (int i = 0; i < player->current_room->item_count; i++) {
        if (strcmp(player->current_room->items[i].name, item_name) == 0) {
            printf("You have taken the %s.\n", item_name);
            // Remove item from room
            for (int j = i; j < player->current_room->item_count - 1; j++) {
                player->current_room->items[j] = player->current_room->items[j + 1];
            }
            player->current_room->item_count--;
            return;
        }
    }
    printf("There is no such item in this room.\n");
}

void parse_command(Player *player, char *command) {
    if (strcmp(command, "look") == 0) {
        display_room(player);
    } else if (strncmp(command, "take ", 5) == 0) {
        take_item(player, command + 5);
    } else {
        printf("Unknown command!\n");
    }
}

int main() {
    Room rooms[3];
    initialize_rooms(rooms);

    Player player;
    player.current_room = &rooms[0];

    char command[MAX_COMMAND_LENGTH];
    printf("Welcome to the Cavern of Secrets!\n");
    while (1) {
        printf("What do you want to do? ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing! Farewell!\n");
            break;
        }
        parse_command(&player, command);
    }

    return 0;
}