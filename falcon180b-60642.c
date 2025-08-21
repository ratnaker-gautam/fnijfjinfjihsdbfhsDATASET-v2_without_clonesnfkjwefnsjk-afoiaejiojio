//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 4
#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20
#define SLEEP_DURATION 1

typedef struct {
    int thread_id;
    int light_state;
    int duration;
    int sleep_time;
} thread_data_t;

void *traffic_light_controller(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int thread_id = data->thread_id;
    int light_state = data->light_state;
    int duration = data->duration;
    int sleep_time = data->sleep_time;

    while (1) {
        printf("Thread %d is controlling the traffic light\n", thread_id);
        printf("Current state: ");

        if (light_state == 1) {
            printf("Red light\n");
        } else if (light_state == 2) {
            printf("Yellow light\n");
        } else {
            printf("Green light\n");
        }

        usleep(duration * 1000);

        if (light_state == 1) {
            light_state = 2;
        } else if (light_state == 2) {
            light_state = 3;
        } else {
            light_state = 1;
        }

        printf("Changing state to %d\n", light_state);
        usleep(SLEEP_DURATION * 1000);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].light_state = 1;
        data[i].duration = RED_LIGHT_DURATION;
        data[i].sleep_time = SLEEP_DURATION;

        pthread_create(&threads[i], NULL, traffic_light_controller, (void *) &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}