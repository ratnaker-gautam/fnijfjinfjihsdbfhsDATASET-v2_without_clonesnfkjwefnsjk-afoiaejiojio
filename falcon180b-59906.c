//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

int light_state[NUM_LIGHTS] = {RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT, PEDESTRIAN_LIGHT};
int light_index = 0;

void change_light() {
    switch(light_state[light_index]) {
        case RED_LIGHT:
            light_state[light_index] = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            light_state[light_index] = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            light_state[light_index] = YELLOW_LIGHT;
            break;
        case PEDESTRIAN_LIGHT:
            light_state[light_index] = GREEN_LIGHT;
            break;
    }
    light_index++;
    if(light_index >= NUM_LIGHTS) {
        light_index = 0;
    }
}

void signal_handler(int sig) {
    printf("Caught signal %d\n", sig);
    exit(0);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    signal(SIGINT, signal_handler);

    while(1) {
        printf("Current light state: ");
        for(int i = 0; i < NUM_LIGHTS; i++) {
            printf("%d ", light_state[i]);
        }
        printf("\n");

        change_light();
        sleep(1);
    }

    return 0;
}