//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define RED_TIME 5
#define YELLOW_TIME 3
#define GREEN_TIME 7

#define NUM_LANES 4

int state[NUM_LANES] = {RED, RED, RED, RED};
int count[NUM_LANES] = {0, 0, 0, 0};

void change_state(int lane) {
    if (state[lane] == RED) {
        state[lane] = GREEN;
    } else if (state[lane] == GREEN) {
        state[lane] = YELLOW;
    } else if (state[lane] == YELLOW) {
        state[lane] = RED;
    }
}

void update_states() {
    for (int i = 0; i < NUM_LANES; i++) {
        count[i]++;
        if (count[i] >= RED_TIME) {
            change_state(i);
            count[i] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_LANES; i++) {
        state[i] = rand() % 3;
    }

    while (1) {
        system("clear");
        printf("Traffic Light Controller\n");
        for (int i = 0; i < NUM_LANES; i++) {
            printf("%d: ", i + 1);
            if (state[i] == RED) {
                printf("Red\n");
            } else if (state[i] == YELLOW) {
                printf("Yellow\n");
            } else if (state[i] == GREEN) {
                printf("Green\n");
            }
        }
        update_states();
        sleep(1);
    }

    return 0;
}