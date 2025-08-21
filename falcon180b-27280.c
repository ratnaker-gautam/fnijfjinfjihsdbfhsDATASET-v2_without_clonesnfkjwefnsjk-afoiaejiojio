//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define LIGHT_CYCLE_SECONDS 30
#define LIGHT_CYCLE_MILLISECONDS (LIGHT_CYCLE_SECONDS * 1000)

int main() {
    int light_state = GREEN_LIGHT;
    bool is_pedestrian_crossing = false;
    time_t start_time;

    printf("Welcome to my romantic traffic light controller!\n");
    printf("I will guide you through the streets with my colorful lights.\n");
    printf("Hold my hand and let's cross the road together.\n\n");

    srand(time(NULL));
    start_time = time(NULL);

    while (true) {
        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if (elapsed_seconds >= LIGHT_CYCLE_SECONDS) {
            srand(current_time);
            start_time = current_time;
        }

        if (light_state == GREEN_LIGHT) {
            if (elapsed_seconds >= (LIGHT_CYCLE_SECONDS / 2)) {
                printf("The light is turning yellow...\n");
            } else {
                printf("The light is green, let's go!\n");
            }
        } else if (light_state == YELLOW_LIGHT) {
            printf("The light is yellow, be careful!\n");
        } else {
            printf("The light is red, stop and kiss me.\n");
        }

        if (elapsed_seconds >= (LIGHT_CYCLE_SECONDS / 2)) {
            light_state = YELLOW_LIGHT;
        } else if (elapsed_seconds >= (LIGHT_CYCLE_SECONDS - (LIGHT_CYCLE_SECONDS / 2))) {
            light_state = RED_LIGHT;
        }

        if (is_pedestrian_crossing) {
            if (light_state == RED_LIGHT) {
                printf("I'm sorry, my love, we have to wait.\n");
            } else {
                printf("Let's cross the road hand in hand.\n");
            }
        }

        fflush(stdout);
        usleep(LIGHT_CYCLE_MILLISECONDS / 2);
    }

    return 0;
}