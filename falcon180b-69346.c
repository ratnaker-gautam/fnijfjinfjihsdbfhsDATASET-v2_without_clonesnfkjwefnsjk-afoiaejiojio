//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define EMERGENCY 5

int main() {
    int state = RED;
    int timer = 0;
    int ped_timer = 0;
    int emergency_timer = 0;

    while (1) {
        if (state == RED) {
            printf("Traffic light is red\n");
            timer = rand() % 5 + 5; // Randomize the red light duration between 5 and 10 seconds
            state = GREEN;
        } else if (state == GREEN) {
            printf("Traffic light is green\n");
            timer = rand() % 10 + 10; // Randomize the green light duration between 10 and 20 seconds
            state = YELLOW;
        } else if (state == YELLOW) {
            printf("Traffic light is yellow\n");
            timer = 3; // Yellow light duration is always 3 seconds
            state = RED;
        } else if (state == PEDESTRIAN) {
            printf("Pedestrian crossing\n");
            ped_timer = rand() % 10 + 10; // Randomize the pedestrian crossing duration between 10 and 20 seconds
            state = GREEN;
        } else if (state == EMERGENCY) {
            printf("Emergency vehicle approaching\n");
            emergency_timer = rand() % 5 + 5; // Randomize the emergency vehicle duration between 5 and 10 seconds
            state = RED;
        }

        if (state == RED || state == GREEN || state == YELLOW) {
            printf("Light duration: %d seconds\n", timer);
        } else if (state == PEDESTRIAN) {
            printf("Pedestrian crossing duration: %d seconds\n", ped_timer);
        } else if (state == EMERGENCY) {
            printf("Emergency vehicle duration: %d seconds\n", emergency_timer);
        }

        if (timer > 0) {
            timer--;
        } else if (ped_timer > 0) {
            ped_timer--;
        } else if (emergency_timer > 0) {
            emergency_timer--;
        }

        if (timer == 0 || ped_timer == 0 || emergency_timer == 0) {
            state = RED;
        }

        sleep(1);
    }

    return 0;
}