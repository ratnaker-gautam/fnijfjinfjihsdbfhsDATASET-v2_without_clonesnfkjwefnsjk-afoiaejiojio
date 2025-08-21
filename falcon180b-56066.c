//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

void change_light(int* current_light) {
    int next_light;

    if(*current_light == RED_LIGHT) {
        next_light = GREEN_LIGHT;
    } else if(*current_light == GREEN_LIGHT) {
        next_light = YELLOW_LIGHT;
    } else if(*current_light == YELLOW_LIGHT) {
        next_light = RED_LIGHT;
    } else if(*current_light == PEDESTRIAN_LIGHT) {
        next_light = RED_LIGHT;
    } else {
        next_light = GREEN_LIGHT;
    }

    *current_light = next_light;
}

void print_light(int light) {
    if(light == RED_LIGHT) {
        printf("RED LIGHT\n");
    } else if(light == YELLOW_LIGHT) {
        printf("YELLOW LIGHT\n");
    } else if(light == GREEN_LIGHT) {
        printf("GREEN LIGHT\n");
    } else if(light == PEDESTRIAN_LIGHT) {
        printf("PEDESTRIAN LIGHT\n");
    }
}

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_request = 0;

    while(1) {
        if(current_light!= PEDESTRIAN_LIGHT && pedestrian_request) {
            current_light = PEDESTRIAN_LIGHT;
            pedestrian_request = 0;
        }

        print_light(current_light);

        if(current_light == RED_LIGHT) {
            pedestrian_request = 1;
        }

        change_light(&current_light);

        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}