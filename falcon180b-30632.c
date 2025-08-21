//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

enum light_state {
    RED,
    YELLOW,
    GREEN
};

void change_light(enum light_state new_state) {
    printf("Changing light to %s\n", new_state == RED? "red" : new_state == YELLOW? "yellow" : "green");
}

int main() {
    srand(time(NULL));
    enum light_state current_state = RED;
    int countdown_timer = RED_LIGHT_DURATION;

    while (1) {
        printf("Current light state: %s\n", current_state == RED? "red" : current_state == YELLOW? "yellow" : "green");
        printf("Countdown timer: %d\n", countdown_timer);

        if (countdown_timer == 0) {
            countdown_timer = TOTAL_CYCLE_DURATION;

            switch (current_state) {
                case RED:
                    current_state = GREEN;
                    break;
                case YELLOW:
                    current_state = RED;
                    break;
                case GREEN:
                    current_state = YELLOW;
                    break;
            }
        } else {
            countdown_timer--;
        }

        sleep(1);
    }

    return 0;
}