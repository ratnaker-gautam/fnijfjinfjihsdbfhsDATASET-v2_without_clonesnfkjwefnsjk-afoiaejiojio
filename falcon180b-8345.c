//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7
#define TOTAL_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void print_light_status(int current_light) {
    switch(current_light) {
        case 1:
            printf("The light is red.\n");
            break;
        case 2:
            printf("The light is yellow.\n");
            break;
        case 3:
            printf("The light is green.\n");
            break;
        default:
            printf("Invalid light status.\n");
            break;
    }
}

int main() {
    int current_light = 1;
    int duration_counter = 0;

    srand(time(NULL));

    while(1) {
        duration_counter++;

        if(duration_counter == RED_LIGHT_DURATION) {
            current_light = 2;
            duration_counter = 0;
        } else if(duration_counter == YELLOW_LIGHT_DURATION) {
            current_light = 3;
            duration_counter = 0;
        } else if(duration_counter == TOTAL_DURATION) {
            current_light = 1;
            duration_counter = 0;
        }

        print_light_status(current_light);

        sleep(1);
    }

    return 0;
}