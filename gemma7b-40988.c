//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int appeased;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i]. appeased = 0;
    }
}

void addGhost(char *name, int room) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room = room;
            ghosts[i]. appeased = 0;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void appeaseGhost(char *name) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (strcmp(ghosts[i].name, name) == 0) {
            ghosts[i]. appeased = 1;
            printf("Ghost %s appeased.\n", ghosts[i].name);
            return;
        }
    }

    printf("Error: Ghost not found.\n");
}

int main() {
    initializeGhosts();

    addGhost("Mr. Jones", 1);
    addGhost("Mrs. Smith", 2);
    addGhost("Mr. Brown", 3);

    appeaseGhost("Mr. Jones");

    appeaseGhost("Mrs. Smith");

    return 0;
}