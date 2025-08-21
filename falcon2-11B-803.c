//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GREEN 0
#define YELLOW 1
#define RED 2

typedef struct {
    bool green;
    bool yellow;
    bool red;
} traffic_light;

void initialize_traffic_light(traffic_light *light) {
    light->green = false;
    light->yellow = false;
    light->red = false;
}

void set_traffic_light(traffic_light *light, int color) {
    switch (color) {
        case GREEN:
            light->green = true;
            light->red = false;
            light->yellow = false;
            break;
        case YELLOW:
            light->green = false;
            light->red = false;
            light->yellow = true;
            break;
        case RED:
            light->green = false;
            light->red = true;
            light->yellow = false;
            break;
    }
}

void print_traffic_light(traffic_light *light) {
    printf("Green: %s\n", light->green? "On" : "Off");
    printf("Yellow: %s\n", light->yellow? "On" : "Off");
    printf("Red: %s\n", light->red? "On" : "Off");
}

int main() {
    srand(time(NULL));

    traffic_light traffic_light1;
    initialize_traffic_light(&traffic_light1);

    set_traffic_light(&traffic_light1, RED);
    print_traffic_light(&traffic_light1);

    set_traffic_light(&traffic_light1, YELLOW);
    print_traffic_light(&traffic_light1);

    set_traffic_light(&traffic_light1, GREEN);
    print_traffic_light(&traffic_light1);

    return 0;
}