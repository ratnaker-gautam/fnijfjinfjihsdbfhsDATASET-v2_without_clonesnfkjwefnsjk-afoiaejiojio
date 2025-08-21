//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 25
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

void print_traffic_light_state(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("RED\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    TrafficLightState current_state = RED;
    int cycle_count = 0;

    while (1) {
        if (cycle_count == TOTAL_CYCLE_DURATION) {
            cycle_count = 0;
            current_state = (TrafficLightState)rand() % 3;
        }

        print_traffic_light_state(current_state);

        switch (current_state) {
            case RED:
                printf("Stopped\n");
                break;
            case YELLOW:
                printf("Slowing down\n");
                break;
            case GREEN:
                printf("Go\n");
                break;
        }

        fflush(stdout);
        sleep(1);

        cycle_count++;
    }

    return 0;
}