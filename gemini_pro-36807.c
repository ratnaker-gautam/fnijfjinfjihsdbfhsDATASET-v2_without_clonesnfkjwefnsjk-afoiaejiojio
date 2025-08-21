//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the player struct
typedef struct player {
    char name[20];
    int health;
    int attack;
    int defense;
} player;

// Define the room struct
typedef struct room {
    char name[20];
    char description[80];
    struct room *north;
    struct room *south;
    struct room *east;
    struct room *west;
} room;

// Define the item struct
typedef struct item {
    char name[20];
    char description[80];
    int effect;
} item;

// Create the player
player player1;

// Create the rooms
room room1;
room room2;
room room3;
room room4;

// Create the items
item item1;
item item2;
item item3;

// Initialize the game
void init_game() {
    // Initialize the player
    strcpy(player1.name, "Player 1");
    player1.health = 100;
    player1.attack = 10;
    player1.defense = 5;

    // Initialize the rooms
    strcpy(room1.name, "Room 1");
    strcpy(room1.description, "This is the first room.");
    room1.north = &room2;
    room1.south = NULL;
    room1.east = &room3;
    room1.west = NULL;

    strcpy(room2.name, "Room 2");
    strcpy(room2.description, "This is the second room.");
    room2.north = NULL;
    room2.south = &room1;
    room2.east = &room4;
    room2.west = NULL;

    strcpy(room3.name, "Room 3");
    strcpy(room3.description, "This is the third room.");
    room3.north = NULL;
    room3.south = NULL;
    room3.east = NULL;
    room3.west = &room1;

    strcpy(room4.name, "Room 4");
    strcpy(room4.description, "This is the fourth room.");
    room4.north = NULL;
    room4.south = NULL;
    room4.east = NULL;
    room4.west = &room2;

    // Initialize the items
    strcpy(item1.name, "Item 1");
    strcpy(item1.description, "This is the first item.");
    item1.effect = 10;

    strcpy(item2.name, "Item 2");
    strcpy(item2.description, "This is the second item.");
    item2.effect = 20;

    strcpy(item3.name, "Item 3");
    strcpy(item3.description, "This is the third item.");
    item3.effect = 30;
}

// Print the game intro
void print_intro() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("Your goal is to find the treasure chest and escape the dungeon.\n");
    printf("You will encounter monsters and obstacles along the way.\n");
    printf("Good luck!\n");
}

// Print the player's stats
void print_player_stats() {
    printf("Name: %s\n", player1.name);
    printf("Health: %d\n", player1.health);
    printf("Attack: %d\n", player1.attack);
    printf("Defense: %d\n", player1.defense);
}

// Print the room description
void print_room_description(room *room) {
    printf("%s\n", room->description);
}

// Get the player's input
char *get_input() {
    char *input = malloc(20);
    scanf("%s", input);
    return input;
}

// Move the player
void move_player(room *room, char *direction) {
    if (strcmp(direction, "north") == 0) {
        if (room->north != NULL) {
            room = room->north;
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(direction, "south") == 0) {
        if (room->south != NULL) {
            room = room->south;
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(direction, "east") == 0) {
        if (room->east != NULL) {
            room = room->east;
        } else {
            printf("You cannot go that way.\n");
        }
    } else if (strcmp(direction, "west") == 0) {
        if (room->west != NULL) {
            room = room->west;
        } else {
            printf("You cannot go that way.\n");
        }
    }
}

// Check if the player has won
int check_win() {
    if (player1.health <= 0) {
        return 0;
    } else if (player1.health >= 100) {
        return 1;
    } else {
        return 2;
    }
}

// Main game loop
int main() {
    // Initialize the game
    init_game();

    // Print the game intro
    print_intro();

    // Print the player's stats
    print_player_stats();

    // Print the room description
    print_room_description(&room1);

    // Main game loop
    while (1) {
        // Get the player's input
        char *input = get_input();

        // Move the player
        move_player(&room1, input);

        // Check if the player has won
        int win = check_win();

        // Print the game over message
        if (win == 0) {
            printf("Game over! You died.\n");
            break;
        } else if (win == 1) {
            printf("Congratulations! You won the game.\n");
            break;
        }

        // Print the player's stats
        print_player_stats();

        // Print the room description
        print_room_description(&room1);
    }

    return 0;
}