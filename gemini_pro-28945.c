//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Traffic light states
enum state {
    RED,
    YELLOW,
    GREEN
};

// Traffic light data
struct traffic_light {
    enum state state;
    int cycle_time;
};

// Thread data
struct thread_data {
    struct traffic_light *traffic_light;
    int thread_id;
};

// Thread function
void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *)arg;
    struct traffic_light *traffic_light = data->traffic_light;
    int thread_id = data->thread_id;

    while (1) {
        // Set the state of the traffic light
        switch (traffic_light->state) {
            case RED:
                traffic_light->state = YELLOW;
                printf("Thread %d: Yellow\n", thread_id);
                sleep(traffic_light->cycle_time / 4);
                break;
            case YELLOW:
                traffic_light->state = GREEN;
                printf("Thread %d: Green\n", thread_id);
                sleep(traffic_light->cycle_time / 2);
                break;
            case GREEN:
                traffic_light->state = RED;
                printf("Thread %d: Red\n", thread_id);
                sleep(traffic_light->cycle_time / 4);
                break;
        }
    }

    return NULL;
}

int main() {
    // Create a traffic light
    struct traffic_light traffic_light = {
        .state = RED,
        .cycle_time = 10
    };

    // Create a thread for each traffic light
    pthread_t threads[3];
    struct thread_data thread_data[3];

    for (int i = 0; i < 3; i++) {
        thread_data[i].traffic_light = &traffic_light;
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    // Join the threads
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}