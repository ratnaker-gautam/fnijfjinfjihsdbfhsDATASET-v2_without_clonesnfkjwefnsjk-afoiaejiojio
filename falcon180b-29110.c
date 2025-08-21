//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

void initialize(int* light) {
    *light = RED_LIGHT;
}

void change_light(int* light) {
    switch(*light) {
        case RED_LIGHT:
            *light = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            *light = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            *light = YELLOW_LIGHT;
            break;
    }
}

int main() {
    int light = RED_LIGHT;
    srand(time(NULL));

    initialize(&light);

    while (1) {
        printf("Current light: %d\n", light);
        fflush(stdout);
        switch (light) {
            case RED_LIGHT:
                printf("Stop!\n");
                break;
            case YELLOW_LIGHT:
                printf("Slow down!\n");
                break;
            case GREEN_LIGHT:
                printf("Go!\n");
                break;
        }
        sleep(LIGHT_CHANGE_INTERVAL);
        change_light(&light);
    }

    return 0;
}