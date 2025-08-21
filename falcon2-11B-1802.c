//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int light1 = 1;
    int light2 = 2;
    int light3 = 3;

    bool green1 = true;
    bool green2 = false;
    bool green3 = false;

    while (1) {
        if (green1) {
            printf("Light 1 is green\n");
            sleep(1);
            printf("Light 1 is red\n");
            sleep(1);
            green1 = false;
        } else {
            printf("Light 1 is red\n");
            sleep(1);
            printf("Light 1 is green\n");
            sleep(1);
            green1 = true;
        }

        if (green2) {
            printf("Light 2 is green\n");
            sleep(1);
            printf("Light 2 is red\n");
            sleep(1);
            green2 = false;
        } else {
            printf("Light 2 is red\n");
            sleep(1);
            printf("Light 2 is green\n");
            sleep(1);
            green2 = true;
        }

        if (green3) {
            printf("Light 3 is green\n");
            sleep(1);
            printf("Light 3 is red\n");
            sleep(1);
            green3 = false;
        } else {
            printf("Light 3 is red\n");
            sleep(1);
            printf("Light 3 is green\n");
            sleep(1);
            green3 = true;
        }
    }

    return 0;
}