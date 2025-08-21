//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define NUM_LIGHTS 4

int main() {
    int lights[NUM_LIGHTS] = {RED, YELLOW, GREEN, PEDESTRIAN};
    int current_light = 0;
    int num_cars_waiting = 0;
    int num_pedestrians_waiting = 0;

    srand(time(NULL));

    while (1) {
        printf("Current light: %s\n", (lights[current_light] == RED)? "RED" : (lights[current_light] == YELLOW)? "YELLOW" : (lights[current_light] == GREEN)? "GREEN" : "PEDESTRIAN");
        printf("Number of cars waiting: %d\n", num_cars_waiting);
        printf("Number of pedestrians waiting: %d\n", num_pedestrians_waiting);

        if (lights[current_light] == RED) {
            if (num_cars_waiting == 0 && num_pedestrians_waiting == 0) {
                lights[current_light] = GREEN;
            }
        } else if (lights[current_light] == YELLOW) {
            if (num_cars_waiting == 0 && num_pedestrians_waiting == 0) {
                lights[current_light] = RED;
            }
        } else if (lights[current_light] == GREEN) {
            if (num_cars_waiting == 0 && num_pedestrians_waiting == 0) {
                lights[current_light] = YELLOW;
            } else if (num_pedestrians_waiting > 0) {
                lights[current_light] = PEDESTRIAN;
            }
        } else if (lights[current_light] == PEDESTRIAN) {
            if (num_pedestrians_waiting == 0) {
                lights[current_light] = GREEN;
            }
        }

        if (lights[current_light] == RED) {
            num_cars_waiting++;
        } else if (lights[current_light] == GREEN || lights[current_light] == YELLOW) {
            num_cars_waiting--;
        } else if (lights[current_light] == PEDESTRIAN) {
            num_pedestrians_waiting++;
        } else {
            num_pedestrians_waiting--;
        }

        current_light = (current_light + 1) % NUM_LIGHTS;

        sleep(1);
    }

    return 0;
}