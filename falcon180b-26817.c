//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void traffic_light_controller(void);

int main(void) {
    srand(time(NULL));
    traffic_light_controller();
    return 0;
}

void traffic_light_controller(void) {
    int state = 0;
    int timer = rand() % 10 + 5;
    int pedestrian_pressed = 0;

    while (1) {
        switch (state) {
            case 0:
                printf("Traffic light is green for vehicles.\n");
                printf("Pedestrians must wait.\n");
                usleep(1000000 * timer);
                state = 1;
                break;
            case 1:
                printf("Traffic light is red for vehicles.\n");
                printf("Pedestrians can cross.\n");
                usleep(1000000 * timer);
                state = 2;
                break;
            case 2:
                printf("Traffic light is green for pedestrians.\n");
                printf("Vehicles must wait.\n");
                usleep(1000000 * timer);
                state = 3;
                break;
            case 3:
                printf("Traffic light is red for pedestrians.\n");
                printf("Vehicles can go.\n");
                usleep(1000000 * timer);
                state = 0;
                break;
        }

        if (pedestrian_pressed) {
            state = 2;
            pedestrian_pressed = 0;
        }
    }
}