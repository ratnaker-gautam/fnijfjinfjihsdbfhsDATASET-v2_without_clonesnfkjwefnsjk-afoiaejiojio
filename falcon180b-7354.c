//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_REQUEST 3
#define PED_GREEN_TIME 5

int main() {
    int state = RED;
    int ped_state = 0;
    int count = 0;
    int ped_count = 0;

    srand(time(NULL));

    while (1) {
        printf("\n%d", state);
        fflush(stdout);

        switch (state) {
            case RED:
                count = rand() % 5 + 5;
                state = YELLOW;
                ped_state = PED_REQUEST;
                ped_count = 0;
                break;
            case YELLOW:
                count--;
                if (count == 0) {
                    state = GREEN;
                    ped_state = PED_REQUEST;
                }
                break;
            case GREEN:
                count = rand() % 10 + 10;
                state = YELLOW;
                ped_state = PED_REQUEST;
                ped_count = 0;
                break;
            case PED_REQUEST:
                ped_count++;
                if (ped_count == PED_GREEN_TIME) {
                    state = RED;
                    ped_state = 0;
                    ped_count = 0;
                }
                break;
        }

        if (state == GREEN && ped_state == PED_REQUEST) {
            printf("\nPED WAITING...");
        } else if (state == RED && ped_state == PED_REQUEST) {
            printf("\nPED CROSSING...");
        }

        sleep(1);
    }

    return 0;
}