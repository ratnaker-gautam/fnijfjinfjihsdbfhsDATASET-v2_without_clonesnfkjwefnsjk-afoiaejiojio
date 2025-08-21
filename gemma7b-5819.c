//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int location[2];
    int movement[2];
    int sound;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].location[0] = -1;
        ghosts[i].location[1] = -1;
        ghosts[i].movement[0] = -1;
        ghosts[i].movement[1] = -1;
        ghosts[i].sound = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        int x = ghosts[i].location[0];
        int y = ghosts[i].location[1];

        switch (ghosts[i].movement[0]) {
            case 0:
                x++;
                break;
            case 1:
                x--;
                break;
            case 2:
                y++;
                break;
            case 3:
                y--;
                break;
        }

        switch (ghosts[i].movement[1]) {
            case 0:
                x++;
                break;
            case 1:
                x--;
                break;
            case 2:
                y++;
                break;
            case 3:
                y--;
                break;
        }

        ghosts[i].location[0] = x;
        ghosts[i].location[1] = y;
    }
}

void makeSounds() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].sound) {
            printf("SOUND: %s\n", ghosts[i].name);
        }
    }
}

int main() {
    initGhosts();
    moveGhosts();
    makeSounds();

    return 0;
}