//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define TIME_DELAY 1

void *time_travel(void *arg);

int main(int argc, char **argv) {
    pthread_t threads[NUM_THREADS];
    int rc, i;
    struct timespec delay;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, time_travel, (void *)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *time_travel(void *arg) {
    int id = *((int *) arg);
    int start_year = 2021;
    int end_year = 2050;
    int current_year = start_year;

    printf("Thread %d starting time travel...\n", id);

    while (current_year <= end_year) {
        printf("Thread %d traveling to year %d...\n", id, current_year);
        current_year += rand() % 5 + 1; // time travel is unpredictable
        delay_time(current_year);
    }

    printf("Thread %d has completed time travel.\n", id);

    return NULL;
}

void delay_time(int year) {
    struct timespec delay;

    delay.tv_sec = year - 2021;
    delay.tv_nsec = 0;

    nanosleep(&delay, NULL);
}