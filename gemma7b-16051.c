//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room_num;
    int scare_factor;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Sally", 1, 8},
    {"Jack", 2, 6},
    {"Mary", 3, 7},
    {"Peter", 4, 5},
    {"Anna", 5, 9},
    {"Thomas", 6, 8},
    {"Elizabeth", 7, 6},
    {"George", 8, 7},
    {"Susan", 9, 5},
    {"David", 10, 8}
};

int main() {
    int i, j, num_ghosts, ghost_location, scare_factor, random_num;
    char ghost_name[20];

    printf("Welcome to the Haunted House Simulator!\n");

    // Number of ghosts
    num_ghosts = sizeof(ghosts) / sizeof(Ghost);

    // Randomly select a ghost
    random_num = rand() % num_ghosts;
    ghost_location = ghosts[random_num].room_num;

    // Get the ghost's name
    strcpy(ghost_name, ghosts[random_num].name);

    // Scare factor
    scare_factor = ghosts[random_num].scare_factor;

    // Create a spooky atmosphere
    for (i = 0; i < scare_factor; i++) {
        printf("\n");
        printf("Something sinister is lurking in the halls...");
        sleep(1);
    }

    // Reveal the ghost's name
    printf("\n");
    printf("The ghostly presence is... %s!", ghost_name);

    // Add a dramatic flair
    for (j = 0; j < scare_factor; j++) {
        printf("\n");
        printf("The hairs on your neck stand on end...");
        sleep(1);
    }

    // End the simulation
    printf("\n");
    printf("Thank you for visiting the Haunted House Simulator!\n");

    return 0;
}