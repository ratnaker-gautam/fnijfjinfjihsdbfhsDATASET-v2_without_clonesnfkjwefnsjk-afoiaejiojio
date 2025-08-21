//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int action;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].health = 100;
        ghosts[i].action = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        switch (ghosts[i].action) {
            case 0:
                ghosts[i].room = rand() % 5;
                ghosts[i].action = 1;
                break;
            case 1:
                ghosts[i].health--;
                ghosts[i].action = 0;
                break;
        }
    }
}

void interactWithGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].health <= 0) {
            printf("Ghost %s has been defeated!\n", ghosts[i].name);
        } else {
            printf("Ghost %s is lurking in room %d.\n", ghosts[i].name, ghosts[i].room);
        }
    }
}

int main() {
    initializeGhosts();
    moveGhosts();
    interactWithGhosts();

    return 0;
}