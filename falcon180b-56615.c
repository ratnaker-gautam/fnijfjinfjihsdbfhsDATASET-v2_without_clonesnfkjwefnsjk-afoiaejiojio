//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_GREEN 3
#define PEDESTRIAN_RED 4

typedef struct {
    int state;
    int countdown;
    int pedestrian_state;
    int pedestrian_countdown;
} TrafficLight;

void init(TrafficLight* light) {
    light->state = RED;
    light->countdown = 30;
    light->pedestrian_state = PEDESTRIAN_RED;
    light->pedestrian_countdown = 10;
}

void tick(TrafficLight* light) {
    if (light->state == RED) {
        light->countdown--;
        if (light->countdown == 0) {
            light->state = GREEN;
            light->countdown = 30;
            light->pedestrian_state = PEDESTRIAN_RED;
            light->pedestrian_countdown = 10;
        }
    } else if (light->state == YELLOW) {
        light->countdown--;
        if (light->countdown == 0) {
            light->state = RED;
            light->countdown = 30;
            light->pedestrian_state = PEDESTRIAN_RED;
            light->pedestrian_countdown = 10;
        }
    } else if (light->state == GREEN) {
        light->countdown--;
        if (light->countdown == 0) {
            light->state = YELLOW;
            light->countdown = 5;
            light->pedestrian_state = PEDESTRIAN_GREEN;
            light->pedestrian_countdown = 20;
        }
    } else if (light->state == PEDESTRIAN_RED) {
        light->pedestrian_countdown--;
        if (light->pedestrian_countdown == 0) {
            light->pedestrian_state = PEDESTRIAN_GREEN;
            light->pedestrian_countdown = 20;
        }
    } else if (light->state == PEDESTRIAN_GREEN) {
        light->pedestrian_countdown--;
        if (light->pedestrian_countdown == 0) {
            light->pedestrian_state = PEDESTRIAN_RED;
            light->pedestrian_countdown = 10;
        }
    }
}

void print_light(TrafficLight* light) {
    if (light->state == RED) {
        printf("RED\n");
    } else if (light->state == YELLOW) {
        printf("YELLOW\n");
    } else if (light->state == GREEN) {
        printf("GREEN\n");
    }
}

void print_pedestrian_light(TrafficLight* light) {
    if (light->pedestrian_state == PEDESTRIAN_RED) {
        printf("PEDESTRIAN RED\n");
    } else if (light->pedestrian_state == PEDESTRIAN_GREEN) {
        printf("PEDESTRIAN GREEN\n");
    }
}

int main() {
    TrafficLight light;
    init(&light);

    while (TRUE) {
        tick(&light);
        print_light(&light);
        print_pedestrian_light(&light);
        sleep(1);
    }

    return 0;
}