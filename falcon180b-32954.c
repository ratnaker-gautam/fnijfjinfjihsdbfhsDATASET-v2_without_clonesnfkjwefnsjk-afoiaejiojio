//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_CONVEYOR_BELTS 3
#define NUM_CAROUSELS 4

typedef struct {
    int belt_id;
    int carousel_id;
} Bag;

Bag bags[NUM_BAGS];

void *conveyor_thread(void *arg) {
    int i, belt_id = *(int *) arg;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].belt_id == belt_id) {
            printf("Bag %d moved from belt %d\n", i, belt_id);
            bags[i].belt_id = -1;
        }
    }
}

void *carousel_thread(void *arg) {
    int i, carousel_id = *(int *) arg;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel_id == carousel_id) {
            printf("Bag %d picked up from carousel %d\n", i, carousel_id);
            bags[i].carousel_id = -1;
        }
    }
}

int main() {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].belt_id = (i % NUM_CONVEYOR_BELTS) + 1;
        bags[i].carousel_id = (i / NUM_CONVEYOR_BELTS) + 1;
    }

    pthread_t threads[NUM_CONVEYOR_BELTS * NUM_CAROUSELS];

    for (i = 0; i < NUM_CONVEYOR_BELTS; i++) {
        for (j = 0; j < NUM_CAROUSELS; j++) {
            pthread_create(&threads[i * NUM_CAROUSELS + j], NULL, conveyor_thread, &i);
            pthread_create(&threads[i * NUM_CAROUSELS + j], NULL, carousel_thread, &j);
        }
    }

    for (i = 0; i < NUM_CONVEYOR_BELTS * NUM_CAROUSELS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}