//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int active;
    int sound_id;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].active = 0;
    }
}

void activateGhost(int ghost_num) {
    ghosts[ghost_num].active = 1;
}

void generateSounds() {
    // Play spooky sounds
}

int main() {

    initializeGhosts();

    // Randomly activate ghosts
    activateGhost(rand() % MAX_GHOSTS);

    // Generate sounds
    generateSounds();

    // Display ghostly presence
    printf("A cold wind whispers secrets through the halls...\n");
    printf("You hear a distant moan... \n");
    printf("Suddenly, a door swings open...\n");

    // Pause for dramatic effect
    sleep(2);

    // Play ghostly sound
    generateSounds();

    // Display ghostly presence
    printf("A cold wind whispers secrets through the halls...\n");
    printf("You hear footsteps approaching... \n");
    printf("Suddenly, a door swings open...\n");

    // Pause for dramatic effect
    sleep(2);

    // End the simulation
    printf("The ghostly presence fades... \n");
    printf("You are safe... for now... \n");

    return 0;
}