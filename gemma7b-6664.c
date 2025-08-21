//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].health = 100;
        ghosts[i].active = 0;
    }
}

void addGhost(char *name, int room, int health) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room = room;
            ghosts[i].health = health;
            ghosts[i].active = 1;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void moveGhost(int room) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].active && ghosts[i].room == room) {
            ghosts[i].room = room;
            printf("%s has moved to room %d.\n", ghosts[i].name, room);
            return;
        }
    }

    printf("Error: No ghost is in that room.\n");
}

int main() {
    initializeGhosts();

    addGhost("Alice", 1, 80);
    addGhost("Bob", 3, 60);
    addGhost("Charlie", 2, 70);

    moveGhost(2);
    moveGhost(3);

    return 0;
}