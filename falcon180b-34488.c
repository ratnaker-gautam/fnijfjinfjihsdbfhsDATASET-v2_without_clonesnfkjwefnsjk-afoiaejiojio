//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT_DURATION 5 // in seconds
#define YELLOW_LIGHT_DURATION 3 // in seconds
#define GREEN_LIGHT_DURATION 7 // in seconds

enum light_state {
    RED,
    YELLOW,
    GREEN
};

void light_change(enum light_state from, enum light_state to) {
    printf("Light changing from %d to %d\n", from, to);
}

void red_light() {
    printf("Red light is on\n");
    sleep(RED_LIGHT_DURATION);
    light_change(RED, YELLOW);
}

void yellow_light() {
    printf("Yellow light is on\n");
    sleep(YELLOW_LIGHT_DURATION);
    light_change(YELLOW, GREEN);
}

void green_light() {
    printf("Green light is on\n");
    sleep(GREEN_LIGHT_DURATION);
    light_change(GREEN, RED);
}

int main() {
    srand(time(NULL));
    int random_light_duration = rand() % (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION) + 1;

    enum light_state current_light = RED;
    enum light_state next_light = RED;

    while (true) {
        if (current_light!= next_light) {
            switch (current_light) {
                case RED:
                    red_light();
                    break;
                case YELLOW:
                    yellow_light();
                    break;
                case GREEN:
                    green_light();
                    break;
            }
            current_light = next_light;
        }

        sleep(random_light_duration);

        switch (current_light) {
            case RED:
                next_light = YELLOW;
                break;
            case YELLOW:
                next_light = GREEN;
                break;
            case GREEN:
                next_light = RED;
                break;
        }
    }

    return 0;
}