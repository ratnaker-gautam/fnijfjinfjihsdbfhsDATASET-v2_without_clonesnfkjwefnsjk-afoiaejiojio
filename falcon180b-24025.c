//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Traffic Light Controller

int main() {
    int green_light_time = 30;
    int red_light_time = 30;
    int yellow_light_time = 5;
    int current_state = 1; // 1 = green, 2 = yellow, 3 = red
    int state_time = 0;
    int total_time = 0;

    printf("Traffic Light Controller\n");
    printf("Green light time: %d seconds\n", green_light_time);
    printf("Red light time: %d seconds\n", red_light_time);
    printf("Yellow light time: %d seconds\n", yellow_light_time);

    while (1) {
        switch (current_state) {
            case 1: // Green light
                printf("Green light is on\n");
                state_time = green_light_time;
                break;
            case 2: // Yellow light
                printf("Yellow light is on\n");
                state_time = yellow_light_time;
                break;
            case 3: // Red light
                printf("Red light is on\n");
                state_time = red_light_time;
                break;
        }

        total_time += state_time;
        printf("Total time: %d seconds\n", total_time);

        if (state_time == 0) {
            current_state++;
            if (current_state > 3) {
                current_state = 1;
            }
            state_time = current_state * (green_light_time + red_light_time + yellow_light_time);
        }

        state_time--;
        usleep(1000000); // Sleep for 1 second
    }

    return 0;
}