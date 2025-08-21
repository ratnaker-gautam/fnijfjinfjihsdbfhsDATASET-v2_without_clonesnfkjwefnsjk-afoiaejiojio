//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

void traffic_light_controller(int *current_light, int *next_light) {
    if (*current_light == RED_LIGHT) {
        *next_light = GREEN_LIGHT;
    } else if (*current_light == GREEN_LIGHT) {
        *next_light = YELLOW_LIGHT;
    } else if (*current_light == YELLOW_LIGHT) {
        *next_light = RED_LIGHT;
    }
}

void print_traffic_light(int light) {
    if (light == RED_LIGHT) {
        printf("RED LIGHT\n");
    } else if (light == YELLOW_LIGHT) {
        printf("YELLOW LIGHT\n");
    } else if (light == GREEN_LIGHT) {
        printf("GREEN LIGHT\n");
    }
}

int main() {
    srand(time(NULL));
    int current_light = RED_LIGHT;
    int next_light;

    while (1) {
        traffic_light_controller(&current_light, &next_light);
        printf("Current light: ");
        print_traffic_light(current_light);
        printf("Next light: ");
        print_traffic_light(next_light);
        printf("\n");

        int random_number = rand() % 10;
        if (random_number == 0) {
            printf("Emergency vehicle passing. All lights turn red.\n");
            current_light = RED_LIGHT;
            next_light = RED_LIGHT;
        }

        sleep(1);
    }

    return 0;
}