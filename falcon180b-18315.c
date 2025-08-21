//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PED_WAIT 4
#define PED_WALK 5

#define MAX_WAIT 10
#define MAX_WALK 15
#define MAX_CYCLE 30
#define MAX_PED 5

int main() {
    int light = RED;
    int ped_wait = 0;
    int ped_walk = 0;
    int ped_count = 0;
    int cycle_count = 0;
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_CYCLE; i++) {
        printf("Cycle %d:\n", i+1);
        light = RED;
        ped_wait = rand() % MAX_WAIT + 1;
        ped_walk = rand() % MAX_WALK + 1;
        ped_count = rand() % MAX_PED + 1;
        cycle_count = 0;

        while (cycle_count < ped_wait) {
            printf("Light is red, pedestrians waiting...\n");
            fflush(stdout);
            sleep(1);
            cycle_count++;
        }

        light = GREEN;
        printf("Light is green, pedestrians crossing...\n");
        fflush(stdout);
        sleep(ped_walk);

        light = YELLOW;
        printf("Light is yellow, pedestrians finishing crossing...\n");
        fflush(stdout);
        sleep(1);

        light = RED;
        printf("Light is red, pedestrians waiting...\n");
        fflush(stdout);
        sleep(ped_wait - ped_walk - 1);

        cycle_count++;
    }

    return 0;
}