//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 10

typedef struct Ghost {
    char name[20];
    int age;
    int room;
    int presence;
} Ghost;

Ghost ghosts[MAX_GHOULS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].age = 0;
        ghosts[i].room = 0;
        ghosts[i].presence = 0;
    }
}

void addGhost(char *name, int age, int room) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].age = age;
            ghosts[i].room = room;
            ghosts[i].presence = 1;
            return;
        }
    }
    printf("Error: No more ghosts can be added.\n");
}

void haunt(int room) {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghosts[i].presence && ghosts[i].room == room) {
            printf("%s has entered the room.\n", ghosts[i].name);
            printf("A feeling of dread washes over you.\n");
            printf("Suddenly, a cold wind blows through the room.\n");
            printf("You hear footsteps behind you.\n");
            printf("You feel a presence brushing against you.\n");
            return;
        }
    }
    printf("There is no presence in this room.\n");
}

int main() {
    initializeGhosts();
    addGhost("John Doe", 25, 1);
    addGhost("Jane Doe", 30, 2);
    addGhost("Jack Smith", 40, 3);

    haunt(1);
    haunt(2);
    haunt(3);

    return 0;
}