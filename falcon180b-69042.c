//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    int current_light = GREEN;
    int next_light = RED;
    int timer = 0;

    while (1) {
        system("clear");
        printf("Current light: %s\n", current_light == GREEN? "Green" : current_light == YELLOW? "Yellow" : "Red");
        printf("Next light: %s\n", next_light == GREEN? "Green" : next_light == YELLOW? "Yellow" : "Red");
        printf("Timer: %d\n", timer);

        if (current_light == GREEN) {
            timer++;

            if (timer == 5) {
                next_light = YELLOW;
            } else if (timer == 10) {
                next_light = RED;
                current_light = YELLOW;
                timer = 0;
            }
        } else if (current_light == YELLOW) {
            timer++;

            if (timer == 3) {
                next_light = RED;
                current_light = RED;
                timer = 0;
            }
        } else if (current_light == RED) {
            timer++;

            if (timer == 15) {
                next_light = GREEN;
                current_light = GREEN;
                timer = 0;
            }
        }

        sleep(1);
    }

    return 0;
}