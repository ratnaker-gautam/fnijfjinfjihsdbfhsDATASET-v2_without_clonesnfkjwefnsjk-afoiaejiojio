//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

#define RED "Red light\n"
#define YELLOW "Yellow light\n"
#define GREEN "Green light\n"
#define WAIT_TIME 3
#define TOTAL_CYCLES 10
#define TOTAL_WAIT_TIME (WAIT_TIME * TOTAL_CYCLES)

void traffic_light(int current_cycle);
void set_signal(int signal);
void wait(int seconds);

int main() {
    set_signal(SIGALRM);
    signal(SIGALRM, traffic_light);
    alarm(TOTAL_WAIT_TIME);

    return 0;
}

void traffic_light(int current_cycle) {
    if (current_cycle == TOTAL_CYCLES) {
        printf(GREEN);
        exit(0);
    }

    printf(RED);
    wait(WAIT_TIME);
    printf(YELLOW);
    wait(WAIT_TIME);
    printf(RED);
    wait(WAIT_TIME);

    traffic_light(current_cycle + 1);
}

void set_signal(int signal) {
    if (signal == SIGALRM) {
        traffic_light(1);
    }
}

void wait(int seconds) {
    time_t start_time = time(NULL);
    while (difftime(time(NULL), start_time) < seconds) {
        ;
    }
}