//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int light_state = RED_LIGHT;
int green_time = 30;
int yellow_time = 5;
int red_time = 30;

void signal_handler(int signum) {
    if (signum == SIGALRM) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Traffic light is now green\n");
                light_state = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Traffic light is now red\n");
                light_state = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Traffic light is now yellow\n");
                light_state = YELLOW_LIGHT;
                break;
            default:
                printf("Something went wrong\n");
        }
    }
}

int main() {
    signal(SIGALRM, signal_handler);
    alarm(green_time);
    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Traffic light is red\n");
                break;
            case YELLOW_LIGHT:
                printf("Traffic light is yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Traffic light is green\n");
                break;
            default:
                printf("Something went wrong\n");
        }
        sleep(1);
    }
    return 0;
}