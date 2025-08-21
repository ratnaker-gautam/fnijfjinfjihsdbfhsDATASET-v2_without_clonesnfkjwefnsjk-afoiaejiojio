//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include<stdio.h>
#include<stdlib.h>
#include<time.h> //For delay function
#include<unistd.h> //For sleep function

#define RED 1
#define GREEN 2
#define YELLOW 3
#define PEDESTRIAN 4

void trafficLight(int state, int duration) {
    switch(state) {
        case RED:
            printf("Traffic Light is RED\n");
            break;
        case GREEN:
            printf("Traffic Light is GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW\n");
            break;
        case PEDESTRIAN:
            printf("Pedestrian Signal is ON\n");
            break;
        default:
            printf("Invalid State\n");
    }
    sleep(duration);
}

int main() {
    int state = RED;
    int duration = 10; //In seconds

    while(1) {
        trafficLight(state, duration); //Call the trafficLight function

        switch(state) {
            case RED:
                state = GREEN;
                break;
            case GREEN:
                state = YELLOW;
                break;
            case YELLOW:
                state = RED;
                break;
            case PEDESTRIAN:
                state = RED;
                break;
            default:
                break;
        }

        duration = (rand() % 5) + 5; //Generate random duration between 5 to 10 seconds
    }

    return 0;
}