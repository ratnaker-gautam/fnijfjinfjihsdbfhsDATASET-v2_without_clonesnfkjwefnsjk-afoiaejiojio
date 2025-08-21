//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int room;
    int haunt_frequency;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Bartholomew", 1, 3, 1},
    {"Ms. Amelia", 2, 2, 1},
    {"Mr. Gomez", 3, 4, 1},
    {"Mrs. Henderson", 4, 3, 1},
    {"Mr. Johnson", 5, 2, 1},
    {"Ms. Parker", 6, 4, 1},
    {"Mr. Harris", 7, 3, 1},
    {"Ms. Brown", 8, 2, 1},
    {"Mr. Jones", 9, 4, 1},
    {"Mrs. Davis", 10, 3, 1}
};

void haunt_the_house() {
    int i, j, r, n_ghosts = 0;

    for (i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].is_active) {
            n_ghosts++;
        }
    }

    r = rand() % n_ghosts;

    for (j = 0; j < MAX_GHOSTS; j++) {
        if (ghosts[j].is_active && ghosts[j].room == ghosts[r].room) {
            printf("%s has appeared!\n", ghosts[j].name);
        }
    }
}

int main() {
    int i, t;

    srand(time(NULL));

    printf("Welcome to the Haunted House!\n");

    for (t = 0; t < 10; t++) {
        haunt_the_house();
    }

    return 0;
}