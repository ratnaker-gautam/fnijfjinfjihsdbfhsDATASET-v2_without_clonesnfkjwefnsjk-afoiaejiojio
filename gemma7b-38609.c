//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int haunt_level;
    int location_x;
    int location_y;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Billy Bob", 3, 10, 10},
    {"Sally Sue", 2, 15, 15},
    {"Jimmy Jim", 1, 20, 20},
    {"Mary Mom", 4, 10, 20},
    {"Tommy Tom", 2, 15, 10}
};

int main() {
    srand(time(NULL));

    // Randomly choose a ghost to haunt
    int ghost_index = rand() % MAX_GHOULS;

    // Create a haunted house
    int house_x = ghosts[ghost_index].location_x;
    int house_y = ghosts[ghost_index].location_y;

    // Display the haunted house
    printf("You are in a haunted house at (%d, %d).\n", house_x, house_y);

    // Listen for the ghost's presence
    char sound = ' ';
    while (sound != 'q') {
        // Hear the ghost's footsteps
        sound = getchar();

        // If the ghost is present, say hello
        if (sound == ghosts[ghost_index].haunt_level) {
            printf("The ghost says hello!\n");
        }
    }

    // Leave the haunted house
    printf("You have escaped the haunted house!\n");

    return 0;
}