//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int current_light = RED_LIGHT;
int next_light = GREEN_LIGHT;

pthread_mutex_t light_mutex = PTHREAD_MUTEX_INITIALIZER;

void *traffic_light(void *arg) {
    int thread_id = *((int *) arg);
    int light_color = RED_LIGHT;

    while (1) {
        pthread_mutex_lock(&light_mutex);
        if (thread_id == 0 && current_light == RED_LIGHT) {
            printf("Light %d is red\n", thread_id);
            light_color = YELLOW_LIGHT;
        } else if (thread_id == 1 && current_light == YELLOW_LIGHT) {
            printf("Light %d is yellow\n", thread_id);
            light_color = GREEN_LIGHT;
        } else if (thread_id == 2 && current_light == GREEN_LIGHT) {
            printf("Light %d is green\n", thread_id);
            light_color = RED_LIGHT;
        }
        pthread_mutex_unlock(&light_mutex);

        sleep(1);
        current_light = next_light;
        next_light = light_color;
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {0, 1, 2};

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, traffic_light, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}