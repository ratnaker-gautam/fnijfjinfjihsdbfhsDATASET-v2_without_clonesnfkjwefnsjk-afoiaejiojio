//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rooms in the haunted house
#define NUM_ROOMS 10

// Define the number of possible outcomes for each event
#define NUM_OUTCOMES 6

// Define the possible outcomes for each event
enum {
    NOTHING_HAPPENS = 0,
    SEE_GHOST = 1,
    HEAR_NOISE = 2,
    FEEL_COLD_SPOT = 3,
    SMELL_FUNNY_ODOR = 4,
    FEEL_SLIMY_SUBSTANCE = 5
};

// Define the structure for each room in the haunted house
typedef struct {
    char name[50];
    int event_type;
    int event_outcome;
} Room;

// Function to initialize the haunted house with random events
void initialize_haunted_house(Room rooms[NUM_ROOMS]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].event_type = rand() % NUM_OUTCOMES;
        rooms[i].event_outcome = rand() % NUM_OUTCOMES;
    }
}

// Function to simulate the user walking through the haunted house
void simulate_walkthrough(Room rooms[NUM_ROOMS]) {
    printf("Welcome to the Haunted House!\n");

    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("\nYou enter room %s...\n", rooms[i].name);

        switch (rooms[i].event_type) {
            case SEE_GHOST:
                printf("You see a ghostly figure in the corner of the room!\n");
                break;
            case HEAR_NOISE:
                printf("You hear strange noises coming from the walls!\n");
                break;
            case FEEL_COLD_SPOT:
                printf("You feel a sudden cold spot in the room!\n");
                break;
            case SMELL_FUNNY_ODOR:
                printf("You smell a funny odor in the air!\n");
                break;
            case FEEL_SLIMY_SUBSTANCE:
                printf("You feel a slimy substance on the floor!\n");
                break;
            default:
                printf("Nothing happens.\n");
        }

        if (rooms[i].event_outcome == SEE_GHOST || rooms[i].event_outcome == SMELL_FUNNY_ODOR ||
            rooms[i].event_outcome == FEEL_SLIMY_SUBSTANCE) {
            printf("You feel scared and want to leave the room immediately!\n");
        } else {
            printf("You continue through the room...\n");
        }
    }

    printf("\nYou have successfully made it through the haunted house!\n");
}

int main() {
    Room rooms[NUM_ROOMS];

    initialize_haunted_house(rooms);
    simulate_walkthrough(rooms);

    return 0;
}