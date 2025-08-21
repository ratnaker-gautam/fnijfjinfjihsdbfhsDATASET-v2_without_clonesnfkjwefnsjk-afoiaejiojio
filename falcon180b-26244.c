//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

void init(int *state, int duration[]) {
    srand(time(NULL));
    int i;
    for (i = 0; i < 3; i++) {
        duration[i] = rand() % 10 + 1;
    }
    *state = RED;
}

void change(int *state, int duration[]) {
    int i;
    for (i = 0; i < 3; i++) {
        if (*state == i) {
            if (i == RED) {
                *state = YELLOW;
            } else if (i == YELLOW) {
                *state = GREEN;
            } else if (i == GREEN) {
                *state = RED;
            }
            break;
        }
    }
    int j;
    for (j = 0; j < 3; j++) {
        if (j!= i) {
            duration[j]--;
        }
    }
}

void display(int state) {
    switch (state) {
        case RED:
            printf("Stop\n");
            break;
        case YELLOW:
            printf("Slow\n");
            break;
        case GREEN:
            printf("Go\n");
            break;
    }
}

int main() {
    int state = RED;
    int duration[3] = {5, 3, 7};
    init(&state, duration);
    while (1) {
        change(&state, duration);
        display(state);
        sleep(duration[state]);
    }
    return 0;
}