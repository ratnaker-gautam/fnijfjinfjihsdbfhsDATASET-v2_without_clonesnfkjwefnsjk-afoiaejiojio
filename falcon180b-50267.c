//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 5 // seconds

// Function prototypes
void light_change(int* light_state);
void light_change_callback(int* light_state);

int main() {
    int light_state = RED_LIGHT;
    time_t start_time = time(NULL);
    struct tm* start_tm = localtime(&start_time);

    printf("Traffic light controller initialized at %s\n", asctime(start_tm));

    while (1) { // Infinite loop
        light_change(&light_state);
        printf("Current light state: %d\n", light_state);
        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}

void light_change(int* light_state) {
    switch (*light_state) {
        case RED_LIGHT:
            *light_state = GREEN_LIGHT;
            printf("Light changed from red to green\n");
            break;
        case YELLOW_LIGHT:
            *light_state = RED_LIGHT;
            printf("Light changed from yellow to red\n");
            break;
        case GREEN_LIGHT:
            *light_state = YELLOW_LIGHT;
            printf("Light changed from green to yellow\n");
            break;
        default:
            printf("Invalid light state\n");
            exit(1);
    }
}

void light_change_callback(int* light_state) {
    light_change(light_state);
}