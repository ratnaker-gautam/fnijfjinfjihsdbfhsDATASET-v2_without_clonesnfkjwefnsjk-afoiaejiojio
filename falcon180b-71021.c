//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int light_state = RED_LIGHT;
int pedestrian_light_state = RED_LIGHT;
int light_duration = 5; // seconds
int pedestrian_light_duration = 30; // seconds

void change_light(int new_state) {
    light_state = new_state;
    printf("Traffic light changed to %s\n", light_state == RED_LIGHT? "red" : light_state == YELLOW_LIGHT? "yellow" : "green");
}

void change_pedestrian_light(int new_state) {
    pedestrian_light_state = new_state;
    printf("Pedestrian light changed to %s\n", pedestrian_light_state == RED_LIGHT? "red" : pedestrian_light_state == YELLOW_LIGHT? "yellow" : "green");
}

void start_traffic_light() {
    srand(time(NULL));
    int random_light_duration = rand() % 10 + 5; // between 5 and 15 seconds
    change_light(RED_LIGHT);
    sleep(random_light_duration);
    change_light(GREEN_LIGHT);
    sleep(light_duration);
    change_light(YELLOW_LIGHT);
    sleep(light_duration);
    change_light(RED_LIGHT);
}

void start_pedestrian_light() {
    srand(time(NULL));
    int random_pedestrian_light_duration = rand() % 10 + 20; // between 20 and 30 seconds
    change_pedestrian_light(RED_LIGHT);
    sleep(random_pedestrian_light_duration);
    change_pedestrian_light(GREEN_LIGHT);
    sleep(pedestrian_light_duration);
    change_pedestrian_light(YELLOW_LIGHT);
    sleep(pedestrian_light_duration);
    change_pedestrian_light(RED_LIGHT);
}

int main() {
    start_traffic_light();
    start_pedestrian_light();
    return 0;
}