//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int scare_factor;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].room = -1;
        ghosts[i].health = 100;
        ghosts[i].scare_factor = 0;
    }
}

void addGhost(char *name, int room, int health, int scare_factor) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].room = room;
            ghosts[i].health = health;
            ghosts[i].scare_factor = scare_factor;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void scareGhost(int index) {
    ghosts[index].health -= 10;
    if (ghosts[index].health <= 0) {
        ghosts[index].health = 100;
    }
    ghosts[index].scare_factor++;
}

int main() {
    initializeGhosts();

    addGhost("Mr. Jones", 1, 80, 5);
    addGhost("Ms. Smith", 3, 60, 3);
    addGhost("The Phantom", 5, 20, 8);

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int index = rand() % MAX_GHOULS;
        scareGhost(index);
    }

    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("Ghost: %s, Health: %d, Scare Factor: %d\n", ghosts[i].name, ghosts[i].health, ghosts[i].scare_factor);
    }

    return 0;
}