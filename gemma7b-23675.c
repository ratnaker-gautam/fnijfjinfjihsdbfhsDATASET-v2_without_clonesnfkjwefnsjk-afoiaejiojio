//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int room_num;
    int spooky_level;
    int active;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].active = 0;
    }
}

void activateGhost(int num) {
    ghosts[num].active = 1;
}

void simulateHauntedHouse() {
    initializeGhosts();

    // Randomly activate ghosts
    for (int i = 0; i < MAX_GHOULS; i++) {
        activateGhost(rand() % MAX_GHOULS);
    }

    // Simulate ghostly activity
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].active) {
            switch (ghosts[i].spooky_level) {
                case 1:
                    printf("You hear a shuffling noise.\n");
                    break;
                case 2:
                    printf("You see a flickering light.\n");
                    break;
                case 3:
                    printf("You feel a cold hand brush against your skin.\n");
                    break;
                case 4:
                    printf("You hear a voice whispering your name.\n");
                    break;
                case 5:
                    printf("You see a ghostly figure hovering over you.\n");
                    break;
            }
        }
    }
}

int main() {
    simulateHauntedHouse();

    return 0;
}