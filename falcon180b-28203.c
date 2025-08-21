//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10 // seconds
#define YELLOW_LIGHT_DURATION 3 // seconds
#define GREEN_LIGHT_DURATION 20 // seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

enum TrafficLightColor {
    RED,
    YELLOW,
    GREEN
};

void print_light(enum TrafficLightColor color) {
    switch (color) {
        case RED:
            printf("R");
            break;
        case YELLOW:
            printf("Y");
            break;
        case GREEN:
            printf("G");
            break;
        default:
            printf("?");
            break;
    }
}

void traffic_light_controller(int duration_seconds) {
    enum TrafficLightColor current_color = RED;
    int seconds_remaining = duration_seconds;

    while (seconds_remaining > 0) {
        switch (current_color) {
            case RED:
                printf("Current traffic light color: red (%.0f seconds remaining)\n", seconds_remaining);
                break;
            case YELLOW:
                printf("Current traffic light color: yellow (%.0f seconds remaining)\n", seconds_remaining);
                break;
            case GREEN:
                printf("Current traffic light color: green (%.0f seconds remaining)\n", seconds_remaining);
                break;
            default:
                printf("Invalid traffic light color: %d (%.0f seconds remaining)\n", current_color, seconds_remaining);
                break;
        }

        if (current_color == RED) {
            current_color = YELLOW;
        } else if (current_color == YELLOW) {
            current_color = GREEN;
        } else if (current_color == GREEN) {
            current_color = RED;
        }

        seconds_remaining--;
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    int total_cycle_duration_seconds = TOTAL_CYCLE_DURATION + rand() % 10; // add some randomness to the total cycle duration

    traffic_light_controller(total_cycle_duration_seconds);

    return 0;
}