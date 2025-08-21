//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5

const char *rooms[NUM_ROOMS] = {
    "You are in a dusty library. The shelves creak as you approach.",
    "You enter a dark bedroom. The bed appears to have someone lying beneath.",
    "You find yourself in a kitchen filled with the smell of rotten food.",
    "You are in a hallway lined with portraits whose eyes seem to follow you.",
    "You step into a garden, but the flowers wither as you walk by."
};

const char *events[NUM_ROOMS] = {
    "A ghostly figure whispers your name.",
    "The bed suddenly shakes! Something is under it!",
    "You hear laughter echoing from the fridge.",
    "A portrait shifts its gaze, and the eyes glow ominously.",
    "The plants seem alive and reach towards you."
};

void displayRoom(int roomIndex) {
    printf("\nRoom %d: %s\n", roomIndex + 1, rooms[roomIndex]);
    printf("Event: %s\n", events[roomIndex]);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    int currentRoom = 0;
    char choice;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You will move through a series of rooms filled with eerie events.\n");
    
    while (1) {
        displayRoom(currentRoom);

        printf("\nDo you want to (N)ext room, (R)evisit this room, or (E)xit? ");
        choice = getchar();
        getchar(); // Consume the newline character

        if (choice == 'N' || choice == 'n') {
            currentRoom = (currentRoom + 1) % NUM_ROOMS; // Move to next room
            if (rand() % 2 == 0) { // Potentially change the event
                int newRoom = rand() % NUM_ROOMS;
                if (newRoom != currentRoom) {
                    currentRoom = newRoom;
                    printf("The house has shifted! You've entered a new room unexpectedly.\n");
                }
            }
        } else if (choice == 'R' || choice == 'r') {
            printf("You revisit the same room, but it feels a little different...\n");
            // Potentially change event just when revisiting
            int newEventIndex = rand() % NUM_ROOMS;
            events[currentRoom] = events[newEventIndex]; // Change event to a random new event
        } else if (choice == 'E' || choice == 'e') {
            printf("You choose to exit the haunted house. Perhaps next time...\n");
            break;
        } else {
            printf("Invalid choice! Please select N, R, or E.\n");
        }
    }
    
    return 0;
}