//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM_SIZE 20
#define MAX_ROOMS 100
#define MAX_ITEMS 50
#define MAX_PLAYER_LEVEL 20

struct Room {
    char name[MAX_ROOM_SIZE];
    char description[MAX_ROOM_SIZE];
    int north;
    int south;
    int east;
    int west;
    int item[MAX_ITEMS];
};

struct Player {
    char name[MAX_ROOM_SIZE];
    int level;
    int health;
    int experience;
    int gold;
    int inventory[MAX_ITEMS];
};

int main() {
    // Be creative!
    struct Room rooms[MAX_ROOMS];
    struct Player player;

    // Initialize rooms and player
    strcpy(rooms[0].name, "The Starting Room");
    strcpy(rooms[0].description, "You find yourself in a dark and mysterious room. A single light source illuminates the space around you.");
    rooms[0].north = 0;
    rooms[0].south = 1;
    rooms[0].east = 0;
    rooms[0].west = 1;
    rooms[0].item[0] = 10;

    strcpy(player.name, "Hero");
    player.level = 1;
    player.health = 100;
    player.experience = 0;
    player.gold = 0;
    strcpy(player.inventory[0], "Sword");

    // Initialize the dungeon
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].north = -1;
        rooms[i].south = -1;
        rooms[i].east = -1;
        rooms[i].west = -1;
    }

    int current_room = 0;

    // Game loop
    while (1) {
        // Display current room information
        printf("Current room: %s\n", rooms[current_room].name);
        printf("Description: %s\n", rooms[current_room].description);

        // Display player information
        printf("Player: %s\n", player.name);
        printf("Level: %d\n", player.level);
        printf("Health: %d\n", player.health);
        printf("Experience: %d\n", player.experience);
        printf("Gold: %d\n", player.gold);

        // Display inventory
        printf("Inventory:\n");
        for (int i = 0; i < MAX_ITEMS; i++) {
            printf("%s\n", player.inventory[i]);
        }

        // Player input
        char input[100];
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        // Parse player input
        int command = -1;
        int room_number = -1;
        int item_number = -1;

        if (strstr(input, "north")!= NULL) {
            command = 0;
            room_number = rooms[current_room].north;
        } else if (strstr(input, "south")!= NULL) {
            command = 1;
            room_number = rooms[current_room].south;
        } else if (strstr(input, "east")!= NULL) {
            command = 2;
            room_number = rooms[current_room].east;
        } else if (strstr(input, "west")!= NULL) {
            command = 3;
            room_number = rooms[current_room].west;
        } else if (strstr(input, "take")!= NULL) {
            command = 4;
            item_number = atoi(strtok(input, " "));
        } else if (strstr(input, "drop")!= NULL) {
            command = 5;
            item_number = atoi(strtok(input, " "));
        } else if (strstr(input, "quit")!= NULL) {
            command = 6;
        } else {
            printf("Invalid command\n");
            continue;
        }

        // Handle player input
        if (command == 0) {
            // Go north
            current_room = rooms[current_room].north;
        } else if (command == 1) {
            // Go south
            current_room = rooms[current_room].south;
        } else if (command == 2) {
            // Go east
            current_room = rooms[current_room].east;
        } else if (command == 3) {
            // Go west
            current_room = rooms[current_room].west;
        } else if (command == 4) {
            // Take item
            if (item_number < MAX_ITEMS && item_number >= 0) {
                player.inventory[item_number] = rooms[current_room].item[item_number];
            } else {
                printf("Invalid item number\n");
            }
        } else if (command == 5) {
            // Drop item
            if (item_number < MAX_ITEMS && item_number >= 0) {
                rooms[current_room].item[item_number] = player.inventory[item_number];
                player.inventory[item_number] = NULL;
            } else {
                printf("Invalid item number\n");
            }
        } else if (command == 6) {
            // Quit game
            break;
        }
    }

    return 0;
}