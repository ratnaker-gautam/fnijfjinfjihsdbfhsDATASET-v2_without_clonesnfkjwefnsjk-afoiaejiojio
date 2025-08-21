//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

// Function prototypes
void initialize_lights(void);
void change_lights(int light_state);

int main() {
    int light_state = 0;
    time_t start_time, end_time;

    printf("Starting traffic light controller\n");
    start_time = time(NULL);
    initialize_lights();

    // Main loop
    while (1) {
        change_lights(light_state);
        light_state = (light_state + 1) % 3;
        end_time = time(NULL);

        if (difftime(end_time, start_time) >= TOTAL_CYCLE_DURATION) {
            start_time = end_time;
        }
    }

    return 0;
}

void initialize_lights(void) {
    printf("Initializing lights...\n");
    printf("Red light on\n");
    sleep(RED_LIGHT_DURATION);
    printf("Yellow light on\n");
    sleep(YELLOW_LIGHT_DURATION);
    printf("Green light on\n");
}

void change_lights(int light_state) {
    switch (light_state) {
        case 0:
            printf("Red light off\n");
            printf("Yellow light on\n");
            sleep(YELLOW_LIGHT_DURATION);
            printf("Green light on\n");
            break;
        case 1:
            printf("Yellow light off\n");
            printf("Green light off\n");
            printf("Red light on\n");
            sleep(RED_LIGHT_DURATION);
            break;
        case 2:
            printf("Green light off\n");
            printf("Red light off\n");
            printf("Yellow light on\n");
            sleep(YELLOW_LIGHT_DURATION);
            break;
    }
}