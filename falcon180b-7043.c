//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 20
#define TOTAL_TIME (GREEN_TIME + YELLOW_TIME + RED_TIME)

typedef struct {
    int id;
    int time_left;
} light;

void init_lights(light lights[], int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        lights[i].id = i;
        lights[i].time_left = GREEN_TIME;
    }
}

int main() {
    int num_lights = 4;
    light lights[num_lights];
    init_lights(lights, num_lights);

    while (1) {
        for (int i = 0; i < num_lights; i++) {
            if (lights[i].time_left == GREEN_TIME) {
                printf("Light %d is green\n", lights[i].id);
            } else if (lights[i].time_left == YELLOW_TIME) {
                printf("Light %d is yellow\n", lights[i].id);
            } else if (lights[i].time_left == RED_TIME) {
                printf("Light %d is red\n", lights[i].id);
            }
        }

        for (int i = 0; i < num_lights; i++) {
            lights[i].time_left--;

            if (lights[i].time_left <= 0) {
                lights[i].time_left = GREEN_TIME;
            }
        }

        sleep(TOTAL_TIME / 1000);
    }

    return 0;
}