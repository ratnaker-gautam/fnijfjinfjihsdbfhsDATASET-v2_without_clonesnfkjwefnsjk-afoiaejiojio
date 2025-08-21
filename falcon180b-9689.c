//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define DELAY 500

void traffic_light(int light) {
    printf("Current light: ");
    switch(light) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
        default:
            printf("Error\n");
            break;
    }
}

int main() {
    int light = RED;
    srand(time(NULL));

    while(1) {
        traffic_light(light);
        int next_light = rand() % 3;
        printf("Next light: ");
        switch(next_light) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            default:
                printf("Error\n");
                break;
        }
        light = next_light;
        sleep(DELAY);
    }

    return 0;
}