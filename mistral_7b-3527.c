//MISTRAL-7B DATASET v1.0 Category: Haunted House Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_GHOSTS 5
#define MIN_DELAY 500
#define MAX_DELAY 2000

typedef struct {
    int id;
    int isScaring;
} Ghost;

Ghost ghosts[NUM_GHOSTS];

void simulateHauntedHouse() {
    srand(time(NULL));

    printf("Welcome to the Haunted House!\n");
    sleep(1);

    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].id = i + 1;
        ghosts[i].isScaring = 0;
    }

    while (1) {
        for (int i = 0; i < NUM_GHOSTS; i++) {
            if (ghosts[i].isScaring) continue;

            int delay = rand() % (MAX_DELAY - MIN_DELAY + 1) + MIN_DELAY;
            usleep(delay * 1000);

            printf("\nGhost %d appears!\n", ghosts[i].id);
            ghosts[i].isScaring = 1;

            int victim = rand() % 10 + 1;
            printf("Ghost %d is scaring visitor %d!\n", ghosts[i].id, victim);

            sleep(3);

            printf("Ghost %d disappears...\n", ghosts[i].id);
            ghosts[i].isScaring = 0;
        }
    }
}

int main() {
    simulateHauntedHouse();

    return 0;
}