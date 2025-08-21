//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 0
#define YELLOW 1
#define RED 2

void init_traffic_light(int *lights) {
    srand(time(NULL));
    for (int i = 0; i < 3; i++) {
        lights[i] = 0;
    }
}

void update_traffic_light(int *lights) {
    for (int i = 0; i < 3; i++) {
        if (lights[i] == GREEN) {
            lights[i] = YELLOW;
        } else if (lights[i] == YELLOW) {
            lights[i] = RED;
        } else {
            lights[i] = GREEN;
        }
    }
}

void display_traffic_light(int *lights) {
    for (int i = 0; i < 3; i++) {
        if (lights[i] == GREEN) {
            printf("GREEN\n");
        } else if (lights[i] == YELLOW) {
            printf("YELLOW\n");
        } else {
            printf("RED\n");
        }
    }
}

int main() {
    int lights[3];
    init_traffic_light(lights);

    while (1) {
        update_traffic_light(lights);
        display_traffic_light(lights);
        printf("\n");
        sleep(1);
    }

    return 0;
}