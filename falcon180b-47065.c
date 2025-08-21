//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define RED_LIGHT_DURATION 20
#define TOTAL_DURATION (GREEN_LIGHT_DURATION + YELLOW_LIGHT_DURATION + RED_LIGHT_DURATION)

void print_light_status(char light) {
    switch (light) {
        case 'G':
            printf("Green light is on\n");
            break;
        case 'Y':
            printf("Yellow light is on\n");
            break;
        case 'R':
            printf("Red light is on\n");
            break;
        default:
            printf("No light is on\n");
            break;
    }
}

void change_light(char* lights, int index) {
    if (*lights == 'G') {
        *lights = 'Y';
    } else if (*lights == 'Y') {
        *lights = 'R';
    } else if (*lights == 'R') {
        *lights = 'G';
    }
}

void traffic_light_controller(char* lights) {
    int i = 0;
    while (1) {
        printf("Current light status: ");
        print_light_status(*lights);
        sleep(1);

        if (i == TOTAL_DURATION) {
            i = 0;
        }

        switch (*lights) {
            case 'G':
                if (i == GREEN_LIGHT_DURATION) {
                    change_light(lights, 0);
                }
                break;
            case 'Y':
                if (i == YELLOW_LIGHT_DURATION) {
                    change_light(lights, 1);
                }
                break;
            case 'R':
                if (i == RED_LIGHT_DURATION) {
                    change_light(lights, 2);
                }
                break;
        }

        i++;
    }
}

int main() {
    char lights[] = "G";
    traffic_light_controller(lights);

    return 0;
}