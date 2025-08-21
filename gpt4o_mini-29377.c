//GPT-4o-mini DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

// Structure to represent a room
typedef struct {
    char name[50];
    char description[255];
    int item_count;
    char items[MAX_ITEMS][50];
} Room;

// Structure to represent the player
typedef struct {
    char name[50];
    Room *current_room;
} Player;

// Function to initialize rooms
void initialize_rooms(Room *rooms) {
    strcpy(rooms[0].name, "Hall");
    strcpy(rooms[0].description, "You are in the hall. There are doors to the kitchen and the living room.");
    rooms[0].item_count = 2;
    strcpy(rooms[0].items[0], "key");
    strcpy(rooms[0].items[1], "map");

    strcpy(rooms[1].name, "Kitchen");
    strcpy(rooms[1].description, "You are in the kitchen. The smell of food lingers. There's a door back to the hall.");
    rooms[1].item_count = 1;
    strcpy(rooms[1].items[0], "knife");

    strcpy(rooms[2].name, "Living Room");
    strcpy(rooms[2].description, "You are in the living room. There's a comfortable couch and a coffee table. You can return to the hall.");
    rooms[2].item_count = 1;
    strcpy(rooms[2].items[0], "remote");

    strcpy(rooms[3].name, "Bedroom");
    strcpy(rooms[3].description, "You are in the bedroom. It's cozy. You can go back to the hall.");
    rooms[3].item_count = 0;

    strcpy(rooms[4].name, "Bathroom");
    strcpy(rooms[4].description, "You are in the bathroom. There is a strange noise coming from behind the shower curtain.");
    rooms[4].item_count = 0;
}

// Function to show room description
void show_room_description(Room *room) {
    printf("\nYou are in the %s.\n", room->name);
    printf("%s\n", room->description);
    
    if (room->item_count > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < room->item_count; i++) {
            printf("- %s\n", room->items[i]);
        }
    }
}

// Function for player to move to a new room
Room *move_to_room(Room *rooms, int current_room, int direction) {
    if (direction == 0 && current_room != 0) return &rooms[current_room - 1]; // Up
    if (direction == 1 && current_room != 2) return &rooms[current_room + 1]; // Down
    return &rooms[current_room]; // Stay in the same room
}

// Function for the game loop
void game_loop(Player *player, Room *rooms) {
    char input[100];
    int current_room = 0;

    while (1) {
        show_room_description(&rooms[current_room]);
        printf("\nWhat would you like to do? (move 'up/down', 'quit', 'take <item>')\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        if (strcmp(input, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        }
        else if (strcmp(input, "move up") == 0) {
            current_room = move_to_room(rooms, current_room, 0) - rooms;
        }
        else if (strcmp(input, "move down") == 0) {
            current_room = move_to_room(rooms, current_room, 1) - rooms;
        }
        else if (strncmp(input, "take ", 5) == 0) {
            char item[50];
            sscanf(input + 5, "%s", item);
            for (int i = 0; i < rooms[current_room].item_count; i++) {
                if (strcmp(rooms[current_room].items[i], item) == 0) {
                    printf("You took the %s.\n", item);
                    // Remove item from room
                    for (int j = i; j < rooms[current_room].item_count - 1; j++) {
                        strcpy(rooms[current_room].items[j], rooms[current_room].items[j + 1]);
                    }
                    rooms[current_room].item_count--;
                    break;
                }
            }
        }
        else {
            printf("I don't understand that command.\n");
        }
    }
}

// Main function
int main() {
    Room rooms[MAX_ROOMS];
    Player player;

    printf("Welcome to the Adventure Game!\n");
    printf("Please enter your name: ");
    fgets(player.name, sizeof(player.name), stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline

    initialize_rooms(rooms);
    player.current_room = &rooms[0];

    game_loop(&player, rooms);
    return 0;
}