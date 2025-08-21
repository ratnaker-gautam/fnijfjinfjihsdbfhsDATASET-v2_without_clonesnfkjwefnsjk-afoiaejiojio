//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define CROSS_ROAD 1
#define PEDESTRIAN_CROSSING 2
#define EMPTY 0

#define MAX_WAIT_TIME 10
#define MIN_WAIT_TIME 1

struct traffic_light {
    int state;
    int duration;
    int wait_time;
};

struct traffic_light traffic_lights[2];

void init_traffic_lights() {
    srand(time(NULL));
    traffic_lights[0].state = RED_LIGHT;
    traffic_lights[0].duration = rand() % MAX_WAIT_TIME + MIN_WAIT_TIME;
    traffic_lights[0].wait_time = 0;

    traffic_lights[1].state = RED_LIGHT;
    traffic_lights[1].duration = rand() % MAX_WAIT_TIME + MIN_WAIT_TIME;
    traffic_lights[1].wait_time = 0;
}

void change_traffic_light(struct traffic_light* tl, int new_state) {
    tl->state = new_state;
    tl->wait_time = 0;
    tl->duration = rand() % MAX_WAIT_TIME + MIN_WAIT_TIME;
}

void update_traffic_lights() {
    for (int i = 0; i < 2; i++) {
        traffic_lights[i].wait_time++;
        if (traffic_lights[i].wait_time >= traffic_lights[i].duration) {
            change_traffic_light(&traffic_lights[i], (traffic_lights[i].state + 1) % 3);
        }
    }
}

int main() {
    init_traffic_lights();

    while (1) {
        system("clear");
        printf("Traffic Light Controller\n");
        printf("Crossroad 1: ");
        if (traffic_lights[0].state == RED_LIGHT) {
            printf("Stop\n");
        } else if (traffic_lights[0].state == YELLOW_LIGHT) {
            printf("Slow down\n");
        } else {
            printf("Go\n");
        }
        printf("Crossroad 2: ");
        if (traffic_lights[1].state == RED_LIGHT) {
            printf("Stop\n");
        } else if (traffic_lights[1].state == YELLOW_LIGHT) {
            printf("Slow down\n");
        } else {
            printf("Go\n");
        }
        printf("\n");

        update_traffic_lights();
        usleep(1000000 / 60); // 60 FPS
    }

    return 0;
}