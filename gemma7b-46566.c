//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10
#define GHOUL_SPEED 5

typedef struct Ghost {
    char name[20];
    int health;
    int location[2];
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].health = 100;
        ghosts[i].location[0] = -1;
        ghosts[i].location[1] = -1;
    }
}

void moveGhosts() {
    time_t t = time(NULL);
    srand(t);

    for (int i = 0; i < MAX_GHOULS; i++) {
        int x = rand() % 5;
        int y = rand() % 5;

        ghosts[i].location[0] = x;
        ghosts[i].location[1] = y;
    }
}

void interactWithGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].location[0] == 0 && ghosts[i].location[1] == 0) {
            printf("You hear a whisper in your ear... '%s'\n", ghosts[i].name);
        } else if (ghosts[i].location[0] == 1 && ghosts[i].location[1] == 0) {
            printf("You feel a cold hand brush against your back...\n");
        } else if (ghosts[i].location[0] == 2 && ghosts[i].location[1] == 0) {
            printf("You hear a ghostly moan... '%s'\n", ghosts[i].name);
        } else if (ghosts[i].location[0] == 3 && ghosts[i].location[1] == 0) {
            printf("You see a ghostly figure standing in the hallway...\n");
        } else if (ghosts[i].location[0] == 4 && ghosts[i].location[1] == 0) {
            printf("You feel a wave of cold air blow over you...\n");
        }
    }
}

int main() {
    initializeGhosts();
    moveGhosts();
    interactWithGhosts();

    return 0;
}