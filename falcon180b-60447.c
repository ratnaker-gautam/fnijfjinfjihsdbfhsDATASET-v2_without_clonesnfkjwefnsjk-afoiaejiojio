//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define RED 0
#define GREEN 1
#define YELLOW 2
#define PEDESTRIAN 3

//Function to display the current state of the traffic light
void display_traffic_light(int state) {
    switch(state) {
        case RED:
            printf("\n\t\t\tRED\n");
            break;
        case GREEN:
            printf("\n\t\t\tGREEN\n");
            break;
        case YELLOW:
            printf("\n\t\t\tYELLOW\n");
            break;
        case PEDESTRIAN:
            printf("\n\t\t\tPEDESTRIAN\n");
            break;
    }
}

//Function to change the state of the traffic light
void change_traffic_light(int *state, int duration) {
    time_t start, end;
    time(&start);
    while(difftime(time(NULL), start) < duration) {
        display_traffic_light(*state);
        sleep(1);
    }
    switch(*state) {
        case RED:
            *state = GREEN;
            break;
        case GREEN:
            *state = YELLOW;
            break;
        case YELLOW:
            *state = RED;
            break;
        case PEDESTRIAN:
            *state = RED;
            break;
    }
}

//Main function
int main() {
    int state = RED;
    int duration = 30;
    while(1) {
        change_traffic_light(&state, duration);
    }
    return 0;
}