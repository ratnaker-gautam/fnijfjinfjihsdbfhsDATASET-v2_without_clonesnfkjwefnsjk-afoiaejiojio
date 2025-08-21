//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_REQUEST 3
#define PED_GREEN 4
#define EMERGENCY 5

int main() {
    int state = RED;
    int ped_state = PED_REQUEST;
    int emergency = EMERGENCY;
    int timer = 0;
    int max_timer = 10; // 10 seconds

    while (1) {
        switch (state) {
            case RED:
                printf("Traffic Light: RED\n");
                if (ped_state == PED_REQUEST) {
                    if (timer == max_timer) {
                        state = GREEN;
                        ped_state = PED_GREEN;
                        timer = 0;
                    } else {
                        timer++;
                    }
                }
                break;
            case YELLOW:
                printf("Traffic Light: YELLOW\n");
                timer = 0;
                break;
            case GREEN:
                printf("Traffic Light: GREEN\n");
                if (ped_state == PED_REQUEST) {
                    state = YELLOW;
                    ped_state = PED_GREEN;
                } else {
                    state = RED;
                }
                break;
            case PED_REQUEST:
                printf("Pedestrian Light: RED\n");
                if (emergency) {
                    state = GREEN;
                    ped_state = PED_GREEN;
                }
                break;
            case PED_GREEN:
                printf("Pedestrian Light: GREEN\n");
                if (timer == max_timer) {
                    state = RED;
                    ped_state = PED_REQUEST;
                    timer = 0;
                } else {
                    timer++;
                }
                break;
            case EMERGENCY:
                printf("Emergency Vehicle Detected\n");
                state = RED;
                ped_state = PED_REQUEST;
                break;
        }
        sleep(1);
    }
    return 0;
}