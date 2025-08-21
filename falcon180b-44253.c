//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Define traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

//Define time intervals for each state
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

//Define maximum number of cars allowed to pass during green light
#define MAX_CARS 10

int main() {
    //Initialize variables
    int state = RED;
    int car_count = 0;
    int pedestrian_count = 0;
    int time_left = RED_TIME;
    int max_cars_passed = 0;

    //Seed random number generator
    srand(time(NULL));

    //Loop until user decides to quit
    while(1) {
        //Print current state
        printf("Current state: ");
        switch(state) {
            case RED:
                printf("Red light\n");
                break;
            case YELLOW:
                printf("Yellow light\n");
                break;
            case GREEN:
                printf("Green light\n");
                break;
        }

        //Check if time is up for current state
        if(time_left <= 0) {
            //Change state
            state = (state + 1) % 3;
            time_left = (state == RED)? RED_TIME : (state == YELLOW)? YELLOW_TIME : GREEN_TIME;

            //Reset car and pedestrian counts
            car_count = 0;
            pedestrian_count = 0;
        } else {
            //Decrease time left
            time_left--;
        }

        //Check if it's safe to cross for pedestrians
        if(state == GREEN && pedestrian_count == 0) {
            printf("It's safe to cross!\n");
            pedestrian_count++;
        }

        //Check if car can pass
        if(state == GREEN && car_count < MAX_CARS) {
            car_count++;
            printf("Car %d passed.\n", car_count);
        } else {
            printf("Cars cannot pass.\n");
        }

        //Check if maximum number of cars have passed
        if(car_count == MAX_CARS) {
            printf("Maximum number of cars passed.\n");
            max_cars_passed = 1;
        }

        //Wait for some time
        usleep(100000); //100ms
    }

    return 0;
}