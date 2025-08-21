//Falcon2-11B DATASET v1.0 Category: System boot optimizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 8
#define NUM_ITEMS 1000
#define THREAD_DELAY_TIME 100

int items[NUM_ITEMS];
int item_index = 0;
int total_items_created = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* thread_func(void* args) {
    int item_id = *((int*) args);
    pthread_mutex_lock(&mutex);
    while (item_index >= total_items_created) {
        sleep(THREAD_DELAY_TIME);
    }
    items[item_index] = item_id;
    item_index++;
    total_items_created++;
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    int i;
    int num_items_created = 0;

    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i + 1;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total items created: %d\n", total_items_created);

    return 0;
}