//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int light = RED_LIGHT;
    int duration = 5;
    int wait_time = 3;

    srand(time(NULL));
    printf("Traffic Light Controller\n");

    while (1) {
        printf("Current light: %d\n", light);

        switch (light) {
            case RED_LIGHT:
                printf("Red light on for %d seconds...\n", duration);
                for (int i = 0; i < duration; i++) {
                    printf("%d", i + 1);
                    fflush(stdout);
                    wait_time = rand() % 3 + 1;
                    sleep(wait_time);
                }
                light = YELLOW_LIGHT;
                break;

            case YELLOW_LIGHT:
                printf("Yellow light on for %d seconds...\n", duration);
                for (int i = 0; i < duration; i++) {
                    printf("%d", i + 1);
                    fflush(stdout);
                    wait_time = rand() % 3 + 1;
                    sleep(wait_time);
                }
                light = GREEN_LIGHT;
                break;

            case GREEN_LIGHT:
                printf("Green light on for %d seconds...\n", duration);
                for (int i = 0; i < duration; i++) {
                    printf("%d", i + 1);
                    fflush(stdout);
                    wait_time = rand() % 3 + 1;
                    sleep(wait_time);
                }
                light = RED_LIGHT;
                break;
        }
    }

    return 0;
}