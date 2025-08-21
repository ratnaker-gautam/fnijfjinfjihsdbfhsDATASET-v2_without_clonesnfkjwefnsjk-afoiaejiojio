//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: funny
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

// Just for fun:
#define WAKE_UP_SONG "Wake up, wake up! It's time to rise!\n"
// Let's keep it going for all the caffeine lovers.
#define COFFEE_READY_MSG "Coffee's ready! You've earned it, champ!\n"
#define LIGHT_ON_MSG "Lights on! Now you can see your messy room!\n"
#define LIGHT_OFF_MSG "Lights off! Time to sleep the mess away!\n"
#define MUSIC_PLAY_MSG "Playing your favorite song! Let the vibes flow!\n"
#define MUSIC_STOP_MSG "Music stopped. Talk to the wall now.\n"

// Dummy states
bool coffeeReady = false;
bool lightsOn = false;
bool musicPlaying = false;

// function prototypes
void wakeUpRoutine();
void coffeeMachine();
void toggleLights();
void toggleMusic();
void listenToCommands();

int main() {
    printf("Welcome to the Silly Smart Home Automation System!\n");
    while (true) {
        listenToCommands(); // listen for your silly commands
    }
    return 0;
}

void listenToCommands() {
    char command[50];
    printf("What's your command, oh mighty human? ");
    fgets(command, sizeof(command), stdin);

    // Remove newline character if present
    command[strcspn(command, "\n")] = 0;

    // Check the command
    if (strcmp(command, "wake up") == 0) {
        wakeUpRoutine();
    } else if (strcmp(command, "coffee") == 0) {
        coffeeMachine();
    } else if (strcmp(command, "lights on") == 0) {
        toggleLights();
    } else if (strcmp(command, "lights off") == 0) {
        toggleLights();
    } else if (strcmp(command, "play music") == 0) {
        toggleMusic();
    } else if (strcmp(command, "stop music") == 0) {
        toggleMusic();
    } else if (strcmp(command, "shutdown") == 0) {
        printf("Shutting down, but I’ll still be here next time to judge you!\n");
        exit(0);
    } else {
        printf("Command not recognized. Try again, you human genius!\n");
    }
}

void wakeUpRoutine() {
    printf(WAKE_UP_SONG);
    printf("Did you sleep well? I'll make your day brighter!\n");
}

void coffeeMachine() {
    coffeeReady = !coffeeReady; // Toggle coffee readiness
    if (coffeeReady) {
        printf(COFFEE_READY_MSG);
    } else {
        printf("Looks like you'll have to brew another one; it's on a coffee break!\n");
    }
}

void toggleLights() {
    lightsOn = !lightsOn; // Toggle lights
    if (lightsOn) {
        printf(LIGHT_ON_MSG);
    } else {
        printf(LIGHT_OFF_MSG);
    }
}

void toggleMusic() {
    musicPlaying = !musicPlaying; // Toggle music playing
    if (musicPlaying) {
        printf(MUSIC_PLAY_MSG);
    } else {
        printf(MUSIC_STOP_MSG);
    }
}