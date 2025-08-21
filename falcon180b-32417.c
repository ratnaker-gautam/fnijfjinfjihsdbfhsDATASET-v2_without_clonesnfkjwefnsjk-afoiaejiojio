//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 2
#define GREEN_LIGHT_DURATION 20
#define TOTAL_LIGHTS 4

enum light_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
};

void change_light(enum light_state new_state) {
    printf("Light changed to %s\n", new_state == RED_LIGHT? "RED" : new_state == YELLOW_LIGHT? "YELLOW" : "GREEN");
}

int main() {
    enum light_state current_state = RED_LIGHT;
    int duration_counter = 0;

    srand(time(NULL));

    while (1) {
        switch (current_state) {
            case RED_LIGHT:
                current_state = (rand() % 2 == 0)? YELLOW_LIGHT : GREEN_LIGHT;
                duration_counter = RED_LIGHT_DURATION;
                break;
            case YELLOW_LIGHT:
                current_state = (rand() % 2 == 0)? RED_LIGHT : GREEN_LIGHT;
                duration_counter = YELLOW_LIGHT_DURATION;
                break;
            case GREEN_LIGHT:
                current_state = (rand() % 2 == 0)? YELLOW_LIGHT : RED_LIGHT;
                duration_counter = GREEN_LIGHT_DURATION;
                break;
        }

        printf("Current light state: %s\n", current_state == RED_LIGHT? "RED" : current_state == YELLOW_LIGHT? "YELLOW" : "GREEN");

        for (int i = 0; i < TOTAL_LIGHTS; i++) {
            printf("Light %d: %s\n", i + 1, current_state == RED_LIGHT? "OFF" : current_state == YELLOW_LIGHT? "BLINKING" : "ON");
        }

        duration_counter--;

        if (duration_counter == 0) {
            change_light(current_state);
            duration_counter = (current_state == RED_LIGHT)? RED_LIGHT_DURATION : (current_state == YELLOW_LIGHT)? YELLOW_LIGHT_DURATION : GREEN_LIGHT_DURATION;
        }

        sleep(1);
    }

    return 0;
}