//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: complete
/* Haunted House Simulator */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10

// Define a struct to represent a room in the haunted house
struct Room {
    int id;
    int hasGhost;
    int hasTreasure;
    int hasPitfall;
};

// Define a struct to represent a player in the game
struct Player {
    int health;
    int treasure;
    int room;
};

// Define a function to initialize the haunted house
void init_house(struct Room rooms[], int num_rooms) {
    srand(time(NULL));
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].id = i;
        rooms[i].hasGhost = rand() % 2;
        rooms[i].hasTreasure = rand() % 2;
        rooms[i].hasPitfall = rand() % 2;
    }
}

// Define a function to print the status of the player
void print_player(struct Player player) {
    printf("Health: %d\n", player.health);
    printf("Treasure: %d\n", player.treasure);
    printf("Room: %d\n", player.room);
}

// Define a function to print the status of the haunted house
void print_house(struct Room rooms[], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room %d:\n", rooms[i].id);
        printf("  Has ghost: %s\n", rooms[i].hasGhost ? "Yes" : "No");
        printf("  Has treasure: %s\n", rooms[i].hasTreasure ? "Yes" : "No");
        printf("  Has pitfall: %s\n", rooms[i].hasPitfall ? "Yes" : "No");
    }
}

// Define a function to move the player to a new room
void move_player(struct Player *player, struct Room rooms[], int num_rooms) {
    int new_room = rand() % num_rooms;
    player->room = new_room;
    printf("Moved to room %d\n", new_room);
}

// Define a function to encounter a ghost in the current room
void encounter_ghost(struct Player *player) {
    player->health -= 10;
    printf("Oh no, a ghost appeared!\n");
}

// Define a function to find treasure in the current room
void find_treasure(struct Player *player) {
    player->treasure += 10;
    printf("Found treasure!\n");
}

// Define a function to fall into a pitfall in the current room
void fall_into_pitfall(struct Player *player) {
    player->health -= 20;
    printf("Fell into a pitfall!\n");
}

int main() {
    struct Room rooms[NUM_ROOMS];
    struct Player player;
    player.health = 100;
    player.treasure = 0;
    player.room = 0;

    // Initialize the haunted house
    init_house(rooms, NUM_ROOMS);

    // Print the status of the player and the haunted house
    print_player(player);
    print_house(rooms, NUM_ROOMS);

    // Play the game
    while (player.health > 0 && player.treasure < 100) {
        // Move the player to a new room
        move_player(&player, rooms, NUM_ROOMS);

        // Encounter a ghost in the current room
        if (rooms[player.room].hasGhost) {
            encounter_ghost(&player);
        }

        // Find treasure in the current room
        if (rooms[player.room].hasTreasure) {
            find_treasure(&player);
        }

        // Fall into a pitfall in the current room
        if (rooms[player.room].hasPitfall) {
            fall_into_pitfall(&player);
        }

        // Print the status of the player and the haunted house
        print_player(player);
        print_house(rooms, NUM_ROOMS);
    }

    // Print the final status of the player and the haunted house
    print_player(player);
    print_house(rooms, NUM_ROOMS);

    return 0;
}