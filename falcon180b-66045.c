//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_request = 0;
    int pedestrian_timer = 0;

    printf("Welcome to the Medieval Traffic Light Controller!\n");
    printf("----------------------------------------------\n");

    while (1) {
        system("clear");

        printf("Current Light: ");

        if (current_light == RED_LIGHT) {
            printf("RED\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("YELLOW\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("GREEN\n");
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("PEDESTRIAN\n");
        }

        printf("Pedestrian Request: %d\n", pedestrian_request);
        printf("Pedestrian Timer: %d\n", pedestrian_timer);

        if (current_light == RED_LIGHT) {
            printf("Waiting for 10 seconds...\n");
            for (int i = 0; i < 10; i++) {
                printf("%d...\n", 10 - i);
                sleep(1);
            }
            current_light = GREEN_LIGHT;
            pedestrian_request = 0;
            pedestrian_timer = 0;
        } else if (current_light == GREEN_LIGHT) {
            printf("Waiting for 20 seconds...\n");
            for (int i = 0; i < 20; i++) {
                printf("%d...\n", 20 - i);
                sleep(1);
            }
            current_light = YELLOW_LIGHT;
            pedestrian_request = 0;
            pedestrian_timer = 0;
        } else if (current_light == YELLOW_LIGHT) {
            printf("Waiting for 5 seconds...\n");
            for (int i = 0; i < 5; i++) {
                printf("%d...\n", 5 - i);
                sleep(1);
            }
            current_light = RED_LIGHT;
            pedestrian_request = 0;
            pedestrian_timer = 0;
        } else if (current_light == PEDESTRIAN_LIGHT) {
            if (pedestrian_request == 1) {
                printf("Pedestrians crossing...\n");
                for (int i = 0; i < 10; i++) {
                    printf("%d...\n", 10 - i);
                    sleep(1);
                }
                current_light = YELLOW_LIGHT;
                pedestrian_request = 0;
                pedestrian_timer = 0;
            } else if (pedestrian_request == 0 && pedestrian_timer == 0) {
                printf("No pedestrian request...\n");
            } else {
                pedestrian_timer++;
                if (pedestrian_timer == 10) {
                    printf("Pedestrian request granted...\n");
                    current_light = PEDESTRIAN_LIGHT;
                    pedestrian_request = 1;
                    pedestrian_timer = 0;
                } else {
                    printf("%d seconds until pedestrian request granted...\n", 10 - pedestrian_timer);
                }
            }
        }

        sleep(1);
    }

    return 0;
}