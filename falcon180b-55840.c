//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20

int main() {
    int lane;
    int lightState[NUM_LANES];
    int redCountdown[NUM_LANES];
    int yellowCountdown[NUM_LANES];
    int greenCountdown[NUM_LANES];

    for (lane = 0; lane < NUM_LANES; lane++) {
        lightState[lane] = RED_LIGHT;
        redCountdown[lane] = RED_TIME;
        yellowCountdown[lane] = YELLOW_TIME;
        greenCountdown[lane] = GREEN_TIME;
    }

    while (1) {
        for (lane = 0; lane < NUM_LANES; lane++) {
            if (lightState[lane] == RED_LIGHT) {
                redCountdown[lane]--;
                if (redCountdown[lane] == 0) {
                    lightState[lane] = YELLOW_LIGHT;
                    redCountdown[lane] = YELLOW_TIME;
                    yellowCountdown[lane] = YELLOW_TIME;
                }
            } else if (lightState[lane] == YELLOW_LIGHT) {
                yellowCountdown[lane]--;
                if (yellowCountdown[lane] == 0) {
                    lightState[lane] = GREEN_LIGHT;
                    yellowCountdown[lane] = GREEN_TIME;
                    greenCountdown[lane] = GREEN_TIME;
                }
            } else if (lightState[lane] == GREEN_LIGHT) {
                greenCountdown[lane]--;
                if (greenCountdown[lane] == 0) {
                    lightState[lane] = RED_LIGHT;
                    greenCountdown[lane] = RED_TIME;
                    yellowCountdown[lane] = YELLOW_TIME;
                }
            }
        }

        for (lane = 0; lane < NUM_LANES; lane++) {
            if (lightState[lane] == RED_LIGHT) {
                printf("Lane %d: Red light\n", lane + 1);
            } else if (lightState[lane] == YELLOW_LIGHT) {
                printf("Lane %d: Yellow light\n", lane + 1);
            } else if (lightState[lane] == GREEN_LIGHT) {
                printf("Lane %d: Green light\n", lane + 1);
            }
        }

        sleep(1);
    }

    return 0;
}