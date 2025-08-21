//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define DURATION_RED 5
#define DURATION_YELLOW 3
#define DURATION_GREEN 7

int main() {
    int state = RED;
    int duration = DURATION_RED;
    int countdown = 0;

    srand(time(NULL));

    while (1) {
        system("clear");
        printf("Traffic Light Controller\n");
        printf("State: %d\n", state);
        printf("Duration: %d seconds\n", duration);
        printf("Countdown: %d seconds\n", countdown);

        if (countdown == 0) {
            switch (state) {
                case RED:
                    state = GREEN;
                    duration = DURATION_GREEN;
                    countdown = rand() % 5 + 1;
                    break;
                case YELLOW:
                    state = RED;
                    duration = DURATION_RED;
                    countdown = rand() % 5 + 1;
                    break;
                case GREEN:
                    state = YELLOW;
                    duration = DURATION_YELLOW;
                    countdown = rand() % 5 + 1;
                    break;
            }
        }

        countdown--;
        sleep(1);
    }

    return 0;
}