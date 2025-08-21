//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Spooky sound effects
const char *SPOOKY_SOUNDS[] = {
    "creaks.wav",
    "footsteps.wav",
    "howls.wav",
    "screams.wav",
    "wind.wav"
};

// Array of spooky messages
const char *SPOOKY_MESSAGES[] = {
    "You hear a faint creaking sound...",
    "You feel a cold breeze on your neck...",
    "You hear footsteps coming from the attic...",
    "You hear a howl in the distance...",
    "You see a shadow move in the corner of your eye..."
};

// Function to play a random spooky sound effect
void play_spooky_sound() {
    // Get a random index into the array of spooky sound effects
    int index = rand() % (sizeof(SPOOKY_SOUNDS) / sizeof(SPOOKY_SOUNDS[0]));

    // Play the sound effect
    system(SPOOKY_SOUNDS[index]);
}

// Function to display a random spooky message
void display_spooky_message() {
    // Get a random index into the array of spooky messages
    int index = rand() % (sizeof(SPOOKY_MESSAGES) / sizeof(SPOOKY_MESSAGES[0]));

    // Display the message
    printf("%s\n", SPOOKY_MESSAGES[index]);
}

// Function to simulate a haunted house
void haunted_house() {
    // Seed the random number generator
    srand(time(NULL));

    // Loop forever
    while (1) {
        // Play a random spooky sound effect
        play_spooky_sound();

        // Display a random spooky message
        display_spooky_message();

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Welcome the user to the haunted house
    printf("Welcome to the haunted house! Press any key to begin.\n");
    getchar();

    // Simulate the haunted house
    haunted_house();

    return 0;
}