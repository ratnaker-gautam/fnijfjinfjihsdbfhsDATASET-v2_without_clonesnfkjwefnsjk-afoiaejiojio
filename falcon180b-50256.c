//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

void traffic_light_controller(int* current_state, int* next_state) {
    int random_number = rand() % 6;

    switch(random_number) {
        case RED:
            *next_state = GREEN;
            break;
        case YELLOW:
            *next_state = RED;
            break;
        case GREEN:
            *next_state = YELLOW;
            break;
        case PEDESTRIAN_RED:
            *next_state = PEDESTRIAN_GREEN;
            break;
        case PEDESTRIAN_GREEN:
            *next_state = PEDESTRIAN_RED;
            break;
        default:
            printf("Invalid traffic light state.\n");
            exit(1);
    }
}

int main() {
    int current_state = RED;
    int next_state = RED;

    srand(time(NULL));

    while(1) {
        traffic_light_controller(&current_state, &next_state);

        printf("Current traffic light state: ");

        switch(current_state) {
            case RED:
                printf("red\n");
                break;
            case YELLOW:
                printf("yellow\n");
                break;
            case GREEN:
                printf("green\n");
                break;
            case PEDESTRIAN_RED:
                printf("pedestrian red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("pedestrian green\n");
                break;
            default:
                printf("Invalid traffic light state.\n");
                exit(1);
        }

        sleep(1);

        current_state = next_state;
    }

    return 0;
}