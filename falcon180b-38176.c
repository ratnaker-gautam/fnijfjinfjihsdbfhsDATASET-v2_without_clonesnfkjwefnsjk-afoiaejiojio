//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    int state = RED;
    int duration[3] = {10, 5, 15};
    int countdown[3] = {0, 0, 0};
    int i;

    srand(time(NULL));

    for (i = 0; i < 3; i++) {
        countdown[i] = rand() % duration[i] + 1;
    }

    while (1) {
        printf("Current state: %d\n", state);

        switch (state) {
            case RED:
                printf("Red light is on\n");
                countdown[0]--;
                if (countdown[0] == 0) {
                    state = GREEN;
                }
                break;
            case YELLOW:
                printf("Yellow light is on\n");
                countdown[1]--;
                if (countdown[1] == 0) {
                    state = RED;
                }
                break;
            case GREEN:
                printf("Green light is on\n");
                countdown[2]--;
                if (countdown[2] == 0) {
                    state = YELLOW;
                }
                break;
        }

        if (state == RED) {
            printf("Pedestrians cross\n");
        } else if (state == GREEN) {
            printf("Cars go\n");
        }

        sleep(1);
    }

    return 0;
}