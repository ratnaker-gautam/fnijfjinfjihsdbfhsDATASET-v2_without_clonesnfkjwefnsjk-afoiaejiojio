//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRAFFIC_LIGHTS 4

typedef struct {
    char* name;
    int current_state;
    int next_state;
    int time_to_change;
} traffic_light_t;

void print_traffic_light(traffic_light_t* traffic_light) {
    printf("Traffic light: %s\n", traffic_light->name);
    printf("  Current state: %d\n", traffic_light->current_state);
    printf("  Next state: %d\n", traffic_light->next_state);
    printf("  Time to change: %d\n", traffic_light->time_to_change);
}

void update_traffic_lights(traffic_light_t* traffic_lights, int num_traffic_lights) {
    int i;
    for (i = 0; i < num_traffic_lights; i++) {
        traffic_light_t* traffic_light = &traffic_lights[i];
        if (traffic_light->time_to_change > 0) {
            traffic_light->time_to_change--;
        } else {
            traffic_light->current_state = traffic_light->next_state;
            traffic_light->time_to_change = rand() % 10;
        }
    }
}

int main() {
    srand(time(NULL));

    traffic_light_t traffic_lights[MAX_TRAFFIC_LIGHTS] = {
        { "Red", 0, 1, 0 },
        { "Green", 0, 2, 0 },
        { "Yellow", 0, 3, 0 },
        { "Red", 0, 1, 0 }
    };

    int num_traffic_lights = sizeof(traffic_lights) / sizeof(traffic_light_t);

    while (1) {
        update_traffic_lights(traffic_lights, num_traffic_lights);
        for (int i = 0; i < num_traffic_lights; i++) {
            print_traffic_light(&traffic_lights[i]);
        }
        printf("\n");
        sleep(1);
    }

    return 0;
}