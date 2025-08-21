//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

#define GREEN_TIME 10
#define YELLOW_TIME 2
#define RED_TIME 10

#define TIMER_INTERVAL 1000

void timer_handler(int dummy) {
    // Timer interrupt handler
    struct sigaction action;
    action.sa_handler = 0;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    sigaction(SIGALRM, &action, NULL);

    time_t now = time(NULL);
    int light = 0;
    switch (light) {
        case 0:
            printf("Green light\n");
            sleep(GREEN_TIME);
            break;
        case 1:
            printf("Yellow light\n");
            sleep(YELLOW_TIME);
            break;
        case 2:
            printf("Red light\n");
            sleep(RED_TIME);
            break;
    }

    light = 0;
    printf("Cycle complete\n");
}

int main(int argc, char *argv[]) {
    signal(SIGALRM, timer_handler);
    alarm(TIMER_INTERVAL);

    while (true) {
        sleep(1);
    }

    return 0;
}