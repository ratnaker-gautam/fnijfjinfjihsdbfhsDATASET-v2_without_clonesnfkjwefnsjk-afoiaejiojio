//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED "Red"
#define YELLOW "Yellow"
#define GREEN "Green"
#define PEDESTRIAN_RED "Pedestrian Red"
#define PEDESTRIAN_GREEN "Pedestrian Green"
#define PEDESTRIAN_FLASHING_RED "Pedestrian Flashing Red"

enum traffic_light_state {
    STATE_RED_TO_GREEN,
    STATE_GREEN_TO_YELLOW,
    STATE_YELLOW_TO_RED,
    STATE_PEDESTRIAN_RED_TO_GREEN,
    STATE_PEDESTRIAN_GREEN_TO_RED,
    STATE_PEDESTRIAN_RED_TO_FLASHING,
    STATE_PEDESTRIAN_FLASHING_TO_RED,
    STATE_MAX
};

enum traffic_light_state current_state;
int green_duration;
int yellow_duration;
int red_duration;
int pedestrian_green_duration;
int pedestrian_red_duration;
int pedestrian_flashing_red_duration;

void change_state(enum traffic_light_state new_state) {
    current_state = new_state;
}

void start_traffic_light() {
    int seed;
    time_t now;

    time(&now);
    seed = now % 100;
    srand(seed);

    green_duration = rand() % 5 + 5;
    yellow_duration = rand() % 3 + 2;
    red_duration = rand() % 5 + 5;
    pedestrian_green_duration = rand() % 5 + 5;
    pedestrian_red_duration = rand() % 5 + 5;
    pedestrian_flashing_red_duration = rand() % 3 + 2;

    change_state(STATE_RED_TO_GREEN);
}

void run_traffic_light() {
    while (1) {
        switch (current_state) {
            case STATE_RED_TO_GREEN:
                printf("Traffic light is red\n");
                sleep(red_duration);
                change_state(STATE_GREEN_TO_YELLOW);
                break;
            case STATE_GREEN_TO_YELLOW:
                printf("Traffic light is green\n");
                sleep(green_duration);
                change_state(STATE_YELLOW_TO_RED);
                break;
            case STATE_YELLOW_TO_RED:
                printf("Traffic light is yellow\n");
                sleep(yellow_duration);
                change_state(STATE_RED_TO_GREEN);
                break;
            case STATE_PEDESTRIAN_RED_TO_GREEN:
                printf("Pedestrian light is red\n");
                sleep(pedestrian_red_duration);
                change_state(STATE_PEDESTRIAN_GREEN_TO_RED);
                break;
            case STATE_PEDESTRIAN_GREEN_TO_RED:
                printf("Pedestrian light is green\n");
                sleep(pedestrian_green_duration);
                change_state(STATE_PEDESTRIAN_RED_TO_FLASHING);
                break;
            case STATE_PEDESTRIAN_RED_TO_FLASHING:
                printf("Pedestrian light is flashing red\n");
                sleep(pedestrian_flashing_red_duration);
                change_state(STATE_PEDESTRIAN_FLASHING_TO_RED);
                break;
            case STATE_PEDESTRIAN_FLASHING_TO_RED:
                printf("Pedestrian light is red\n");
                sleep(pedestrian_red_duration);
                change_state(STATE_PEDESTRIAN_RED_TO_GREEN);
                break;
            default:
                break;
        }
    }
}

int main() {
    start_traffic_light();
    run_traffic_light();

    return 0;
}