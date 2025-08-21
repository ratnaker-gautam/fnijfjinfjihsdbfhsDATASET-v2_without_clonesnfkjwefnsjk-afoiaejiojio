//GPT-4o-mini DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 3
#define ROOM_DESC_LENGTH 100

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[ROOM_DESC_LENGTH];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int current_room;
    Item inventory[MAX_ITEMS];
    int inventory_count;
} Player;

void initialize_game(Player *player) {
    // Room descriptions
    strcpy(player->rooms[0].description, "You are in a dark cave. You see a glowing stone.");
    strcpy(player->rooms[1].description, "You are in an enchanted forest. You see a magical herb.");
    strcpy(player->rooms[2].description, "You are at a mysterious lake. You see a beautiful shell.");

    // Room items
    strcpy(player->rooms[0].items[0].name, "Glowing Stone");
    player->rooms[0].item_count = 1;

    strcpy(player->rooms[1].items[0].name, "Magical Herb");
    player->rooms[1].item_count = 1;

    strcpy(player->rooms[2].items[0].name, "Beautiful Shell");
    player->rooms[2].item_count = 1;

    player->current_room = 0;
    player->inventory_count = 0;
}

void print_room_description(Player *player) {
    printf("%s\n", player->rooms[player->current_room].description);
    if (player->rooms[player->current_room].item_count > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < player->rooms[player->current_room].item_count; ++i) {
            printf(" - %s\n", player->rooms[player->current_room].items[i].name);
        }
    } else {
        printf("There are no items here.\n");
    }
}

void collect_item(Player *player) {
    Room *current_room = &player->rooms[player->current_room];
    if (current_room->item_count > 0) {
        strcpy(player->inventory[player->inventory_count].name, current_room->items[0].name);
        player->inventory_count++;
        current_room->item_count = 0; // Remove the item after collecting
        printf("You have collected: %s\n", player->inventory[player->inventory_count - 1].name);
    } else {
        printf("There are no items to collect in this room.\n");
    }
}

void list_inventory(Player *player) {
    if (player->inventory_count == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("You have the following items in your inventory:\n");
        for (int i = 0; i < player->inventory_count; ++i) {
            printf(" - %s\n", player->inventory[i].name);
        }
    }
}

void navigate_rooms(Player *player) {
    int choice;
    printf("Which room would you like to go to? (0: Cave, 1: Forest, 2: Lake) or -1 to exit: ");
    scanf("%d", &choice);
    if (choice >= 0 && choice < MAX_ROOMS) {
        player->current_room = choice;
    } else if (choice == -1) {
        printf("Exiting the game. Thanks for playing!\n");
        exit(0);
    } else {
        printf("Invalid room choice. Please try again.\n");
    }
}

void play_game(Player *player) {
    while (1) {
        print_room_description(player);
        printf("What would you like to do?\n");
        printf("1. Collect Item\n");
        printf("2. List Inventory\n");
        printf("3. Navigate Rooms\n");
        printf("4. Exit Game\n");
        printf("Enter your choice: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                collect_item(player);
                break;
            case 2:
                list_inventory(player);
                break;
            case 3:
                navigate_rooms(player);
                break;
            case 4:
                printf("Exiting the game. Thanks for playing!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    Player player;
    initialize_game(&player);
    play_game(&player);
    return 0;
}