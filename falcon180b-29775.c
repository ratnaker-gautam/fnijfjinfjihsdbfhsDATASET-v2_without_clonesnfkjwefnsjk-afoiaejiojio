//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4

int main() {
    int state = RED;
    int pedestrian_state = 0;
    int timer = 0;
    int cycle = 20; // seconds
    int ped_cycle = 10; // seconds
    int green_time = 10; // seconds
    int yellow_time = 3; // seconds
    int red_time = 7; // seconds
    int ped_green_time = 5; // seconds
    int ped_red_time = 5; // seconds
    int count = 0;
    int ped_count = 0;

    signal(SIGINT, exit);
    signal(SIGTERM, exit);

    while (1) {
        if (state == RED) {
            printf("RED\n");
            count = 0;
            ped_count = 0;
        } else if (state == YELLOW) {
            printf("YELLOW\n");
        } else if (state == GREEN) {
            printf("GREEN\n");
            if (timer == green_time) {
                state = YELLOW;
                timer = 0;
                count++;
                if (count == cycle) {
                    state = RED;
                }
            } else {
                timer++;
            }
        } else if (state == PEDESTRIAN) {
            printf("PEDESTRIAN\n");
            if (timer == ped_green_time) {
                state = RED;
                timer = 0;
                ped_count++;
                if (ped_count == ped_cycle) {
                    state = GREEN;
                }
            } else if (timer == ped_red_time) {
                state = GREEN;
                timer = 0;
            } else {
                timer++;
            }
        }
        usleep(1000000 / (green_time + yellow_time + red_time));
    }

    return 0;
}