//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_TIME 20
#define GREEN_TIME 30
#define YELLOW_TIME 5

enum traffic_light_state {
    RED,
    GREEN,
    YELLOW
};

void traffic_light_controller(enum traffic_light_state state, int duration) {
    switch (state) {
        case RED:
            printf("Red light is on\n");
            break;
        case GREEN:
            printf("Green light is on\n");
            break;
        case YELLOW:
            printf("Yellow light is on\n");
            break;
    }

    int i;
    for (i = 0; i < duration; i++) {
        printf(".");
        fflush(stdout);
        sleep(1);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int red_duration = RED_TIME;
    int green_duration = GREEN_TIME;
    int yellow_duration = YELLOW_TIME;

    while (1) {
        enum traffic_light_state next_state;

        if (rand() % 2 == 0) {
            next_state = RED;
        } else {
            next_state = GREEN;
        }

        traffic_light_controller(next_state, red_duration + green_duration + yellow_duration);

        red_duration = rand() % 10 + 1;
        green_duration = rand() % 10 + 1;
        yellow_duration = rand() % 10 + 1;
    }

    return 0;
}