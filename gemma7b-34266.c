//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10

typedef struct Ghost {
    char name[20];
    int age;
    float haunt_rating;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].age = 0;
        ghosts[i].haunt_rating = 0.0f;
    }
}

void addGhost(char *name, int age, float haunt_rating) {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (ghosts[i].name[0] == '\0') {
            strcpy(ghosts[i].name, name);
            ghosts[i].age = age;
            ghosts[i].haunt_rating = haunt_rating;
            return;
        }
    }

    printf("Error: No more ghosts can be added.\n");
}

void haunt(int ghost_index) {
    if (ghosts[ghost_index].name[0] == '\0') {
        return;
    }

    printf("The spirit of %s has awakened.\n", ghosts[ghost_index].name);

    switch (ghosts[ghost_index].age) {
        case 1:
            printf("They whisper secrets in your ear.\n");
            break;
        case 2:
            printf("They move objects around.\n");
            break;
        case 3:
            printf("They appear in front of you.\n");
            break;
        default:
            printf("They bring bad luck.\n");
            break;
    }

    printf("The spirit of %s has returned to its slumber.\n", ghosts[ghost_index].name);
}

int main() {
    initializeGhosts();

    addGhost("John Doe", 25, 8.5f);
    addGhost("Mary Smith", 40, 6.2f);
    addGhost("Peter Pan", 18, 7.1f);

    haunt(0);
    haunt(1);
    haunt(2);

    return 0;
}