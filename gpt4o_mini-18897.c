//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 25

// Struct for Room
typedef struct {
    char description[100];
    int hasGhost;
} Room;

// Function prototypes
void initRooms(Room rooms[], int size);
void enterRoom(Room room);
int randomEvent();

int main() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Prepare yourself for a night of spooky surprises!\n\n");

    Room rooms[MAX_ROOMS];
    initRooms(rooms, MAX_ROOMS);
    
    char playerName[NAME_LENGTH];
    printf("First, what is your name, brave adventurer? ");
    scanf("%s", playerName);
    printf("Welcome, %s! Let the haunted adventure begin!\n", playerName);

    srand(time(0));
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("\n\n--- Entering Room %d ---\n", i + 1);
        enterRoom(rooms[i]);

        if (rooms[i].hasGhost) {
            printf("A ghost appears! %s, what will you do?!\n", playerName);
            int action = randomEvent();
            if (action == 1) {
                printf("%s bravely confronts the ghost and manages to scare it away!\n", playerName);
            } else {
                printf("%s tries to flee, but the ghost catches up!\n", playerName);
                printf("You have been haunted... Game Over.\n");
                break; // Game over if caught.
            }
        } else {
            printf("It's safe here, %{s}! You can rest a bit.\n", playerName);
        }

        char choice;
        printf("Do you want to continue to the next room? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y') {
            printf("Goodbye, %s! Hope to see you again in this haunted house!\n", playerName);
            break;
        }
    }

    printf("Thank you for playing! Come back for more spooky adventures!\n");
    return 0;
}

// Function to initialize the rooms with random ghost presence
void initRooms(Room rooms[], int size) {
    const char *descriptions[] = {
        "A dark and creepy room filled with cobwebs.",
        "A room filled with old paintings whose eyes seem to follow you.",
        "A library with books that whisper secrets when you get close.",
        "A cold room with the sound of chains rattling.",
        "A room filled with broken mirrors reflecting your worst fears.",
        "An attic filled with old toys that look like they might move.",
        "A basement with strange noises coming from the shadows.",
        "A kitchen where the plates rattle as if ghosts are eating.",
        "A cellar filled with barrels that seem to whisper your name.",
        "A guest room that feels like someone is watching you."
    };

    for (int i = 0; i < size; i++) {
        strcpy(rooms[i].description, descriptions[i]);
        rooms[i].hasGhost = rand() % 2; // Randomly assign ghost presence
    }
}

// Function to simulate entering a room and experiencing its description
void enterRoom(Room room) {
    printf("%s\n", room.description);
    if (room.hasGhost) {
        printf("Eek! You sense a ghost lurking in the corner!\n");
    } else {
        printf("Phew! Just a quiet room...\n");
    }
}

// Function to simulate random actions during ghost encounters
int randomEvent() {
    return rand() % 2; // Return 0 or 1 representing different actions
}