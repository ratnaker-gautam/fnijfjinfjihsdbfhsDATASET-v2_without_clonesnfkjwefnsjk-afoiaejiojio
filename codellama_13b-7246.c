//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NUM_LIGHTS 4
#define LIGHT_RED 0
#define LIGHT_YELLOW 1
#define LIGHT_GREEN 2
#define LIGHT_OFF 3

#define MIN_RED_TIME 10
#define MAX_RED_TIME 20
#define YELLOW_TIME 5
#define GREEN_TIME 30

void set_light(int light_num, int state) {
    switch (state) {
        case LIGHT_RED:
            printf("Red light is on.\n");
            break;
        case LIGHT_YELLOW:
            printf("Yellow light is on.\n");
            break;
        case LIGHT_GREEN:
            printf("Green light is on.\n");
            break;
        case LIGHT_OFF:
            printf("All lights are off.\n");
            break;
        default:
            printf("Invalid light state.\n");
            break;
    }
}

void set_random_light(int light_num) {
    int state;
    srand(time(NULL));
    state = rand() % 4;
    set_light(light_num, state);
}

void set_sequence_light(int light_num) {
    static int state = LIGHT_GREEN;
    switch (state) {
        case LIGHT_GREEN:
            set_light(light_num, LIGHT_GREEN);
            state = LIGHT_YELLOW;
            break;
        case LIGHT_YELLOW:
            set_light(light_num, LIGHT_YELLOW);
            state = LIGHT_RED;
            break;
        case LIGHT_RED:
            set_light(light_num, LIGHT_RED);
            state = LIGHT_GREEN;
            break;
        default:
            printf("Invalid light state.\n");
            break;
    }
}

int main() {
    int i;
    for (i = 0; i < NUM_LIGHTS; i++) {
        set_random_light(i);
        sleep(rand() % (MAX_RED_TIME - MIN_RED_TIME + 1) + MIN_RED_TIME);
        set_sequence_light(i);
        sleep(YELLOW_TIME);
        set_sequence_light(i);
        sleep(GREEN_TIME);
    }
    return 0;
}