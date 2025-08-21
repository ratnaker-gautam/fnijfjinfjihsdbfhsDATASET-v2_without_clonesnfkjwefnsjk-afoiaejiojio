//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 5

void enterRoom(int roomNumber);
void hauntedHouse();

const char *rooms[ROOMS] = {
    "The Dusty Attic",
    "The Creepy Basement",
    "The Mysterious Library",
    "The Haunted Kitchen",
    "The Dark Hallway"
};

const char *events[] = {
    "You found a ghost! It vanishes before your eyes.",
    "A strange noise echoes around you.",
    "You discover an old, dusty book.",
    "A cold breeze brushes past you.",
    "You encounter a locked door."
};

int main() {
    srand(time(NULL)); // Seed for randomness
    hauntedHouse();
    return 0;
}

void hauntedHouse() {
    int roomNumber;
    printf("Welcome to the Haunted House!\n");
    printf("You will explore different rooms to uncover secrets.\n");

    for (roomNumber = 0; roomNumber < ROOMS; roomNumber++) {
        enterRoom(roomNumber);
        printf("Press Enter to continue...\n");
        getchar(); // Wait for user to press Enter
    }

    printf("Thank you for visiting the Haunted House! Good luck!\n");
}

void enterRoom(int roomNumber) {
    printf("\nYou have entered: %s\n", rooms[roomNumber]);
    printf("%s\n", events[rand() % (sizeof(events) / sizeof(events[0]))]);
    if (roomNumber == ROOMS - 1) {
        printf("You've reached the end of your journey in the Haunted House!\n");
    }
}