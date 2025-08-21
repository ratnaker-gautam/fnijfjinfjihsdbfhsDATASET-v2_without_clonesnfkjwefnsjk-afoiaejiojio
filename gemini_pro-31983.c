//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// List of rooms in the haunted house
char *rooms[] = {"Hallway", "Library", "Dining Room", "Kitchen", "Master Bedroom", "Guest Bedroom", "Attic"};

// List of events that can occur in each room
char *events[][3] = {
    // Hallway
    {"Footsteps behind you", "A cold breeze brushes past you", "You hear a creaking sound"},
    // Library
    {"The books on the shelves begin to shake", "You hear a whisper from the shadows", "A book falls off a shelf"},
    // Dining Room
    {"The chandelier sways back and forth", "You hear a clinking sound coming from the kitchen", "A plate falls off the table"},
    // Kitchen
    {"You see a shadow moving in the pantry", "The faucet turns on by itself", "You hear a pot boiling on the stove"},
    // Master Bedroom
    {"The curtains blow open and shut", "You hear a voice calling your name", "The bed sheets rustle as if someone is sleeping in them"},
    // Guest Bedroom
    {"The door opens and closes on its own", "You hear a child laughing in the closet", "A toy falls off the dresser"},
    // Attic
    {"You hear a scratching sound in the walls", "You see a cobwebbed doll in the corner", "The stairs creak as if someone is climbing them"}
};

// Function to simulate the haunted house
void hauntedHouse() {
    // Get a random room
    int roomIndex = rand() % 7;
    char *room = rooms[roomIndex];

    // Get a random event
    int eventIndex = rand() % 3;
    char *event = events[roomIndex][eventIndex];

    // Print the room and event
    printf("You are in the %s.\n", room);
    printf("%s\n", event);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the haunted house 10 times
    for (int i = 0; i < 10; i++) {
        hauntedHouse();
    }

    return 0;
}