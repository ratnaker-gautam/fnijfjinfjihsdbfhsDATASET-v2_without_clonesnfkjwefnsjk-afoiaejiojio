//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_CROSSINGS 3
#define RED_LIGHT_DURATION 20
#define GREEN_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define PEDESTRIAN_CROSSING_DURATION 10

typedef struct {
    int id;
    char name[20];
    int duration;
} Crossing;

Crossing crossings[NUM_CROSSINGS] = {
    {1, "Crossing 1", GREEN_LIGHT_DURATION},
    {2, "Crossing 2", GREEN_LIGHT_DURATION},
    {3, "Crossing 3", GREEN_LIGHT_DURATION}
};

void *traffic_light_controller(void *arg) {
    int i;

    for (i = 0; i < NUM_CROSSINGS; i++) {
        printf("Crossing %d is now green\n", crossings[i].id);
        sleep(crossings[i].duration);
        printf("Crossing %d is now red\n", crossings[i].id);
        sleep(RED_LIGHT_DURATION);
    }

    return NULL;
}

void *pedestrian_controller(void *arg) {
    int i;

    for (i = 0; i < NUM_CROSSINGS; i++) {
        printf("Pedestrians are crossing at Crossing %d\n", crossings[i].id);
        sleep(PEDESTRIAN_CROSSING_DURATION);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t thread_id[NUM_CROSSINGS];

    for (i = 0; i < NUM_CROSSINGS; i++) {
        pthread_create(&thread_id[i], NULL, traffic_light_controller, NULL);
        pthread_create(&thread_id[i], NULL, pedestrian_controller, NULL);
    }

    for (i = 0; i < NUM_CROSSINGS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}