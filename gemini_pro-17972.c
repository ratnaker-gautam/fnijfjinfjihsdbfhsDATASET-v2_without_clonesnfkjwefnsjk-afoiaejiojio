//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible events that can occur in the haunted house
#define NUM_EVENTS 5
char *events[] = {
    "You hear a creaking sound coming from the attic.",
    "You see a shadowy figure moving in the corner of your eye.",
    "You feel a cold chill run down your spine.",
    "You hear a whisper that says your name.",
    "You see a door open and close on its own."
};

// Define the possible rooms in the haunted house
#define NUM_ROOMS 4
char *rooms[] = {
    "The living room",
    "The dining room",
    "The kitchen",
    "The attic"
};

// Define the player's current location in the haunted house
int current_room = 0;

// Define the player's current health
int health = 100;

// Define the main game loop
void game_loop() {
    // Get the current time
    time_t t;
    time(&t);

    // Seed the random number generator with the current time
    srand(t);

    // Loop until the player's health reaches 0
    while (health > 0) {
        // Get a random event
        int event_index = rand() % NUM_EVENTS;

        // Get a random room
        int room_index = rand() % NUM_ROOMS;

        // Print the event and the room
        printf("%s in %s\n", events[event_index], rooms[room_index]);

        // If the event is a creaking sound, decrease the player's health
        if (event_index == 0) {
            health -= 10;
        }

        // If the event is a shadowy figure, decrease the player's health
        if (event_index == 1) {
            health -= 10;
        }

        // If the event is a cold chill, decrease the player's health
        if (event_index == 2) {
            health -= 10;
        }

        // If the event is a whisper, decrease the player's health
        if (event_index == 3) {
            health -= 10;
        }

        // If the event is a door opening and closing, change the player's room
        if (event_index == 4) {
            current_room = room_index;
        }

        // Print the player's current health
        printf("Your health is %d\n", health);

        // If the player's health is 0, print a game over message
        if (health == 0) {
            printf("Game over!\n");
        }
    }
}

// Define the main function
int main() {
    // Seed the random number generator with the current time
    time_t t;
    time(&t);
    srand(t);

    // Start the game loop
    game_loop();

    return 0;
}