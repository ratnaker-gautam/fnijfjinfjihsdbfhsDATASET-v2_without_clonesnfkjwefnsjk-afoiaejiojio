//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_CREATURES 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char *name;
    Position position;
} Creature;

typedef struct {
    int num_creatures;
    Creature creatures[NUM_CREATURES];
} Room;

Room haunted_house[NUM_ROOMS];

void generate_house() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        haunted_house[i].num_creatures = rand() % NUM_CREATURES;

        // Create the creatures in the room
        for (int j = 0; j < haunted_house[i].num_creatures; j++) {
            haunted_house[i].creatures[j].name = malloc(10 * sizeof(char));
            sprintf(haunted_house[i].creatures[j].name, "Creature%d", j);
            haunted_house[i].creatures[j].position.x = rand() % 10;
            haunted_house[i].creatures[j].position.y = rand() % 10;
        }
    }
}

void print_house() {
    // Print the haunted house
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d:\n", i);
        for (int j = 0; j < haunted_house[i].num_creatures; j++) {
            printf("  %s is at (%d, %d)\n", haunted_house[i].creatures[j].name, haunted_house[i].creatures[j].position.x, haunted_house[i].creatures[j].position.y);
        }
    }
}

int main() {
    // Generate the haunted house
    generate_house();

    // Print the haunted house
    print_house();

    return 0;
}