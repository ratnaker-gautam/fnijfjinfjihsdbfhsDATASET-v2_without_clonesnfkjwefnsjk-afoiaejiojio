//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 5
#define PEDESTRIAN_CROSSING_TIME 10
#define EMERGENCY_VEHICLE_DETECTION_INTERVAL 20

int current_light = RED_LIGHT;
int light_change_interval = LIGHT_CHANGE_INTERVAL;
int pedestrian_crossing_time = PEDESTRIAN_CROSSING_TIME;
int emergency_vehicle_detection_interval = EMERGENCY_VEHICLE_DETECTION_INTERVAL;

void *traffic_light_controller(void *arg);

int main() {
    pthread_t traffic_light_thread;
    pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL);
    return 0;
}

void *traffic_light_controller(void *arg) {
    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Traffic light is red\n");
                usleep(1000000 * light_change_interval); // 1 second
                current_light = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Traffic light is yellow\n");
                usleep(1000000 * pedestrian_crossing_time); // 10 seconds
                current_light = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Traffic light is green\n");
                usleep(1000000 * light_change_interval); // 1 second
                current_light = YELLOW_LIGHT;
                break;
            default:
                printf("Invalid traffic light\n");
                break;
        }

        if (current_light == RED_LIGHT) {
            if (rand() % 100 == 0) { // 1% chance of emergency vehicle
                current_light = EMERGENCY_VEHICLE_DETECTION_INTERVAL;
            }
        }
    }

    return NULL;
}