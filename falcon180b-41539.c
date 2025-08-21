//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3

void traffic_light_controller(void) {
    int red_light_duration = RED_LIGHT_DURATION;
    int green_light_duration = GREEN_LIGHT_DURATION;
    int yellow_light_duration = YELLOW_LIGHT_DURATION;
    int current_light = 0;

    while (1) {
        switch (current_light) {
            case 0:
                printf("Red light is on\n");
                fflush(stdout);
                sleep(red_light_duration);
                current_light = 1;
                break;
            case 1:
                printf("Green light is on\n");
                fflush(stdout);
                sleep(green_light_duration);
                current_light = 2;
                break;
            case 2:
                printf("Yellow light is on\n");
                fflush(stdout);
                sleep(yellow_light_duration);
                current_light = 0;
                break;
        }
    }
}

int main() {
    srand(time(NULL));
    int num_lights = rand() % 3 + 1;

    printf("There are %d traffic lights\n", num_lights);
    fflush(stdout);

    for (int i = 0; i < num_lights; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    }

    return 0;
}