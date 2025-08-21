//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define DELAY_RED_TO_GREEN 5
#define DELAY_GREEN_TO_YELLOW 3
#define DELAY_YELLOW_TO_RED 5

void traffic_light(int state) {
    switch (state) {
        case RED:
            printf("Traffic light is RED\n");
            break;
        case YELLOW:
            printf("Traffic light is YELLOW\n");
            break;
        case GREEN:
            printf("Traffic light is GREEN\n");
            break;
    }
}

void change_traffic_light(int current_state) {
    int next_state;

    if (current_state == RED) {
        next_state = GREEN;
    } else if (current_state == GREEN) {
        next_state = YELLOW;
    } else if (current_state == YELLOW) {
        next_state = RED;
    }

    printf("Traffic light is changing to %d\n", next_state);
    sleep(1);
    traffic_light(next_state);
}

int main() {
    srand(time(NULL));

    int current_state = rand() % 3;

    while (1) {
        printf("Current traffic light state: %d\n", current_state);
        traffic_light(current_state);

        switch (current_state) {
            case RED:
                printf("Waiting for %d seconds...\n", DELAY_RED_TO_GREEN);
                sleep(DELAY_RED_TO_GREEN);
                change_traffic_light(current_state);
                break;
            case YELLOW:
                printf("Waiting for %d seconds...\n", DELAY_YELLOW_TO_RED);
                sleep(DELAY_YELLOW_TO_RED);
                change_traffic_light(current_state);
                break;
            case GREEN:
                printf("Waiting for %d seconds...\n", DELAY_GREEN_TO_YELLOW);
                sleep(DELAY_GREEN_TO_YELLOW);
                change_traffic_light(current_state);
                break;
        }
    }

    return 0;
}