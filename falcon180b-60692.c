//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of rooms in the haunted house
#define MAX_ROOMS 10

// Define the structure of a room
typedef struct {
    char name[50];
    int is_haunted;
    int has_ghost;
    int has_treasure;
} Room;

// Initialize the haunted house with random rooms
void init_house(Room rooms[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].is_haunted = rand() % 2;
        rooms[i].has_ghost = rand() % 2;
        rooms[i].has_treasure = rand() % 2;
        sprintf(rooms[i].name, "Room %d", i + 1);
    }
}

// Print the current state of a room
void print_room(const Room *room) {
    printf("Name: %s\n", room->name);
    printf("Is haunted: %s\n", room->is_haunted? "Yes" : "No");
    printf("Has ghost: %s\n", room->has_ghost? "Yes" : "No");
    printf("Has treasure: %s\n", room->has_treasure? "Yes" : "No");
}

// Move the player to a different room
void move_player(Room rooms[], int current_room, int new_room) {
    if (new_room >= 0 && new_room < MAX_ROOMS) {
        current_room = new_room;
        printf("You have moved to Room %d.\n", current_room + 1);
    } else {
        printf("Invalid room number.\n");
    }
}

// Main function for the haunted house simulator
int main() {
    // Initialize the haunted house
    Room house[MAX_ROOMS];
    init_house(house);

    // Set the player's initial position
    int current_room = 0;

    // Main loop for the game
    while (1) {
        // Print the current room
        print_room(&house[current_room]);

        // Ask the player what they want to do
        char action;
        printf("What do you want to do? ");
        scanf(" %c", &action);

        // Handle the player's action
        switch (action) {
        case'm':
            // Ask the player which room they want to move to
            int new_room;
            printf("Enter the room number: ");
            scanf("%d", &new_room);
            move_player(house, current_room, new_room);
            break;
        case 'q':
            // Quit the game
            exit(0);
        default:
            // Invalid action
            printf("Invalid action.\n");
        }
    }

    return 0;
}