//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

int current_light = RED_LIGHT;
int light_change_interval = LIGHT_CHANGE_INTERVAL;

void change_light() {
    switch (current_light) {
        case RED_LIGHT:
            current_light = GREEN_LIGHT;
            printf("Light changed to green\n");
            break;
        case YELLOW_LIGHT:
            current_light = RED_LIGHT;
            printf("Light changed to red\n");
            break;
        case GREEN_LIGHT:
            current_light = YELLOW_LIGHT;
            printf("Light changed to yellow\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    int light_change_time = rand() % light_change_interval + 1;
    printf("Light change interval: %d seconds\n", light_change_interval);

    while (1) {
        printf("Current light: %d\n", current_light);

        if (light_change_time == 0) {
            change_light();
            light_change_time = rand() % light_change_interval + 1;
        }

        light_change_time--;
        sleep(1);
    }

    return 0;
}