//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_TIME 5
#define YELLOW_TIME 3
#define RED_TIME 10
#define TOTAL_TIME (GREEN_TIME + YELLOW_TIME + RED_TIME)

enum traffic_light_state {
    GREEN,
    YELLOW,
    RED
};

void traffic_light_controller(void) {
    enum traffic_light_state state = GREEN;
    time_t start_time = time(NULL);

    while (1) {
        switch (state) {
            case GREEN:
                printf("Traffic light is GREEN\n");
                fflush(stdout);
                sleep(GREEN_TIME);
                state = YELLOW;
                break;
            case YELLOW:
                printf("Traffic light is YELLOW\n");
                fflush(stdout);
                sleep(YELLOW_TIME);
                state = RED;
                break;
            case RED:
                printf("Traffic light is RED\n");
                fflush(stdout);
                sleep(RED_TIME);
                state = GREEN;
                break;
        }
        time_t current_time = time(NULL);
        if (difftime(current_time, start_time) >= TOTAL_TIME) {
            exit(0);
        }
    }
}

int main() {
    traffic_light_controller();
    return 0;
}