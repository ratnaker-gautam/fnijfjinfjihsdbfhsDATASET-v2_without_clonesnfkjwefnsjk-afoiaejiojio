//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum traffic_light_state {
    RED,
    YELLOW,
    GREEN
};

typedef struct {
    enum traffic_light_state state;
    int duration;
    int elapsed_time;
} traffic_light;

void initialize_traffic_light(traffic_light *light, enum traffic_light_state state, int duration) {
    light->state = state;
    light->duration = duration;
    light->elapsed_time = 0;
}

void update_traffic_light(traffic_light *light) {
    switch (light->state) {
        case RED:
            if (light->elapsed_time >= light->duration) {
                light->state = YELLOW;
                light->elapsed_time = 0;
            } else {
                light->elapsed_time++;
            }
            break;
        case YELLOW:
            if (light->elapsed_time >= light->duration) {
                light->state = GREEN;
                light->elapsed_time = 0;
            } else {
                light->elapsed_time++;
            }
            break;
        case GREEN:
            if (light->elapsed_time >= light->duration) {
                light->state = RED;
                light->elapsed_time = 0;
            } else {
                light->elapsed_time++;
            }
            break;
    }
}

void print_traffic_light(traffic_light *light) {
    switch (light->state) {
        case RED:
            printf("Traffic light is red.\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow.\n");
            break;
        case GREEN:
            printf("Traffic light is green.\n");
            break;
    }
}

void main() {
    traffic_light light;
    initialize_traffic_light(&light, RED, 5);

    while (1) {
        update_traffic_light(&light);
        print_traffic_light(&light);
        sleep(1);
    }

    return 0;
}