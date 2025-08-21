//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: artistic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int appearance;
    float position[2];
    float speed[2];
    int direction;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].name[0] = '\0';
        ghosts[i].appearance = 0;
        ghosts[i].position[0] = 0.0f;
        ghosts[i].position[1] = 0.0f;
        ghosts[i].speed[0] = 0.0f;
        ghosts[i].speed[1] = 0.0f;
        ghosts[i].direction = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].position[0] += ghosts[i].speed[0] * time(NULL) * ghosts[i].direction;
        ghosts[i].position[1] += ghosts[i].speed[1] * time(NULL) * ghosts[i].direction;

        if (ghosts[i].position[0] >= 10.0f || ghosts[i].position[0] <= -10.0f) {
            ghosts[i].direction *= -1;
        }

        if (ghosts[i].position[1] >= 10.0f || ghosts[i].position[1] <= -10.0f) {
            ghosts[i].direction *= -1;
        }
    }
}

void renderGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        printf("Ghost %d: ", i);
        printf("Name: %s ", ghosts[i].name);
        printf("Appearance: %d ", ghosts[i].appearance);
        printf("Position: (%f, %f) ", ghosts[i].position[0], ghosts[i].position[1]);
        printf("Speed: (%f, %f) ", ghosts[i].speed[0], ghosts[i].speed[1]);
        printf("Direction: %d\n", ghosts[i].direction);
    }
}

int main() {
    initializeGhosts();

    for (int i = 0; i < 10; i++) {
        moveGhosts();
        renderGhosts();
    }

    return 0;
}