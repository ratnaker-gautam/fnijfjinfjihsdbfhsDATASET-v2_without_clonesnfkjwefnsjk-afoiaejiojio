//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

int appointments[10] = {0};
int num_appointments = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void* schedule_appointment(void* args) {
    pthread_t* self = (pthread_t*) args;
    struct timespec start, end;
    clock_gettime(CLOCK_REALTIME, &start);

    for (int i = 0; i < 10; i++) {
        if (appointments[i] == 0) {
            appointments[i] = 1;
            num_appointments++;
            break;
        }
    }

    pthread_cond_signal(&cond);

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < num_appointments; i++) {
        if (appointments[i] == 0) {
            appointments[i] = 2;
            break;
        }
    }
    pthread_mutex_unlock(&mutex);

    clock_gettime(CLOCK_REALTIME, &end);
    struct timespec duration;
    clock_gettime(CLOCK_REALTIME, &duration);

    printf("Appointment %d scheduled at %ld.%06ld.%06ld.\n", num_appointments, duration.tv_sec, duration.tv_nsec);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, schedule_appointment, (void*) &threads[i]);
    }

    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}