//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rooms in the haunted house
#define NUM_ROOMS 5

// Define the number of possible events that can occur in each room
#define NUM_EVENTS 4

// Define the possible events that can occur in each room
enum {
    EVENT_NOTHING,
    EVENT_GHOST,
    EVENT_BAT,
    EVENT_SPIDER
};

// Define the structure for each room in the haunted house
typedef struct {
    char name[20];
    int event;
} Room;

// Define the haunted house
Room hauntedHouse[NUM_ROOMS] = {
    {"Foyer", EVENT_NOTHING},
    {"Living Room", EVENT_NOTHING},
    {"Kitchen", EVENT_NOTHING},
    {"Bedroom", EVENT_NOTHING},
    {"Basement", EVENT_NOTHING}
};

// Define the possible events that can occur in each room
char *eventDescriptions[NUM_EVENTS] = {
    "Nothing happened.",
    "A ghostly apparition appeared before you!",
    "A bat flew past your head!",
    "A spider crawled across your path!"
};

// Function to generate a random event for a given room
int generateEvent(int roomIndex) {
    return rand() % NUM_EVENTS;
}

// Function to print the description of a given event
void printEventDescription(int event) {
    printf("%s\n", eventDescriptions[event]);
}

// Function to simulate the haunted house experience
void hauntedHouseSimulator() {
    srand(time(NULL));

    // Loop through each room in the haunted house
    for (int i = 0; i < NUM_ROOMS; i++) {
        // Generate a random event for the current room
        int event = generateEvent(i);

        // Print the description of the event
        printEventDescription(event);

        // Wait for the user to press Enter before moving on to the next room
        printf("Press Enter to continue...\n");
        getchar();
    }
}

int main() {
    hauntedHouseSimulator();

    return 0;
}