//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 15

int main() {
    int state = GREEN;
    int timer = GREEN_TIME;
    int cycle_time = GREEN_TIME + YELLOW_TIME + RED_TIME;
    int cycle_count = 0;
    int light_count = 0;
    int car_count = 0;

    // Initialize random seed
    srand(time(NULL));

    while (1) {
        printf("Cycle %d\n", cycle_count);
        printf("State: ");
        switch (state) {
            case GREEN:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case RED:
                printf("Red\n");
                break;
        }

        printf("Light Count: %d\n", light_count);
        printf("Car Count: %d\n", car_count);

        // Update state
        switch (state) {
            case GREEN:
                state = YELLOW;
                break;
            case YELLOW:
                state = RED;
                break;
            case RED:
                state = GREEN;
                break;
        }

        // Update timer
        if (timer > 0) {
            timer--;
        } else {
            timer = state * 1000;
        }

        // Update cycle count
        if (timer == 0) {
            cycle_count++;
        }

        // Update light count
        if (state == GREEN) {
            light_count++;
        } else {
            light_count = 0;
        }

        // Update car count
        if (state == GREEN && light_count >= 5) {
            car_count++;
            light_count = 0;
        } else if (state!= GREEN) {
            car_count = 0;
        }

        // Add some randomness
        if (rand() % 10 == 0) {
            car_count++;
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}