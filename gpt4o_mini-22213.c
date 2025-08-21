//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROOMS 5
#define MAX_CHOICE 3

typedef struct {
    char name[30];
    char description[256];
} Room;

typedef struct {
    char eventDescription[256];
    void (*eventFunction)(void);
} Event;

void encounterGhost() {
    printf("Oh no! A ghost appears! You must run!\n");
}

void findTreasure() {
    printf("You've found a hidden treasure chest! You gain 50 points!\n");
}

void nothingHappens() {
    printf("Nothing happens in this room. It feels eerily quiet...\n");
}

Room rooms[NUM_ROOMS] = {
    {"Entrance Hall", "You stand in a dusty entrance hall. Shadows loom in the corners."},
    {"Living Room", "The living room is filled with cobwebs and old furniture."},
    {"Kitchen", "The kitchen smells like decay. There's an ominous presence."},
    {"Library", "Books are scattered everywhere. You can hear whispering."},
    {"Basement", "The basement is dark and cold. You feel something watching you."},
};

Event events[NUM_ROOMS] = {
    {"You encounter a ghost!", encounterGhost},
    {"You find a hidden treasure!", findTreasure},
    {"You're alone, nothing happens.", nothingHappens},
};

void displayRoom(Room room) {
    printf("Room: %s\n", room.name);
    printf("%s\n", room.description);
}

void simulateHauntedHouse() {
    int currentRoom = 0;
    int score = 0;
    char choice[MAX_CHOICE];

    srand(time(NULL)); // Initialize random seed

    while (currentRoom < NUM_ROOMS) {
        displayRoom(rooms[currentRoom]);
        
        int eventIndex = rand() % 3; // Random event or nothing
        printf("%s\n", events[eventIndex].eventDescription);
        events[eventIndex].eventFunction();

        printf("Your score: %d\n", score);
        printf("Do you want to (1) move to next room, or (2) exit the game? ");
        fgets(choice, MAX_CHOICE, stdin);

        if (choice[0] == '1') {
            currentRoom++;
        } else if (choice[0] == '2') {
            printf("Exiting the haunted house...\n");
            break;
        } else {
            printf("Invalid choice! Please enter 1 to continue or 2 to exit.\n");
        }
        printf("\n");
    }
    
    if (currentRoom == NUM_ROOMS) {
        printf("You've explored the entire haunted house! Your final score: %d\n", score);
    }
}

int main() {
    printf("Welcome to the Haunted House Simulator!\n");
    simulateHauntedHouse();
    return 0;
}