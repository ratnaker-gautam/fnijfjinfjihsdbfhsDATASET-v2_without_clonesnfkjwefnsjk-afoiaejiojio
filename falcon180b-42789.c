//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

typedef struct {
    int state;
    int duration;
} TrafficLight;

void initialize(TrafficLight *light) {
    light->state = RED_LIGHT;
    light->duration = 30;
}

void start(TrafficLight *light) {
    light->state = GREEN_LIGHT;
    light->duration = 30;
}

void stop(TrafficLight *light) {
    light->state = RED_LIGHT;
    light->duration = 30;
}

void pedestrian(TrafficLight *light) {
    light->state = PEDESTRIAN_LIGHT;
    light->duration = 30;
}

void update(TrafficLight *light) {
    switch (light->state) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
        case PEDESTRIAN_LIGHT:
            printf("Pedestrian light\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    TrafficLight light;
    initialize(&light);
    start(&light);
    int i = 0;
    while (1) {
        update(&light);
        if (light.duration == 0) {
            switch (rand() % 4) {
                case 0:
                    stop(&light);
                    break;
                case 1:
                    start(&light);
                    break;
                case 2:
                    pedestrian(&light);
                    break;
                case 3:
                    start(&light);
                    break;
            }
        }
        light.duration--;
        i++;
        if (i == 10) {
            i = 0;
            printf("Emergency vehicle approaching\n");
        }
        if (light.state == PEDESTRIAN_LIGHT) {
            if (light.duration == 10) {
                printf("Emergency vehicle passing\n");
            }
        }
        sleep(1);
    }
    return 0;
}