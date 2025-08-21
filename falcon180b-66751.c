//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 40
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void light_cycle(int light) {
    switch (light) {
        case RED:
            printf("Red light is on\n");
            break;
        case YELLOW:
            printf("Yellow light is on\n");
            break;
        case GREEN:
            printf("Green light is on\n");
            break;
    }
}

void traffic_light_controller() {
    int current_light = RED;
    time_t start_time = time(NULL);
    while (difftime(time(NULL), start_time) < TOTAL_CYCLE_DURATION) {
        switch (current_light) {
            case RED:
                printf("Pedestrians can cross\n");
                light_cycle(RED);
                current_light = YELLOW;
                break;
            case YELLOW:
                printf("Cars must slow down\n");
                light_cycle(YELLOW);
                current_light = GREEN;
                break;
            case GREEN:
                printf("Cars can go\n");
                light_cycle(GREEN);
                current_light = RED;
                break;
        }
        sleep(1);
    }
}

int main() {
    printf("Traffic light controller starting...\n");
    traffic_light_controller();
    printf("Traffic light controller stopping.\n");
    return 0;
}