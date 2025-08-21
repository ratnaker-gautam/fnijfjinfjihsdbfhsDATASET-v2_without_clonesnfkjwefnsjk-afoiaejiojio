//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define NUM_OF_SLOTS 10
#define NUM_OF_THREADS 5

typedef struct {
    int id;
    char name[50];
    int slot;
} Appointment;

Appointment appointments[NUM_OF_SLOTS];

void *thread_function(void *param) {
    int i;
    int thread_id = *(int *) param;
    printf("Thread %d started\n", thread_id);

    for (i = 0; i < NUM_OF_SLOTS; i++) {
        if (appointments[i].slot == -1) {
            appointments[i].id = thread_id;
            appointments[i].name[0] = '\0';
            appointments[i].slot = i;
            printf("Thread %d booked slot %d\n", thread_id, i);
            break;
        }
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_OF_THREADS];
    int i, j;
    int thread_id;

    srand(time(NULL));

    for (i = 0; i < NUM_OF_SLOTS; i++) {
        appointments[i].slot = -1;
    }

    for (i = 0; i < NUM_OF_THREADS; i++) {
        thread_id = i + 1;
        pthread_create(&threads[i], NULL, thread_function, (void *) &thread_id);
        printf("Thread %d created\n", thread_id);
    }

    for (i = 0; i < NUM_OF_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_OF_SLOTS; i++) {
        if (appointments[i].slot!= -1) {
            printf("Slot %d booked by thread %d\n", i, appointments[i].id);
        }
    }

    return 0;
}