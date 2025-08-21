//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_GREEN 3
#define PED_RED 4
#define PED_YELLOW 5

int main() {
    int state = RED;
    int ped_state = PED_RED;

    srand(time(NULL));
    int rand_time = rand() % 10 + 1; // random time between 1 and 10 seconds

    printf("Traffic light controller started\n");

    while (1) {
        printf("Current state: ");
        switch (state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
            default:
                printf("Unknown state\n");
        }

        printf("Current pedestrian state: ");
        switch (ped_state) {
            case PED_RED:
                printf("PED_RED\n");
                break;
            case PED_YELLOW:
                printf("PED_YELLOW\n");
                break;
            case PED_GREEN:
                printf("PED_GREEN\n");
                break;
            default:
                printf("Unknown state\n");
        }

        if (state == RED) {
            state = GREEN;
            ped_state = PED_RED;
        } else if (state == GREEN) {
            state = YELLOW;
            ped_state = PED_GREEN;
        } else if (state == YELLOW) {
            state = RED;
            ped_state = PED_YELLOW;
        }

        int i;
        for (i = 0; i < rand_time; i++) {
            printf(".");
            fflush(stdout);
            sleep(1);
        }

        printf("\n");
        fflush(stdout);
    }

    return 0;
}