//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

void light_change(int* light_state) {
    switch(*light_state) {
        case RED_LIGHT:
            *light_state = GREEN_LIGHT;
            break;
        case GREEN_LIGHT:
            *light_state = YELLOW_LIGHT;
            break;
        case YELLOW_LIGHT:
            *light_state = RED_LIGHT;
            break;
        default:
            break;
    }
}

int main() {
    int light_state = RED_LIGHT;
    time_t start_time = time(NULL);

    while(1) {
        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if(elapsed_seconds >= LIGHT_CHANGE_INTERVAL) {
            light_change(&light_state);
            start_time = current_time;
        }

        printf("Current light state: ");
        switch(light_state) {
            case RED_LIGHT:
                printf("red\n");
                break;
            case YELLOW_LIGHT:
                printf("yellow\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
                break;
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}