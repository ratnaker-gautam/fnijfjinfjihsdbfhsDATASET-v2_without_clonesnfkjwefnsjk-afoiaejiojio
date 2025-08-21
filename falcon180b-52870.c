//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 15

#define NUM_ROADS 4

int current_light[NUM_ROADS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
int light_timer[NUM_ROADS] = {RED_LIGHT_TIME, RED_LIGHT_TIME, RED_LIGHT_TIME, RED_LIGHT_TIME};

void change_light(int road, int new_light) {
    current_light[road] = new_light;
    printf("Light on road %d changed to %d\n", road, new_light);
}

void start_timer(int road) {
    light_timer[road] = current_light[road] == RED_LIGHT? RED_LIGHT_TIME : current_light[road] == YELLOW_LIGHT? YELLOW_LIGHT_TIME : GREEN_LIGHT_TIME;
    printf("Timer for road %d started with %d seconds\n", road, light_timer[road]);
}

void stop_timer(int road) {
    printf("Timer for road %d stopped\n", road);
}

void timer_callback(int road) {
    if (current_light[road] == RED_LIGHT) {
        change_light(road, YELLOW_LIGHT);
        start_timer(road);
    } else if (current_light[road] == YELLOW_LIGHT) {
        change_light(road, GREEN_LIGHT);
        start_timer(road);
    } else if (current_light[road] == GREEN_LIGHT) {
        change_light(road, RED_LIGHT);
        start_timer(road);
    } else {
        printf("Invalid light state for road %d\n", road);
    }
}

int main() {
    srand(time(NULL));
    for (int road = 0; road < NUM_ROADS; road++) {
        current_light[road] = rand() % 3;
        printf("Initial light for road %d is %d\n", road, current_light[road]);
        start_timer(road);
    }
    while (1) {
        for (int road = 0; road < NUM_ROADS; road++) {
            if (light_timer[road] > 0) {
                light_timer[road]--;
            } else {
                timer_callback(road);
            }
        }
        sleep(1);
    }
    return 0;
}