//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int light = RED_LIGHT;
    int duration = 0;
    int counter = 0;

    printf("Traffic Light Controller\n");
    printf("Press any key to start\n");
    getchar();

    while(1) {
        switch(light) {
            case RED_LIGHT:
                printf("Red light is on\n");
                duration = 30;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                duration = 5;
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                duration = 30;
                break;
            default:
                printf("Invalid light\n");
                exit(0);
        }

        for(int i = 0; i < duration; i++) {
            printf("%.2f seconds passed\n", i + 1);
            fflush(stdout);
            sleep(1);
        }

        light++;
        if(light > GREEN_LIGHT) {
            light = RED_LIGHT;
        }

        counter++;
        if(counter == 2) {
            printf("Emergency vehicle detected\n");
            printf("Switching to red light\n");
            light = RED_LIGHT;
            counter = 0;
        }
    }

    return 0;
}