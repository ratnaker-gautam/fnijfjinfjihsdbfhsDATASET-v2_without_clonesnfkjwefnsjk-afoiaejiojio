//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define LIGHT_CHANGE_DELAY 5
#define PEDESTRIAN_CROSSING_DELAY 10

// Function to initialize the traffic light system
void init_traffic_light() {
    printf("Initializing traffic light system...\n");
    srand(time(NULL));
    int random_light = rand() % 4;
    if (random_light == GREEN_LIGHT) {
        printf("Starting with green light for vehicles...\n");
    } else if (random_light == YELLOW_LIGHT) {
        printf("Starting with yellow light for vehicles...\n");
    } else if (random_light == RED_LIGHT) {
        printf("Starting with red light for vehicles...\n");
    } else if (random_light == PEDESTRIAN_LIGHT) {
        printf("Starting with pedestrian crossing...\n");
    }
}

// Function to change the traffic light
void change_traffic_light() {
    int current_light = rand() % 4;
    if (current_light == GREEN_LIGHT) {
        printf("Changing to yellow light for vehicles...\n");
    } else if (current_light == YELLOW_LIGHT) {
        printf("Changing to red light for vehicles...\n");
    } else if (current_light == RED_LIGHT) {
        printf("Changing to green light for vehicles...\n");
    } else if (current_light == PEDESTRIAN_LIGHT) {
        printf("Changing to vehicle crossing...\n");
    }
}

// Function to simulate pedestrian crossing
void simulate_pedestrian_crossing() {
    printf("Simulating pedestrian crossing...\n");
    int crossing_duration = rand() % 3 + 1;
    for (int i = 0; i < crossing_duration; i++) {
        printf("Pedestrian crossing in progress...\n");
        sleep(1);
    }
}

int main() {
    init_traffic_light();

    while (1) {
        change_traffic_light();
        sleep(LIGHT_CHANGE_DELAY);

        if (rand() % 2 == 0) {
            simulate_pedestrian_crossing();
            sleep(PEDESTRIAN_CROSSING_DELAY);
        }
    }

    return 0;
}