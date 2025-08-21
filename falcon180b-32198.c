//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define SECONDS_PER_CYCLE 10
#define TOTAL_SECONDS (SECONDS_PER_CYCLE * 3)

int state = RED;
int seconds_remaining = TOTAL_SECONDS;

void signal_handler(int signal) {
    switch(signal) {
        case SIGINT:
            printf("Exiting program...\n");
            exit(0);
        default:
            printf("Unknown signal received.\n");
    }
}

void update_state() {
    switch(state) {
        case RED:
            printf("Traffic light is red.\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow.\n");
            break;
        case GREEN:
            printf("Traffic light is green.\n");
            break;
    }
}

void main() {
    signal(SIGINT, signal_handler);

    srand(time(NULL));
    int random_seconds = rand() % (SECONDS_PER_CYCLE * 2) + SECONDS_PER_CYCLE;
    seconds_remaining = random_seconds;

    while(seconds_remaining > 0) {
        update_state();
        printf("Seconds remaining: %d\n", seconds_remaining);
        sleep(1);
        seconds_remaining--;

        if(state == GREEN && seconds_remaining == SECONDS_PER_CYCLE) {
            state = YELLOW;
            printf("Traffic light turned yellow.\n");
        } else if(state == YELLOW && seconds_remaining == 0) {
            state = RED;
            printf("Traffic light turned red.\n");
        } else if(state == RED && seconds_remaining == 0) {
            state = GREEN;
            printf("Traffic light turned green.\n");
        }
    }
}