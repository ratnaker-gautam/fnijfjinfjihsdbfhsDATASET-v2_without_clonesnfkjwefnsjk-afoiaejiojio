//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 10
#define MAX_APPOINTMENTS 100

typedef struct {
    int id;
    int start_time;
    int end_time;
} appointment;

appointment appointments[MAX_APPOINTMENTS];

void *schedule_appointments(void *arg) {
    int thread_id = *(int *) arg;
    int start_time = 0;
    int end_time = 0;

    for (int i = 0; i < MAX_APPOINTMENTS; i++) {
        if (appointments[i].start_time > start_time && appointments[i].start_time <= end_time) {
            printf("Thread %d scheduled appointment %d at time %d\n", thread_id, appointments[i].id, appointments[i].start_time);
        }
        if (appointments[i].end_time > start_time && appointments[i].end_time <= end_time) {
            printf("Thread %d scheduled appointment %d at time %d\n", thread_id, appointments[i].id, appointments[i].end_time);
        }
    }
}

int main() {
    int i;

    for (i = 0; i < MAX_APPOINTMENTS; i++) {
        appointments[i].id = i;
        appointments[i].start_time = rand() % (24 * 60);
        appointments[i].end_time = appointments[i].start_time + rand() % (60 * 60);
    }

    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, schedule_appointments, &thread_ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}