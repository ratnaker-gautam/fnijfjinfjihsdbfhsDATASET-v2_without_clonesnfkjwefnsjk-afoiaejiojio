//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int attack_power;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Alice", 1, 100, 20},
    {"Bob", 2, 80, 15},
    {"Charlie", 3, 60, 10},
    {"Diana", 4, 40, 5},
    {"Edward", 5, 20, 2}
};

int main() {
    srand(time(NULL));
    int i, j, ghost_num, room_num;

    printf("Welcome to the Haunted House Simulator!\n");

    // Create a loop to simulate the haunted house
    for (i = 0; i < MAX_GHOSTS; i++) {
        // Get the ghost's number and room number
        ghost_num = ghosts[i].room;
        room_num = rand() % 5 + 1;

        // Check if the ghost is in the room
        if (ghost_num == room_num) {
            // The ghost is in the room, so the player hears its scream
            printf("BOO!\n");

            // Attack the player
            ghosts[i].health -= rand() % ghosts[i].attack_power;

            // If the ghost's health is 0, it dies
            if (ghosts[i].health == 0) {
                printf("The ghost has been defeated!\n");
            }
        }
    }

    // The player has survived the haunted house
    printf("You have survived the haunted house!\n");

    return 0;
}