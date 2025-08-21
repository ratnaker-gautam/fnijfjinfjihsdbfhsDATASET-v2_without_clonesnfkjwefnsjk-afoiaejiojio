//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_LIGHTS 4
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define LIGHT_DURATION 5

int current_light;
int next_light;
int light_duration;

void change_light(int new_light) {
    current_light = new_light;
    light_duration = LIGHT_DURATION;
}

void *traffic_light(void *arg) {
    int i;

    for (i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d is on\n", i + 1);
        sleep(light_duration);
        printf("Light %d is off\n", i + 1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_LIGHTS];
    int i;

    srand(time(NULL));
    current_light = rand() % NUM_LIGHTS;
    next_light = rand() % NUM_LIGHTS;

    while (1) {
        printf("Current light: %d\n", current_light + 1);
        printf("Next light: %d\n", next_light + 1);

        pthread_create(&threads[current_light], NULL, traffic_light, NULL);
        pthread_join(threads[current_light], NULL);

        change_light(next_light);
    }

    return 0;
}