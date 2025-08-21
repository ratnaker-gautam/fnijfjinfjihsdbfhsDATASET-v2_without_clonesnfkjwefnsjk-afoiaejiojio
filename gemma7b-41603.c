//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int location[2];
    int movement_direction;
    int timer;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].location[0] = -1;
        ghosts[i].location[1] = -1;
        ghosts[i].movement_direction = 0;
        ghosts[i].timer = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].timer > 0) {
            ghosts[i].timer--;
        } else {
            switch (ghosts[i].movement_direction) {
                case 0:
                    ghosts[i].location[0]--;
                    ghosts[i].location[1]++;
                    break;
                case 1:
                    ghosts[i].location[0]++;
                    ghosts[i].location[1]++;
                    break;
                case 2:
                    ghosts[i].location[0]++;
                    ghosts[i].location[1]--;
                    break;
                case 3:
                    ghosts[i].location[0]--;
                    ghosts[i].location[1]--;
                    break;
            }
            ghosts[i].timer = 5;
        }
    }
}

void displayGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] != '\0') {
            printf("Ghost: %s\n", ghosts[i].name);
            printf("Location: (%d, %d)\n", ghosts[i].location[0], ghosts[i].location[1]);
            printf("Movement direction: %d\n", ghosts[i].movement_direction);
            printf("Timer: %d\n", ghosts[i].timer);
            printf("\n");
        }
    }
}

int main() {
    initializeGhosts();

    for (int i = 0; i < 10; i++) {
        moveGhosts();
        displayGhosts();
    }

    return 0;
}