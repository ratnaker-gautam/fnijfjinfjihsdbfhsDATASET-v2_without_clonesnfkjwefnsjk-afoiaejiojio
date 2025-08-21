//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
// Haunted House Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 5

// Enums for the different rooms in the haunted house
enum Room {
    ENTRANCE,
    LIVING_ROOM,
    KITCHEN,
    BATHROOM,
    BEDROOM,
    GARDEN,
    BASEMENT
};

// Struct for keeping track of the players and their positions
struct Player {
    int id;
    int health;
    int room;
    int item;
};

// Function to generate a random number between 0 and 100
int random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to check if the player is in a haunted room
int is_haunted(struct Player player) {
    if (player.room == LIVING_ROOM || player.room == KITCHEN || player.room == BEDROOM) {
        return 1;
    }
    return 0;
}

// Function to check if the player has a ghost-catching item
int has_item(struct Player player) {
    if (player.item == 1) {
        return 1;
    }
    return 0;
}

// Function to move the player to a new room
void move_player(struct Player *player, int direction) {
    if (direction == 1) {
        player->room++;
    } else {
        player->room--;
    }
}

// Function to add or remove health from the player
void update_health(struct Player *player, int amount) {
    player->health += amount;
}

// Function to print the current state of the player
void print_player(struct Player player) {
    printf("Player %d is in room %d with %d health and a %s\n", player.id, player.room, player.health, (player.item == 1 ? "ghost-catching item" : "no item"));
}

// Function to print the current state of the haunted house
void print_house(struct Player *players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        print_player(players[i]);
    }
}

// Function to simulate a turn for all players
void turn(struct Player *players, int num_players) {
    // Check if any players are in haunted rooms
    for (int i = 0; i < num_players; i++) {
        if (is_haunted(players[i])) {
            // If so, reduce their health
            update_health(&players[i], -1);
            printf("Player %d is in a haunted room and loses 1 health\n", players[i].id);
        }
    }

    // Check if any players have ghost-catching items
    for (int i = 0; i < num_players; i++) {
        if (has_item(players[i])) {
            // If so, move them to a random room
            move_player(&players[i], random_number(1, 100) % 2);
            printf("Player %d has a ghost-catching item and moves to room %d\n", players[i].id, players[i].room);
        }
    }

    // Print the current state of the players
    print_house(players, num_players);
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the players
    struct Player players[MAX_PLAYERS] = {
        {1, 10, LIVING_ROOM, 0},
        {2, 10, KITCHEN, 0},
        {3, 10, BATHROOM, 0},
        {4, 10, BEDROOM, 0},
        {5, 10, GARDEN, 0}
    };

    // Simulate the game
    int num_players = 5;
    for (int i = 0; i < 10; i++) {
        turn(players, num_players);
    }

    // Print the final state of the players
    print_house(players, num_players);

    return 0;
}