//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_BAGS 10
#define NUM_THREADS 4

typedef struct {
    int id;
    int dest;
    char *color;
} Bag;

Bag bags[NUM_BAGS];
int conveyorBelt[NUM_BAGS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg) {
    int id = *(int *) arg;

    for (;;) {
        pthread_mutex_lock(&mutex);
        int bagIndex = -1;
        for (int i = 0; i < NUM_BAGS; i++) {
            if (conveyorBelt[i] == id) {
                bagIndex = i;
                break;
            }
        }
        if (bagIndex == -1) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        Bag *bag = &bags[bagIndex];
        printf("Worker %d picked up bag %d (%s) from conveyor belt %d\n", id, bag->id, bag->color, id);
        pthread_mutex_unlock(&mutex);

        sleep(1);

        pthread_mutex_lock(&mutex);
        printf("Worker %d loaded bag %d (%s) onto flight %d\n", id, bag->id, bag->color, bag->dest);
        bags[bagIndex].dest = -1;
        conveyorBelt[bagIndex] = -1;
        pthread_mutex_unlock(&mutex);

        sleep(2);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].dest = rand() % NUM_THREADS + 1;
        bags[i].color = (char *) malloc(10);
        sprintf(bags[i].color, "Bag %d", bags[i].id);
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker, (void *) i);
    }

    for (int i = 0; i < NUM_BAGS; i++) {
        int conveyorIndex = rand() % NUM_THREADS;
        conveyorBelt[i] = conveyorIndex + 1;
        printf("Bag %d placed on conveyor belt %d\n", bags[i].id, conveyorIndex + 1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}