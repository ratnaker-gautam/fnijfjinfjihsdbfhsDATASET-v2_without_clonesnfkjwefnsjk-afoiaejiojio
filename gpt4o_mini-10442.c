//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESC 255
#define MAX_ITEMS 10

typedef struct {
    char name[30];
    char description[MAX_DESC];
    int is_taken;
} Item;

typedef struct {
    char name[30];
    char description[MAX_DESC];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    int current_room;
} Player;

void init_rooms(Room rooms[]) {
    strcpy(rooms[0].name, "Forest");
    strcpy(rooms[0].description, "A dense forest full of tall trees. The light barely reaches the ground.");
    strcpy(rooms[0].items[0].name, "Stick");
    strcpy(rooms[0].items[0].description, "A simple stick, might be useful.");
    rooms[0].items[0].is_taken = 0;
    rooms[0].item_count = 1;

    strcpy(rooms[1].name, "Cave");
    strcpy(rooms[1].description, "A dark cave with echoes of distant sounds. You feel an unease.");
    strcpy(rooms[1].items[0].name, "Torch");
    strcpy(rooms[1].items[0].description, "A lit torch, it flickers threateningly.");
    rooms[1].items[0].is_taken = 0;
    rooms[1].item_count = 1;

    strcpy(rooms[2].name, "Village");
    strcpy(rooms[2].description, "A small village buzzing with activity. The scent of food wafts through the air.");
    strcpy(rooms[2].items[0].name, "Food");
    strcpy(rooms[2].items[0].description, "A hearty meal. It nourishes the body and soul.");
    rooms[2].items[0].is_taken = 0;
    rooms[2].item_count = 1;
}

void print_room(Room room) {
    printf("\nYou are in the %s.\n\n", room.name);
    printf("%s\n", room.description);
    if (room.item_count > 0) {
        printf("You see:\n");
        for (int i = 0; i < room.item_count; i++) {
            if (!room.items[i].is_taken) {
                printf("- %s: %s\n", room.items[i].name, room.items[i].description);
            }
        }
    }
}

void take_item(Room *room, Player *player) {
    char item_name[30];
    printf("Which item would you like to take? ");
    scanf("%s", item_name);
    for (int i = 0; i < room->item_count; i++) {
        if (strcmp(room->items[i].name, item_name) == 0 && !room->items[i].is_taken) {
            room->items[i].is_taken = 1;
            printf("You took the %s.\n", room->items[i].name);
            return;
        }
    }
    printf("Item not found or already taken.\n");
}

void explore(Player *player, Room rooms[]) {
    char command[30];
    while (1) {
        print_room(rooms[player->current_room]);
        printf("What would you like to do? (explore/take/exit) ");
        scanf("%s", command);
        
        if (strcmp(command, "explore") == 0) {
            // For simplicity, moving between rooms statically
            player->current_room = (player->current_room + 1) % 3; // Cycle through 3 rooms
        } else if (strcmp(command, "take") == 0) {
            take_item(&rooms[player->current_room], player);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the adventure. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    Room rooms[3];
    Player player = {0}; // Start in the first room

    init_rooms(rooms);
    printf("Welcome to the Adventure Game!\n");
    explore(&player, rooms);

    return 0;
}