//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define LIGHT_GREEN "Green light\n"
#define LIGHT_YELLOW "Yellow light\n"
#define LIGHT_RED "Red light\n"
#define LIGHT_OFF "All lights off\n"

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 15
#define CYCLE_TIME (GREEN_TIME + YELLOW_TIME + RED_TIME)

int main() {
    int green_on = 0;
    int yellow_on = 0;
    int red_on = 0;
    int cycle_count = 0;

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTERM, SIG_IGN);

    printf("Traffic Light Controller\n");

    while (1) {
        printf("%s", (green_on == 1)? LIGHT_GREEN : "");
        printf("%s", (yellow_on == 1)? LIGHT_YELLOW : "");
        printf("%s", (red_on == 1)? LIGHT_RED : "");
        printf("%s", LIGHT_OFF);

        if (cycle_count == 0) {
            green_on = 1;
            yellow_on = 0;
            red_on = 0;
        } else if (cycle_count == GREEN_TIME) {
            green_on = 0;
            yellow_on = 1;
            red_on = 0;
        } else if (cycle_count == (GREEN_TIME + YELLOW_TIME)) {
            green_on = 0;
            yellow_on = 0;
            red_on = 1;
        }

        cycle_count++;
        if (cycle_count >= CYCLE_TIME) {
            cycle_count = 0;
        }

        usleep(1000000 / (CYCLE_TIME / 3));
    }

    return 0;
}