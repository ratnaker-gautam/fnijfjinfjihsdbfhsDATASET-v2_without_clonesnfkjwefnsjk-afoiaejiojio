//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

typedef struct {
    int current_light;
    int duration;
    int countdown;
} TrafficLight;

void initialize_traffic_light(TrafficLight *traffic_light) {
    traffic_light->current_light = RED_LIGHT;
    traffic_light->duration = RED_LIGHT_DURATION;
    traffic_light->countdown = 0;
}

void change_light(TrafficLight *traffic_light) {
    if (traffic_light->current_light == RED_LIGHT) {
        traffic_light->current_light = YELLOW_LIGHT;
        traffic_light->duration = YELLOW_LIGHT_DURATION;
        traffic_light->countdown = 0;
    } else if (traffic_light->current_light == YELLOW_LIGHT) {
        traffic_light->current_light = GREEN_LIGHT;
        traffic_light->duration = GREEN_LIGHT_DURATION;
        traffic_light->countdown = 0;
    } else {
        traffic_light->current_light = RED_LIGHT;
        traffic_light->duration = RED_LIGHT_DURATION;
        traffic_light->countdown = 0;
    }
}

void update_traffic_light(TrafficLight *traffic_light) {
    traffic_light->countdown++;
    if (traffic_light->countdown == traffic_light->duration) {
        change_light(traffic_light);
        traffic_light->countdown = 0;
    }
}

int main() {
    TrafficLight traffic_light;
    initialize_traffic_light(&traffic_light);

    while (1) {
        update_traffic_light(&traffic_light);
        printf("Current light: %d\n", traffic_light.current_light);
        sleep(1);
    }

    return 0;
}