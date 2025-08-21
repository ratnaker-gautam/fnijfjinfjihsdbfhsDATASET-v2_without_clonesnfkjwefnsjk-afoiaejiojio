//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

void init() {
    system("clear");
    printf("Initializing Traffic Light Controller...\n");
    srand(time(NULL));
}

void display_state(int state) {
    switch (state) {
        case RED:
            printf("🚦 ");
            break;
        case YELLOW:
            printf("🚥 ");
            break;
        case GREEN:
            printf("🚥 ");
            break;
        case PEDESTRIAN_RED:
            printf("🚷 ");
            break;
        case PEDESTRIAN_GREEN:
            printf("🚶‍♀️ ");
            break;
    }
}

void change_state(int *state, int duration) {
    printf("\nChanging state in %d seconds...\n", duration);
    for (int i = 0; i < duration; i++) {
        printf("\r%d", duration - i);
        fflush(stdout);
        sleep(1);
    }
    printf("\n");
    *state = (*state + 1) % 5;
}

int main() {
    init();
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;

    while (1) {
        change_state(&state, rand() % 10 + 1);
        change_state(&pedestrian_state, rand() % 10 + 1);

        printf("\nCurrent State: ");
        display_state(state);
        printf("\nPedestrian State: ");
        display_state(pedestrian_state);

        if (state == GREEN && pedestrian_state == PEDESTRIAN_RED) {
            printf("\nAllowing pedestrians to cross...\n");
        } else if (state == RED && pedestrian_state == PEDESTRIAN_GREEN) {
            printf("\nStopping pedestrians from crossing...\n");
        }

        sleep(1);
    }

    return 0;
}