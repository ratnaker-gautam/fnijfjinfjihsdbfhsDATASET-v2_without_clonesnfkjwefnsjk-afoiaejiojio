//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

// Function prototypes
void init_traffic_light(void);
void change_light_state(int);
void red_light_on(int);
void yellow_light_on(int);
void green_light_on(int);

int main(int argc, char *argv[]) {
    init_traffic_light();

    while (1) {
        sleep(TOTAL_CYCLE_DURATION);
        change_light_state(0);
    }

    return 0;
}

void init_traffic_light(void) {
    system("clear");
    printf("Traffic Light Controller\n");
}

void change_light_state(int state) {
    switch (state) {
        case 0:
            red_light_on(0);
            break;
        case 1:
            yellow_light_on(0);
            break;
        case 2:
            green_light_on(0);
            break;
        default:
            printf("Invalid state\n");
            break;
    }
}

void red_light_on(int duration) {
    system("clear");
    printf("Red light is on for %d seconds\n", duration);
    sleep(duration);
}

void yellow_light_on(int duration) {
    system("clear");
    printf("Yellow light is on for %d seconds\n", duration);
    sleep(duration);
}

void green_light_on(int duration) {
    system("clear");
    printf("Green light is on for %d seconds\n", duration);
    sleep(duration);
}