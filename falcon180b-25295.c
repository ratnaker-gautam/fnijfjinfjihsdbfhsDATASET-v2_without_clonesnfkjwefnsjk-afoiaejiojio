//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 5 // seconds

#define NUM_ROADS 4

int light_state[NUM_ROADS] = {RED_LIGHT};
int light_index = 0;

void change_light(int road_index) {
    switch (light_state[road_index]) {
        case RED_LIGHT:
            light_state[road_index] = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            light_state[road_index] = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            light_state[road_index] = YELLOW_LIGHT;
            break;
    }
}

void traffic_light_controller() {
    while (1) {
        for (int i = 0; i < NUM_ROADS; i++) {
            change_light(i);
        }
        printf("Current light state: ");
        for (int i = 0; i < NUM_ROADS; i++) {
            printf("%d ", light_state[i]);
        }
        printf("\n");
        sleep(LIGHT_CHANGE_INTERVAL);
    }
}

int main() {
    srand(time(NULL));
    int road_index = rand() % NUM_ROADS;
    light_state[road_index] = GREEN_LIGHT;
    printf("Starting traffic light controller...\n");
    traffic_light_controller();
    return 0;
}