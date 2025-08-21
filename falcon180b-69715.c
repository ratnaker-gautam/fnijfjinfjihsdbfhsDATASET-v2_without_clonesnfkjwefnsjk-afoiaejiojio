//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_TIME 5
#define GREEN_TIME 10
#define YELLOW_TIME 3

void traffic_light(int red, int green, int yellow) {
    printf("Traffic light is %s\n", red? "red" : (green? "green" : "yellow"));
}

int main() {
    srand(time(NULL));

    int red_light = 1;
    int green_light = 0;
    int yellow_light = 0;
    int counter = 0;

    while (1) {
        if (red_light) {
            counter++;
            if (counter >= RED_TIME) {
                red_light = 0;
                yellow_light = 1;
                counter = 0;
            }
        } else if (yellow_light) {
            counter++;
            if (counter >= YELLOW_TIME) {
                yellow_light = 0;
                green_light = 1;
                counter = 0;
            }
        } else if (green_light) {
            counter++;
            if (counter >= GREEN_TIME) {
                green_light = 0;
                red_light = 1;
                counter = 0;
            }
        }

        traffic_light(red_light, green_light, yellow_light);

        if (red_light || green_light || yellow_light) {
            int random_light = rand() % 3;
            if (random_light == 0) {
                red_light = 1;
                green_light = 0;
                yellow_light = 0;
            } else if (random_light == 1) {
                red_light = 0;
                green_light = 1;
                yellow_light = 0;
            } else {
                red_light = 0;
                green_light = 0;
                yellow_light = 1;
            }
        }

        usleep(100000);
    }

    return 0;
}