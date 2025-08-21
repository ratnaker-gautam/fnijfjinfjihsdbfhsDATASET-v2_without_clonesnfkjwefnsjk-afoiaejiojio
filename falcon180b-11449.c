//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define TRAFFIC_LIGHT_RED_TIME 10
#define TRAFFIC_LIGHT_YELLOW_TIME 3
#define TRAFFIC_LIGHT_GREEN_TIME 20

int main() {
    int current_state = RED;
    int next_state = GREEN;
    int state_change_time = TRAFFIC_LIGHT_RED_TIME;

    printf("Welcome to the Medieval Traffic Light Controller!\n");
    printf("---------------------------------------------\n");

    while (1) {
        system("clear");

        if (current_state == RED) {
            printf("The light is red. Please wait.\n");
        } else if (current_state == YELLOW) {
            printf("The light is yellow. Be ready to stop.\n");
        } else if (current_state == GREEN) {
            printf("The light is green. Proceed with caution.\n");
        }

        printf("The light will change in %d seconds.\n", state_change_time);
        printf("---------------------------------------------\n");

        sleep(1);
        state_change_time--;

        if (state_change_time == 0) {
            if (next_state == RED) {
                printf("The light has turned red. Stop!\n");
            } else if (next_state == YELLOW) {
                printf("The light has turned yellow. Prepare to stop.\n");
            } else if (next_state == GREEN) {
                printf("The light has turned green. Proceed with caution.\n");
            }

            current_state = next_state;
            state_change_time = (current_state == RED)? TRAFFIC_LIGHT_RED_TIME : (current_state == YELLOW)? TRAFFIC_LIGHT_YELLOW_TIME : TRAFFIC_LIGHT_GREEN_TIME;

            next_state = (current_state == RED)? GREEN : (current_state == YELLOW)? RED : GREEN;
        }
    }

    return 0;
}