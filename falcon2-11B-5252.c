//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RED_TIME 5
#define GREEN_TIME 10
#define YELLOW_TIME 3

void red_light() {
    printf("RED\n");
    sleep(RED_TIME);
}

void green_light() {
    printf("GREEN\n");
    sleep(GREEN_TIME);
}

void yellow_light() {
    printf("YELLOW\n");
    sleep(YELLOW_TIME);
}

void signal_handler(int signum) {
    switch (signum) {
        case SIGINT:
            printf("Caught Ctrl+C\n");
            exit(0);
        case SIGTERM:
            printf("Caught SIGTERM\n");
            exit(0);
        default:
            printf("Caught signal %d\n", signum);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    int red_light_counter = 0;
    int green_light_counter = 0;

    while (1) {
        if (red_light_counter % 2 == 0) {
            red_light();
            red_light_counter++;
        } else if (green_light_counter % 2 == 0) {
            green_light();
            green_light_counter++;
        } else {
            yellow_light();
        }
    }

    return 0;
}