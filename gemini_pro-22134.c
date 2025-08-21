//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible rooms and their descriptions
char *rooms[] = {
    "a dark and dusty attic",
    "a creepy old library",
    "a dimly lit hallway",
    "a spooky living room",
    "a blood-stained bathroom",
    "a secret dungeon"
};

// Define the possible events and their descriptions
char *events[] = {
    "You hear a noise in the shadows.",
    "You see a ghostly figure floating in the air.",
    "You feel a cold hand on your shoulder.",
    "You hear a scream coming from down the hall.",
    "You find a hidden door behind a bookcase."
};

// Define the player's starting room and health
int room = 0;
int health = 100;

// Function to print the game introduction
void printIntro() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are about to enter a haunted house filled with spooky surprises.\n");
    printf("Your goal is to explore the house and survive the night.\n");
    printf("Good luck!\n\n");
}

// Function to print the current room description
void printRoom() {
    printf("You are in %s.\n", rooms[room]);
}

// Function to handle player input
void handleInput() {
    char input;

    printf("What do you want to do?\n");
    printf("1. Move to a different room\n");
    printf("2. Investigate something\n");
    printf("3. Quit\n");

    scanf(" %c", &input);

    switch (input) {
        case '1':
            moveRoom();
            break;
        case '2':
            investigate();
            break;
        case '3':
            exit(0);
            break;
        default:
            printf("Invalid input.\n");
            break;
    }
}

// Function to move the player to a different room
void moveRoom() {
    int newRoom;

    printf("Which room do you want to move to?\n");
    for (int i = 0; i < 6; i++) {
        printf("%d. %s\n", i + 1, rooms[i]);
    }

    scanf(" %d", &newRoom);

    if (newRoom < 1 || newRoom > 6) {
        printf("Invalid room number.\n");
    } else {
        room = newRoom - 1;
    }
}

// Function to investigate something in the current room
void investigate() {
    int event;

    printf("What do you want to investigate?\n");
    for (int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, events[i]);
    }

    scanf(" %d", &event);

    if (event < 1 || event > 5) {
        printf("Invalid event number.\n");
    } else {
        handleEvent(event);
    }
}

// Function to handle a specific event
void handleEvent(int event) {
    switch (event) {
        case 1:
            printf("You hear a noise in the shadows.\n");
            break;
        case 2:
            printf("You see a ghostly figure floating in the air.\n");
            break;
        case 3:
            printf("You feel a cold hand on your shoulder.\n");
            break;
        case 4:
            printf("You hear a scream coming from down the hall.\n");
            break;
        case 5:
            printf("You find a hidden door behind a bookcase.\n");
            break;
    }
}

// Function to check if the player is still alive
int isAlive() {
    return health > 0;
}

// Main game loop
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the game introduction
    printIntro();

    // Game loop
    while (isAlive()) {
        // Print the current room description
        printRoom();

        // Handle player input
        handleInput();
    }

    // Print the game over message
    printf("Game over!\n");

    return 0;
}