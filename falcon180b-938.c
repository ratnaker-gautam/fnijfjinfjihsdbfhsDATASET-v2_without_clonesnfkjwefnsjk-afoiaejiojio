//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20
#define TOTAL_LIGHTS 4
#define PEDESTRIAN_LIGHT_DURATION 15
#define PEDESTRIAN_GREEN_LIGHT_DURATION 7

enum traffic_light_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT,
    PEDESTRIAN_RED_LIGHT,
    PEDESTRIAN_GREEN_LIGHT
};

void change_light(enum traffic_light_state* current_light, enum traffic_light_state new_light) {
    *current_light = new_light;
}

void print_light(enum traffic_light_state light) {
    switch(light) {
        case RED_LIGHT:
            printf("RED LIGHT\n");
            break;
        case YELLOW_LIGHT:
            printf("YELLOW LIGHT\n");
            break;
        case GREEN_LIGHT:
            printf("GREEN LIGHT\n");
            break;
        case PEDESTRIAN_RED_LIGHT:
            printf("PEDESTRIAN RED LIGHT\n");
            break;
        case PEDESTRIAN_GREEN_LIGHT:
            printf("PEDESTRIAN GREEN LIGHT\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    enum traffic_light_state current_light = RED_LIGHT;
    enum traffic_light_state pedestrian_light = PEDESTRIAN_RED_LIGHT;

    int light_index = 0;
    int pedestrian_index = 0;

    while(1) {
        if(light_index == TOTAL_LIGHTS) {
            light_index = 0;
        }
        if(pedestrian_index == TOTAL_LIGHTS) {
            pedestrian_index = 0;
        }

        if(light_index == pedestrian_index) {
            if(current_light == GREEN_LIGHT) {
                change_light(&current_light, YELLOW_LIGHT);
            } else if(current_light == YELLOW_LIGHT) {
                change_light(&current_light, RED_LIGHT);
            } else {
                change_light(&current_light, GREEN_LIGHT);
            }

            if(pedestrian_light == PEDESTRIAN_GREEN_LIGHT) {
                change_light(&pedestrian_light, PEDESTRIAN_RED_LIGHT);
            } else if(pedestrian_light == PEDESTRIAN_RED_LIGHT) {
                change_light(&pedestrian_light, PEDESTRIAN_GREEN_LIGHT);
            }
        }

        print_light(current_light);
        printf("Light Index: %d\n", light_index);
        print_light(pedestrian_light);
        printf("Pedestrian Light Index: %d\n", pedestrian_index);

        light_index++;
        pedestrian_index++;

        sleep(1);
    }

    return 0;
}