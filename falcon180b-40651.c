//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED_LIGHT_DURATION 10 // seconds
#define GREEN_LIGHT_DURATION 20 // seconds
#define YELLOW_LIGHT_DURATION 5 // seconds
#define NUM_PEDESTRIANS_TO_CROSS 10

// Function prototypes
void initialize();
void change_light(int light_state);
void pedestrian_crossing();

int main() {
    srand(time(NULL));

    initialize();

    while (1) {
        pedestrian_crossing();
        usleep(1000000); // 1 second delay
    }

    return 0;
}

void initialize() {
    printf("Initializing traffic light...\n");
    int random_light_state = rand() % 3;
    change_light(random_light_state);
}

void change_light(int light_state) {
    printf("Changing light state to %d...\n", light_state);

    switch (light_state) {
        case 0:
            printf("Light is now red.\n");
            break;
        case 1:
            printf("Light is now green.\n");
            break;
        case 2:
            printf("Light is now yellow.\n");
            break;
    }
}

void pedestrian_crossing() {
    int num_pedestrians = rand() % NUM_PEDESTRIANS_TO_CROSS + 1;

    printf("Pedestrians crossing...\n");

    for (int i = 0; i < num_pedestrians; i++) {
        printf("Pedestrian %d crossing...\n", i + 1);
    }

    printf("All pedestrians have crossed.\n");
}