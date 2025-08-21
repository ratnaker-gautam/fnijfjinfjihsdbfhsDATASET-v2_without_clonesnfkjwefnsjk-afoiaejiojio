//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 25
#define PEDESTRIAN_LIGHT_DURATION 15

#define TOTAL_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION + PEDESTRIAN_LIGHT_DURATION)

void light_change(int light, int duration) {
    printf("Light %d is on for %d seconds\n", light, duration);
}

void traffic_light_controller() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    int pedestrian_duration = PEDESTRIAN_LIGHT_DURATION;

    while (1) {
        light_change(current_light, duration);

        if (current_light == GREEN_LIGHT) {
            pedestrian_duration = PEDESTRIAN_LIGHT_DURATION;
        } else if (current_light == YELLOW_LIGHT) {
            pedestrian_duration = 0;
        } else {
            pedestrian_duration = PEDESTRIAN_LIGHT_DURATION;
        }

        if (current_light == GREEN_LIGHT) {
            current_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            current_light = RED_LIGHT;
        } else {
            current_light = GREEN_LIGHT;
        }

        duration = (current_light == PEDESTRIAN_LIGHT)? pedestrian_duration : duration;
        sleep(duration);
    }
}

int main() {
    srand(time(NULL));
    int num_intersections = rand() % 5 + 1;

    for (int i = 0; i < num_intersections; i++) {
        int intersection_id = rand() % 1000;
        printf("Intersection %d has been added to the traffic light system\n", intersection_id);
    }

    for (int i = 0; i < num_intersections; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
        sleep(1);
    }

    return 0;
}