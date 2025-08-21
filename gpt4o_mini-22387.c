//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define INVENTORY_SIZE 5

typedef struct Room {
    char description[256];
    struct Room* next_room;
    struct Room* prev_room;
    char item[50];
} Room;

typedef struct Player {
    char name[50];
    int health;
    char inventory[INVENTORY_SIZE][50];
    int item_count;
} Player;

void init_rooms(Room* rooms) {
    strcpy(rooms[0].description, "You are in a dark foyer. There are exits to the left and right.");
    strcpy(rooms[0].item, "Old Key");
    
    strcpy(rooms[1].description, "You enter the eerie living room. An ominous portrait stares at you.");
    strcpy(rooms[1].item, "Mysterious Diary");
    
    strcpy(rooms[2].description, "You find yourself in a cold kitchen. The refrigerator door is ajar.");
    strcpy(rooms[2].item, "Bread Knife");

    strcpy(rooms[3].description, "You've stumbled into a dusty library filled with cobwebs.");
    strcpy(rooms[3].item, "Ancient Book");

    strcpy(rooms[4].description, "You stand before a creepy, dimly lit basement.");
    strcpy(rooms[4].item, "Ghostly Lantern");

    for (int i = 0; i < MAX_ROOMS-1; i++) {
        rooms[i].next_room = &rooms[i+1];
        rooms[i+1].prev_room = &rooms[i];
    }
    rooms[MAX_ROOMS-1].next_room = NULL; // Last room has no next room.
}

void initialize_player(Player* player) {
    printf("Enter your name: ");
    fgets(player->name, sizeof(player->name), stdin);
    player->name[strcspn(player->name, "\n")] = 0; // Remove newline character
    player->health = 100;
    player->item_count = 0;
}

void display_room(Room* room) {
    printf("\nRoom Description: %s\n", room->description);
    if (strlen(room->item) > 0) {
        printf("You see an item: %s\n", room->item);
    }
}

void pick_item(Player* player, Room* room) {
    if (player->item_count < INVENTORY_SIZE && strlen(room->item) > 0) {
        strcpy(player->inventory[player->item_count], room->item);
        player->item_count++;
        printf("You picked up: %s\n", room->item);
        strcpy(room->item, "");  // Remove item from room
    } else if (player->item_count == INVENTORY_SIZE) {
        printf("Your inventory is full!\n");
    } else {
        printf("There's nothing to pick here.\n");
    }
}

void go_to_next_room(Player* player, Room** current_room) {
    if ((*current_room)->next_room != NULL) {
        *current_room = (*current_room)->next_room;
        printf("You move to the next room.\n");
    } else {
        printf("There's no next room!\n");
    }
}

void go_to_prev_room(Player* player, Room** current_room) {
    if ((*current_room)->prev_room != NULL) {
        *current_room = (*current_room)->prev_room;
        printf("You move back to the previous room.\n");
    } else {
        printf("You are already in the starting room!\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Player player;
    Room* current_room = rooms;

    srand(time(NULL)); // Random seed initialization
    init_rooms(rooms);
    initialize_player(&player);

    char choice[10];
    while (player.health > 0) {
        display_room(current_room);
        printf("\nWhat do you want to do? (pick, next, prev, quit): ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline character

        if (strcmp(choice, "pick") == 0) {
            pick_item(&player, current_room);
        } else if (strcmp(choice, "next") == 0) {
            go_to_next_room(&player, &current_room);
        } else if (strcmp(choice, "prev") == 0) {
            go_to_prev_room(&player, &current_room);
        } else if (strcmp(choice, "quit") == 0) {
            printf("Thanks for playing, %s!\n", player.name);
            break;
        } else {
            printf("Unknown command!\n");
        }
    }

    if (player.health <= 0) {
        printf("You succumbed to the horrors of the haunted house.\n");
    }

    return 0;
}