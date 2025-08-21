//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_ROOMS 100

typedef struct {
    int room_id;
    int status;
    pthread_mutex_t lock;
} Room;

Room rooms[MAX_ROOMS];

void* thread_function(void* arg) {
    int thread_id = *((int*) arg);
    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < MAX_ROOMS; i++) {
        pthread_mutex_lock(&rooms[i].lock);
        if (rooms[i].status == 0) {
            printf("Thread %d booked room %d\n", thread_id, i);
            rooms[i].status = 1;
        }
        pthread_mutex_unlock(&rooms[i].lock);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_id = i;
        rooms[i].status = 0;
        pthread_mutex_init(&rooms[i].lock, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void*) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}