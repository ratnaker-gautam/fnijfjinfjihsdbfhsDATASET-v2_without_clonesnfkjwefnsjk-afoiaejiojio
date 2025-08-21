//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_ROOMS 5
#define NUM_GHOSTS 3

typedef struct {
    int room;
    int direction;
} ghost_t;

void *ghost(void *arg) {
    ghost_t *g = (ghost_t *) arg;
    int id = g->room;

    while(1) {
        printf("Ghost %d is haunting room %d\n", id, g->room);
        sleep(1);

        if(g->direction == 0) {
            g->room++;
            if(g->room >= NUM_ROOMS) {
                g->room = 0;
                g->direction = 1;
            }
        } else {
            g->room--;
            if(g->room < 0) {
                g->room = NUM_ROOMS - 1;
                g->direction = 0;
            }
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_GHOSTS];
    ghost_t ghosts[NUM_GHOSTS];

    for(int i=0; i<NUM_GHOSTS; i++) {
        ghosts[i].room = i;
        ghosts[i].direction = 0;
        pthread_create(&threads[i], NULL, ghost, &ghosts[i]);
    }

    for(int i=0; i<NUM_GHOSTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}