//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2

int main() {
    int current_light = GREEN_LIGHT;
    int duration = GREEN_LIGHT_DURATION;
    int countdown = 0;
    int random_duration;
    int random_countdown;
    int random_light;

    srand(time(NULL));

    while (1) {
        printf("Current light: %d\n", current_light);
        printf("Duration: %d seconds\n", duration);
        printf("Countdown: %d seconds\n", countdown);

        if (countdown == 0) {
            random_duration = rand() % 30 + 1;
            random_countdown = random_duration;
            random_light = rand() % 3;

            switch (random_light) {
                case RED_LIGHT:
                    printf("Switching to red light\n");
                    current_light = RED_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    printf("Switching to yellow light\n");
                    current_light = YELLOW_LIGHT;
                    break;
                case GREEN_LIGHT:
                    printf("Switching to green light\n");
                    current_light = GREEN_LIGHT;
                    break;
            }

            printf("New duration: %d seconds\n", random_duration);
            printf("New countdown: %d seconds\n", random_countdown);

            if (random_light == RED_LIGHT) {
                duration = RED_LIGHT_DURATION;
            } else if (random_light == YELLOW_LIGHT) {
                duration = YELLOW_LIGHT_DURATION;
            } else {
                duration = GREEN_LIGHT_DURATION;
            }

            countdown = random_countdown;
        }

        countdown--;
        if (countdown == 0) {
            current_light++;
        }

        if (current_light == RED_LIGHT) {
            printf("RED LIGHT ON\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("YELLOW LIGHT ON\n");
        } else {
            printf("GREEN LIGHT ON\n");
        }

        sleep(1);
    }

    return 0;
}