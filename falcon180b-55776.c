//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <math.h>

#define MAX_THREADS 10
#define MAX_STEPS 1000

struct thread_data {
    int id;
    int steps;
    double distance;
    time_t start_time;
};

void *thread_func(void *arg) {
    struct thread_data *data = arg;
    int steps = data->steps;
    double distance = 0;
    time_t start_time = data->start_time;

    while (steps > 0) {
        time_t current_time = time(NULL);
        if (difftime(current_time, start_time) >= 10) { // 10 seconds elapsed
            distance += 10;
            start_time = current_time;
        }
        steps--;
    }

    printf("Thread %d completed %d steps and covered a distance of %.2f meters.\n", data->id, steps, distance);
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    int i, steps;

    srand(time(NULL));
    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].steps = rand() % MAX_STEPS + 1;
        data[i].distance = 0;
        data[i].start_time = time(NULL);
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}