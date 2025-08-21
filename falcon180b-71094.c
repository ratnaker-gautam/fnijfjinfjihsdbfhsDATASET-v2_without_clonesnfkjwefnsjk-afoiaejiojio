//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

// Function to print the current state of the traffic light
void print_state(int state) {
    switch(state) {
        case RED:
            printf("Traffic light is RED\n");
            break;
        case YELLOW:
            printf("Traffic light is YELLOW\n");
            break;
        case GREEN:
            printf("Traffic light is GREEN\n");
            break;
        default:
            printf("Invalid state\n");
            break;
    }
}

// Function to change the state of the traffic light
void change_state(int* state) {
    int new_state;
    if(*state == RED) {
        new_state = YELLOW;
    } else if(*state == YELLOW) {
        new_state = GREEN;
    } else if(*state == GREEN) {
        new_state = RED;
    } else {
        new_state = RED;
    }
    *state = new_state;
}

// Function to wait for a certain amount of time
void wait(int seconds) {
    int start_time = time(NULL);
    while(difftime(time(NULL), start_time) < seconds) {
        // Do nothing
    }
}

int main() {
    int state = RED;
    int duration_red = 10; // In seconds
    int duration_yellow = 3; // In seconds
    int duration_green = 20; // In seconds
    
    printf("Traffic light starts at RED\n");
    print_state(state);
    
    while(1) {
        wait(duration_red);
        change_state(&state);
        print_state(state);
        
        wait(duration_yellow);
        change_state(&state);
        print_state(state);
        
        wait(duration_green);
        change_state(&state);
        print_state(state);
    }
    
    return 0;
}