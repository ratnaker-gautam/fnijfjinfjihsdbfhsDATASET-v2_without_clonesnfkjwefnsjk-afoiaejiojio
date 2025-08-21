//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int lane1_red_duration = 10;
    int lane2_red_duration = 5;
    int lane1_green_duration = 30;
    int lane2_green_duration = 15;
    int lane1_yellow_duration = 5;
    int lane2_yellow_duration = 5;

    srand(time(NULL));

    int lane1_state = 0;
    int lane2_state = 0;

    while (1) {
        int lane1_next_state = (lane1_state == 0)? 1 : 0;
        int lane2_next_state = (lane2_state == 0)? 1 : 0;

        if (rand() % 2) {
            lane1_state = lane1_next_state;
            lane2_state = lane2_next_state;
        } else {
            lane1_state = lane2_state;
            lane2_state = lane2_next_state;
        }

        printf("%d ", lane1_state);
        printf("%d ", lane2_state);

        switch (lane1_state) {
            case 0:
                printf("Green");
                break;
            case 1:
                printf("Yellow");
                break;
            case 2:
                printf("Red");
                break;
        }
        printf("\n");

        switch (lane2_state) {
            case 0:
                printf("Green");
                break;
            case 1:
                printf("Yellow");
                break;
            case 2:
                printf("Red");
                break;
        }
        printf("\n");

        printf("===========================================\n");

        sleep(1);
    }

    return 0;
}