//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

typedef enum {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
} LightState;

void change_light(LightState* current_light) {
    switch(*current_light) {
        case RED_LIGHT:
            *current_light = YELLOW_LIGHT;
            break;
        case YELLOW_LIGHT:
            *current_light = GREEN_LIGHT;
            break;
        case GREEN_LIGHT:
            *current_light = RED_LIGHT;
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));
    LightState current_light = RED_LIGHT;

    while (1) {
        printf("Current light: %s\n", current_light == RED_LIGHT? "red" : current_light == YELLOW_LIGHT? "yellow" : "green");
        fflush(stdout);

        int random_duration = rand() % TOTAL_LIGHT_DURATION + 1;
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light for %d seconds...\n", random_duration);
                fflush(stdout);
                break;
            case YELLOW_LIGHT:
                printf("Yellow light for %d seconds...\n", random_duration);
                fflush(stdout);
                break;
            case GREEN_LIGHT:
                printf("Green light for %d seconds...\n", random_duration);
                fflush(stdout);
                break;
            default:
                break;
        }

        sleep(random_duration);

        change_light(&current_light);
    }

    return 0;
}