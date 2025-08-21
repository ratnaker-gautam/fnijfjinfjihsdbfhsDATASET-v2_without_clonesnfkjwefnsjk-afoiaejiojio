//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: distributed
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *handleBaggage(void *arg) {
    int *bagId = (int*)arg;
    printf("Handling baggage %d\n", *bagId);
    pthread_mutex_lock(&mutex);
    *bagId = 0;
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

void *searchBaggage(void *arg) {
    int *bagId = (int*)arg;
    printf("Searching for baggage %d\n", *bagId);
    pthread_mutex_lock(&mutex);
    *bagId = 0;
    pthread_mutex_unlock(&mutex);
    pthread_exit(NULL);
}

int main() {
    int numThreads = 4;
    pthread_t threads[numThreads];
    int baggageIds[numThreads];

    for (int i = 0; i < numThreads; i++) {
        baggageIds[i] = i;
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, handleBaggage, (void*)&baggageIds[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, searchBaggage, (void*)&baggageIds[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}