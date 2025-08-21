//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

int main() {
    int current_state = RED;
    int next_state = GREEN;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;
    int cycle_interval = 5; // in seconds

    while(1) {
        printf("Current state: ");
        switch(current_state) {
            case RED:
                printf("Red light\n");
                break;
            case YELLOW:
                printf("Yellow light\n");
                break;
            case GREEN:
                printf("Green light\n");
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian red light\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light\n");
                break;
            default:
                printf("Invalid state\n");
        }

        if(timer >= cycle_interval) {
            printf("Next state: ");
            switch(next_state) {
                case RED:
                    printf("Red light\n");
                    break;
                case YELLOW:
                    printf("Yellow light\n");
                    break;
                case GREEN:
                    printf("Green light\n");
                    break;
                case PEDESTRIAN_RED:
                    printf("Pedestrian red light\n");
                    break;
                case PEDESTRIAN_GREEN:
                    printf("Pedestrian green light\n");
                    break;
                default:
                    printf("Invalid state\n");
            }

            current_state = next_state;
            pedestrian_state = (pedestrian_state + 1) % 2;
            timer = 0;
        }

        if(current_state == RED) {
            pedestrian_state = PEDESTRIAN_RED;
        } else if(current_state == GREEN) {
            pedestrian_state = PEDESTRIAN_GREEN;
        }

        timer++;
        sleep(1);
    }

    return 0;
}