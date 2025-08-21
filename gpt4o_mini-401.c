//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5
#define NAME_LENGTH 30

// Room structure
typedef struct {
    char name[NAME_LENGTH];
    char description[256];
    int has_item;
} Room;

// Item structure
typedef struct {
    char name[NAME_LENGTH];
} Item;

// Player structure
typedef struct {
    char name[NAME_LENGTH];
    Room *current_room;
    Item inventory[MAX_ITEMS];
    int item_count;
} Player;

// Function prototypes
void initialize_rooms(Room rooms[]);
void initialize_player(Player *player, Room rooms[]);
void print_room_info(Player *player);
void handle_action(Player *player, char *action);
int find_item_in_inventory(Player *player, char *item_name);
void print_inventory(Player *player);

int main() {
    Room rooms[MAX_ROOMS];
    Player player;
    char action[50];

    srand(time(NULL));  // Seed for randomness
    initialize_rooms(rooms);
    initialize_player(&player, rooms);

    printf("You wake up in a dimly lit room. Type 'help' for available actions.\n");

    while (1) {
        print_room_info(&player);
        printf("What do you want to do? ");
        fgets(action, sizeof(action), stdin);
        action[strcspn(action, "\n")] = 0;  // Remove newline character

        // Handle actions
        handle_action(&player, action);
        
        // Example exit condition
        if (strcmp(action, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        }
    }

    return 0;
}

// Initialize room data
void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].name, "The Living Room");
    strcpy(rooms[0].description, "You are in a cozy living room with a fireplace.");
    rooms[0].has_item = 1;  // Room has an item

    strcpy(rooms[1].name, "The Kitchen");
    strcpy(rooms[1].description, "You smell something delicious in the kitchen.");
    rooms[1].has_item = 0;

    strcpy(rooms[2].name, "The Bedroom");
    strcpy(rooms[2].description, "The bedroom is cluttered with books and clothes.");
    rooms[2].has_item = 1;

    strcpy(rooms[3].name, "The Bathroom");
    strcpy(rooms[3].description, "It's a small bathroom with a mysterious mirror.");
    rooms[3].has_item = 1;

    strcpy(rooms[4].name, "The Basement");
    strcpy(rooms[4].description, "A dark and eerie basement. You should be careful!");
    rooms[4].has_item = 0; 
}

// Initialize player data
void initialize_player(Player *player, Room rooms[]) {
    printf("Enter your name: ");
    fgets(player->name, sizeof(player->name), stdin);
    player->name[strcspn(player->name, "\n")] = 0;  // Remove newline character
    player->current_room = &rooms[0];  // Start in the living room
    player->item_count = 0;  // No items at start
}

// Print current room information
void print_room_info(Player *player) {
    printf("\n--- %s ---\n", player->current_room->name);
    printf("%s\n", player->current_room->description);
    
    if (player->current_room->has_item) {
        printf("There is an item here!\n");
    } else {
        printf("The room is empty.\n");
    }

    print_inventory(player);
}

// Handle player's actions
void handle_action(Player *player, char *action) {
    if (strcmp(action, "look") == 0) {
        printf("You look around the room...\n");
    } else if (strcmp(action, "take") == 0) {
        if (player->current_room->has_item) {
            strcpy(player->inventory[player->item_count].name, "Mystery Item");
            player->item_count++;
            player->current_room->has_item = 0;  // Item taken
            printf("You picked up a Mystery Item!\n");
        } else {
            printf("There is nothing to take here.\n");
        }
    } else if (strcmp(action, "inventory") == 0) {
        print_inventory(player);
    } else if (strcmp(action, "exit") == 0) {
        printf("Exiting the game...\n");
    } else {
        printf("I don't understand that command.\n");
    }
}

// Print player's inventory
void print_inventory(Player *player) {
    if (player->item_count == 0) {
        printf("You have no items in your inventory.\n");
    } else {
        printf("You have the following items:\n");
        for (int i = 0; i < player->item_count; i++) {
            printf("- %s\n", player->inventory[i].name);
        }
    }
}