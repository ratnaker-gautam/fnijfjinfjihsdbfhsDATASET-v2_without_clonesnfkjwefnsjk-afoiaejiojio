//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT_DURATION 10 // in seconds
#define GREEN_LIGHT_DURATION 20 // in seconds
#define YELLOW_LIGHT_DURATION 3 // in seconds
#define PEDESTRIAN_LIGHT_DURATION 15 // in seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + GREEN_LIGHT_DURATION + YELLOW_LIGHT_DURATION + PEDESTRIAN_LIGHT_DURATION)

// Function prototypes
void initialize_lights();
void set_red_light();
void set_green_light();
void set_yellow_light();
void set_pedestrian_light();

int main() {
    srand(time(NULL));
    initialize_lights();

    while (true) {
        set_red_light();
        printf("Red light is on.\n");
        sleep(RED_LIGHT_DURATION);

        set_green_light();
        printf("Green light is on.\n");
        sleep(GREEN_LIGHT_DURATION);

        set_yellow_light();
        printf("Yellow light is on.\n");
        sleep(YELLOW_LIGHT_DURATION);

        set_pedestrian_light();
        printf("Pedestrian light is on.\n");
        sleep(PEDESTRIAN_LIGHT_DURATION);
    }

    return 0;
}

void initialize_lights() {
    printf("Initializing traffic lights...\n");
}

void set_red_light() {
    printf("Setting red light...\n");
}

void set_green_light() {
    printf("Setting green light...\n");
}

void set_yellow_light() {
    printf("Setting yellow light...\n");
}

void set_pedestrian_light() {
    printf("Setting pedestrian light...\n");
}