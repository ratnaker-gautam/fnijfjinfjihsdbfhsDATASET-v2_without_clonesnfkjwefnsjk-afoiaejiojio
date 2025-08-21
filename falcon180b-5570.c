//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

enum traffic_light_state {
    RED,
    RED_YELLOW,
    GREEN,
    YELLOW
};

typedef struct {
    enum traffic_light_state state;
    int duration;
    int countdown;
} traffic_light_t;

traffic_light_t traffic_light;

void set_traffic_light_state(enum traffic_light_state state) {
    traffic_light.state = state;
    traffic_light.duration = 0;
    traffic_light.countdown = 0;
}

void change_traffic_light_state() {
    switch (traffic_light.state) {
        case RED:
            set_traffic_light_state(RED_YELLOW);
            break;
        case RED_YELLOW:
            set_traffic_light_state(GREEN);
            break;
        case GREEN:
            set_traffic_light_state(YELLOW);
            break;
        case YELLOW:
            set_traffic_light_state(RED);
            break;
    }
}

void update_traffic_light() {
    switch (traffic_light.state) {
        case RED:
            printf("Traffic light is red\n");
            break;
        case RED_YELLOW:
            printf("Traffic light is red-yellow\n");
            break;
        case GREEN:
            printf("Traffic light is green\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow\n");
            break;
    }
}

void update_traffic_light_duration() {
    switch (traffic_light.state) {
        case RED:
            traffic_light.duration = 30;
            break;
        case RED_YELLOW:
            traffic_light.duration = 5;
            break;
        case GREEN:
            traffic_light.duration = 30;
            break;
        case YELLOW:
            traffic_light.duration = 5;
            break;
    }
}

void start_traffic_light() {
    set_traffic_light_state(RED);
    update_traffic_light();
    update_traffic_light_duration();
    signal(SIGALRM, change_traffic_light_state);
    alarm(traffic_light.duration);
}

int main() {
    setbuf(stdout, NULL);
    start_traffic_light();
    while (1) {
        sleep(1);
        update_traffic_light();
    }
    return 0;
}