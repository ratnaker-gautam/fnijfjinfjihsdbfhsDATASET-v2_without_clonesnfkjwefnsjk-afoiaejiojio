//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define OFF 0

#define MIN_GREEN_TIME 30
#define MAX_GREEN_TIME 60
#define YELLOW_TIME 5

int main() {
    int traffic_light = RED;
    int green_time = 0;
    int yellow_time = 0;

    srand(time(NULL));

    while (1) {
        switch (traffic_light) {
            case RED:
                printf("Red light is on.\n");
                sleep(1);
                green_time = rand() % (MAX_GREEN_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;
                yellow_time = YELLOW_TIME;
                traffic_light = GREEN;
                break;
            case YELLOW:
                printf("Yellow light is on.\n");
                sleep(1);
                traffic_light = RED;
                break;
            case GREEN:
                printf("Green light is on.\n");
                sleep(1);
                green_time--;
                if (green_time <= 0) {
                    traffic_light = YELLOW;
                }
                break;
            case OFF:
                printf("All lights are off.\n");
                sleep(1);
                break;
        }
    }

    return 0;
}