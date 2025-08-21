//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_WORKERS 10
#define BAG_DELAY (rand() % 5) // Randomly generate a delay between 0 and 4 seconds

typedef struct {
    int id;
    char status;
} Bag;

Bag bags[NUM_BAGS];
pthread_mutex_t bag_mutex = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg) {
    int id = *((int *) arg);
    char name[20];
    sprintf(name, "Worker %d", id);
    pthread_setname_np(pthread_self(), name);

    while (1) {
        pthread_mutex_lock(&bag_mutex);
        Bag *b = NULL;
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 'U') {
                b = &bags[i];
                break;
            }
        }
        if (b == NULL) {
            pthread_mutex_unlock(&bag_mutex);
            break;
        }
        bags[b->id].status = 'P';
        pthread_mutex_unlock(&bag_mutex);

        printf("Worker %d picked up bag %d\n", id, b->id);
        sleep(BAG_DELAY);

        pthread_mutex_lock(&bag_mutex);
        b = NULL;
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].id == b->id) {
                b = &bags[i];
                break;
            }
        }
        bags[b->id].status = 'U';
        pthread_mutex_unlock(&bag_mutex);

        printf("Worker %d put down bag %d\n", id, b->id);
        sleep(BAG_DELAY);
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].status = 'U';
    }

    pthread_t workers[NUM_WORKERS];
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&workers[i], NULL, worker, (void *) &i);
    }

    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }

    return 0;
}