//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to create a room
void create_room(char* name, char* description, int x, int y) {
    char* new_room = malloc(sizeof(char) * 100);
    sprintf(new_room, "You are in %s. You can go %s or %s.", name, description, description);
    printf("%s\n", new_room);
    free(new_room);
}

// Function to move the player to a new room
void move_player(char* direction, char* new_room) {
    if (strcmp(direction, "north") == 0) {
        printf("%s\n", new_room);
    } else if (strcmp(direction, "south") == 0) {
        printf("%s\n", new_room);
    } else if (strcmp(direction, "east") == 0) {
        printf("%s\n", new_room);
    } else if (strcmp(direction, "west") == 0) {
        printf("%s\n", new_room);
    } else {
        printf("Invalid direction\n");
    }
}

// Function to handle player input
void handle_input(char* input) {
    if (strcmp(input, "n") == 0) {
        move_player("north", "A new room");
    } else if (strcmp(input, "s") == 0) {
        move_player("south", "A new room");
    } else if (strcmp(input, "e") == 0) {
        move_player("east", "A new room");
    } else if (strcmp(input, "w") == 0) {
        move_player("west", "A new room");
    } else {
        printf("Invalid input\n");
    }
}

// Main function
int main() {
    char* room1 = "The first room";
    char* room2 = "The second room";
    char* room3 = "The third room";
    char* room4 = "The fourth room";

    create_room(room1, "A description of the first room", 0, 0);
    create_room(room2, "A description of the second room", 2, 0);
    create_room(room3, "A description of the third room", 4, 0);
    create_room(room4, "A description of the fourth room", 6, 0);

    char input[100];
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("%s\n", room1);
    while (true) {
        printf("Enter your direction: ");
        fgets(input, sizeof(input), stdin);
        handle_input(input);
    }

    return 0;
}