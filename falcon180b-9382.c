//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5 // in seconds
#define PEDESTRIAN_LIGHT_INTERVAL 20 // in seconds

int current_light = RED_LIGHT;
int pedestrian_light = PEDESTRIAN_LIGHT;
int light_change_time = LIGHT_CHANGE_INTERVAL;
int pedestrian_light_time = PEDESTRIAN_LIGHT_INTERVAL;

void change_light(int new_light) {
    current_light = new_light;
    if (current_light == RED_LIGHT) {
        printf("The traffic light is now red.\n");
    } else if (current_light == YELLOW_LIGHT) {
        printf("The traffic light is now yellow.\n");
    } else if (current_light == GREEN_LIGHT) {
        printf("The traffic light is now green.\n");
    } else if (current_light == PEDESTRIAN_LIGHT) {
        printf("The pedestrian light is now on.\n");
    }
}

void change_pedestrian_light() {
    pedestrian_light =!pedestrian_light;
    if (pedestrian_light == PEDESTRIAN_LIGHT) {
        printf("The pedestrian light is now on.\n");
    } else {
        printf("The pedestrian light is now off.\n");
    }
}

void light_change_interval() {
    light_change_time--;
    if (light_change_time == 0) {
        printf("The traffic light is about to change.\n");
        change_light((current_light + 1) % 4);
        light_change_time = LIGHT_CHANGE_INTERVAL;
    }
}

void pedestrian_light_interval() {
    pedestrian_light_time--;
    if (pedestrian_light_time == 0) {
        change_pedestrian_light();
        pedestrian_light_time = PEDESTRIAN_LIGHT_INTERVAL;
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    printf("The traffic light is now red.\n");
    current_light = RED_LIGHT;
    signal(SIGALRM, light_change_interval);
    alarm(LIGHT_CHANGE_INTERVAL);
    while (1) {
        sleep(1);
    }
    return 0;
}