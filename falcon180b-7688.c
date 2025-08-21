//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5
#define PEDESTRIAN_LIGHT_DURATION 15

int main() {
    srand(time(NULL));
    int current_light = rand() % 4;
    int timer = 0;

    while (1) {
        system("clear");
        printf("Current light: ");
        switch (current_light) {
            case 0:
                printf("Red light\n");
                break;
            case 1:
                printf("Green light\n");
                break;
            case 2:
                printf("Yellow light\n");
                break;
            case 3:
                printf("Pedestrian light\n");
                break;
        }
        printf("Timer: %d\n", timer);
        fflush(stdout);

        if (timer == RED_LIGHT_DURATION) {
            current_light = (current_light + 1) % 4;
            timer = 0;
        } else if (timer == GREEN_LIGHT_DURATION) {
            current_light = (current_light + 2) % 4;
            timer = 0;
        } else if (timer == YELLOW_LIGHT_DURATION) {
            current_light = (current_light + 3) % 4;
            timer = 0;
        } else if (timer == PEDESTRIAN_LIGHT_DURATION) {
            current_light = (current_light + 1) % 4;
            timer = 0;
        }

        timer++;
        sleep(1);
    }

    return 0;
}