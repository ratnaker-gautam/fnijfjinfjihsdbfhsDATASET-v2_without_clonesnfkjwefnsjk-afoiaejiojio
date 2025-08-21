//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum traffic_light_state {
    RED,
    GREEN,
    YELLOW
};

typedef struct {
    enum traffic_light_state state;
    int duration;
    int countdown;
} TrafficLight;

int main() {
    srand(time(NULL));
    TrafficLight traffic_light = {.state = RED,.duration = rand() % 10 + 5};

    while (1) {
        printf("Current traffic light state: %s\n", traffic_light.state == RED? "Red" :
                traffic_light.state == GREEN? "Green" : "Yellow");
        fflush(stdout);

        switch (traffic_light.state) {
            case RED:
                traffic_light.countdown = traffic_light.duration;
                break;
            case GREEN:
                traffic_light.countdown = traffic_light.duration;
                break;
            case YELLOW:
                traffic_light.countdown = traffic_light.duration;
                break;
        }

        int i;
        for (i = 0; i < traffic_light.countdown; i++) {
            printf("%d...\n", i);
            fflush(stdout);
            sleep(1);
        }

        traffic_light.state = (traffic_light.state == RED)? GREEN : RED;
        traffic_light.duration = rand() % 10 + 5;
        traffic_light.countdown = traffic_light.duration;
    }

    return 0;
}