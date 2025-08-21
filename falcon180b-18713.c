//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED "\e[1;31m"
#define GREEN "\e[1;32m"
#define YELLOW "\e[1;33m"
#define RESET "\e[0m"
#define DELAY 3000

void red(void) {
    printf(RED "Red light\n" RESET);
    sleep(DELAY);
}

void green(void) {
    printf(GREEN "Green light\n" RESET);
    sleep(DELAY);
}

void yellow(void) {
    printf(YELLOW "Yellow light\n" RESET);
    sleep(DELAY);
}

void pedestrian_light(void) {
    printf("Pedestrian light\n");
    sleep(DELAY);
}

int main(void) {
    int i;
    srand(time(NULL));

    for (i = 0; i < 10; i++) {
        switch (rand() % 3) {
            case 0:
                red();
                break;
            case 1:
                green();
                break;
            case 2:
                yellow();
                break;
            default:
                pedestrian_light();
        }
    }

    return 0;
}