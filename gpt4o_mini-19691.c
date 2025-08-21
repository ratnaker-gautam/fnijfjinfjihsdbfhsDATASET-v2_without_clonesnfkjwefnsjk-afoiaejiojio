//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BOO_LEVEL 5
#define MAX_ROOMS 10

// Structure representing a room in the haunted house
typedef struct {
    char description[256];
    int booLevel; // Level of spookiness
} Room;

// Function prototypes
void initializeRooms(Room rooms[], int size);
void enterRoom(Room room);
int randomBooLevel();

int main() {
    srand(time(NULL)); // Seed random number generator
    Room hauntedHouse[MAX_ROOMS];

    // Initialize the haunted house rooms
    initializeRooms(hauntedHouse, MAX_ROOMS);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You will explore rooms, trying to survive the spookiness level!\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("\nEntering Room %d...\n", i + 1);
        enterRoom(hauntedHouse[i]);
        
        // Check Boo level, and if it's too high, prompt player to escape
        if (hauntedHouse[i].booLevel > 3) {
            char choice;
            printf("This room is too spooky! Do you want to escape to the next room? (y/n): ");
            scanf(" %c", &choice);
            if (choice != 'y') {
                printf("You decided to stay. Good luck!\n");
                break; // Player chose to stay, exit exploration
            }
        }
    }

    printf("\nThanks for playing! You explored the haunted house and lived to tell the tale!\n");
    return 0;
}

// Function to initialize the rooms with their descriptions and Boo levels
void initializeRooms(Room rooms[], int size) {
    const char *descriptions[] = {
        "A dimly lit corridor with creaking sounds.",
        "A room filled with cobwebs and dusty furniture.",
        "You see shadows lurking in the corners.",
        "The air is cold and you feel chills down your spine.",
        "Strange whispers echo around you.",
        "An old trunk sits in the corner, slightly open.",
        "You hear a loud bang from somewhere beyond the wall.",
        "Flickering lights cast eerie shadows.",
        "A mirror that seems to reflect a different world.",
        "The smell of something rotten fills the air."
    };

    for (int i = 0; i < size; i++) {
        strncpy(rooms[i].description, descriptions[i], sizeof(rooms[i].description));
        rooms[i].booLevel = randomBooLevel();
    }
}

// Function to simulate entering a room
void enterRoom(Room room) {
    printf("%s\n", room.description);
    printf("Boo Level: %d\n", room.booLevel);
}

// Function to generate a random Boo level
int randomBooLevel() {
    return rand() % MAX_BOO_LEVEL + 1; // Boo level between 1 and 5
}