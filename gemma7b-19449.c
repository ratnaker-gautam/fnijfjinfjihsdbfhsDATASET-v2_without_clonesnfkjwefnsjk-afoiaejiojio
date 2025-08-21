//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int spirit_level;
    int active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].active = 0;
    }
}

void activateGhost(int room_num) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].room_num == room_num) {
            ghosts[i].active = 1;
        }
    }
}

void scare(int room_num) {
    printf("Suddenly, you hear a rustling in the halls...\n");
    printf("A cold wind blows through the corridors...\n");
    printf("You feel a presence in the room...\n");
    printf("The hairs on your neck stand on end...\n");
    printf("You hear footsteps approaching...\n");
    printf("Suddenly, a door swings open...\n");
    printf("A ghostly figure appears before you...\n");
    printf("The figure's eyes glow with an eerie light...\n");
    printf("You feel an overwhelming sense of dread...\n");
    printf("The figure whispers your name...\n");
    printf("And then, it fades away...\n");
}

int main() {
    initializeGhosts();

    // Set up the haunted house
    activateGhost(1);
    activateGhost(3);
    activateGhost(5);

    // Simulate the haunted house
    scare(2);

    return 0;
}