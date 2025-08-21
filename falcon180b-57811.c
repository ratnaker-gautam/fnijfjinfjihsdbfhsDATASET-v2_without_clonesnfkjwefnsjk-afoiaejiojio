//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

#define RED_LIGHT_DURATION 10 // seconds
#define YELLOW_LIGHT_DURATION 3 // seconds
#define GREEN_LIGHT_DURATION 20 // seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)
#define SECONDS_PER_MINUTE 60

enum traffic_light_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void signal_handler(int signum) {
    if (signum == SIGALRM) {
        switch_traffic_light_state();
    }
}

void switch_traffic_light_state() {
    static enum traffic_light_state current_state = RED_LIGHT;
    static time_t last_switch_time = 0;
    time_t current_time = time(NULL);

    if (last_switch_time == 0) {
        last_switch_time = current_time;
    }

    if (current_state == RED_LIGHT) {
        if (current_time - last_switch_time >= RED_LIGHT_DURATION) {
            current_state = YELLOW_LIGHT;
            last_switch_time = current_time;
        }
    } else if (current_state == YELLOW_LIGHT) {
        if (current_time - last_switch_time >= YELLOW_LIGHT_DURATION) {
            current_state = GREEN_LIGHT;
            last_switch_time = current_time;
        }
    } else if (current_state == GREEN_LIGHT) {
        if (current_time - last_switch_time >= GREEN_LIGHT_DURATION) {
            current_state = RED_LIGHT;
            last_switch_time = current_time;
        }
    }

    printf("Current traffic light state: %s\n", current_state == RED_LIGHT? "Red" :
            current_state == YELLOW_LIGHT? "Yellow" : "Green");
}

int main() {
    signal(SIGALRM, signal_handler);
    alarm(TOTAL_CYCLE_DURATION);

    while (1) {
        sleep(SECONDS_PER_MINUTE);
    }

    return 0;
}