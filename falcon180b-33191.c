//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define RESET 4
#define LIGHTS_NUM 5
#define RED_LIGHT "RED LIGHT\n"
#define YELLOW_LIGHT "YELLOW LIGHT\n"
#define GREEN_LIGHT "GREEN LIGHT\n"
#define PEDESTRIAN_LIGHT "PEDESTRIAN LIGHT\n"
#define WAIT_TIME 3
#define PEDESTRIAN_WAIT_TIME 10

int main() {
    int lights[LIGHTS_NUM] = {RED, RED, RED, RED};
    int pedestrian_light = RED;
    int state = RED;
    int i, j;
    srand(time(NULL));

    for (i = 0; i < LIGHTS_NUM; i++) {
        printf("%s", lights[i]);
    }

    while (1) {
        printf("\n");
        for (i = 0; i < LIGHTS_NUM; i++) {
            printf("%s", lights[i]);
        }

        if (state == RED) {
            printf("\n");
            for (i = 0; i < LIGHTS_NUM; i++) {
                if (lights[i] == RED) {
                    printf("%s", lights[i]);
                } else {
                    printf(" ");
                }
            }
        } else if (state == YELLOW) {
            printf("\n");
            for (i = 0; i < LIGHTS_NUM; i++) {
                if (lights[i] == YELLOW) {
                    printf("%s", lights[i]);
                } else {
                    printf(" ");
                }
            }
        } else if (state == GREEN) {
            printf("\n");
            for (i = 0; i < LIGHTS_NUM; i++) {
                if (lights[i] == GREEN) {
                    printf("%s", lights[i]);
                } else {
                    printf(" ");
                }
            }
        } else if (state == PEDESTRIAN) {
            printf("\n");
            for (i = 0; i < LIGHTS_NUM; i++) {
                if (lights[i] == PEDESTRIAN) {
                    printf("%s", lights[i]);
                } else {
                    printf(" ");
                }
            }
        }

        printf("\n");
        for (i = 0; i < LIGHTS_NUM; i++) {
            if (lights[i] == RED) {
                lights[i] = GREEN;
            } else if (lights[i] == GREEN) {
                lights[i] = YELLOW;
            } else if (lights[i] == YELLOW) {
                lights[i] = RED;
            }
        }

        if (state == RED) {
            state = GREEN;
        } else if (state == GREEN) {
            state = YELLOW;
        } else if (state == YELLOW) {
            state = RED;
        } else if (state == PEDESTRIAN) {
            state = RED;
        }

        sleep(WAIT_TIME);
    }

    return 0;
}