//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Defining the time intervals for each state
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20

// Defining the total number of cycles
#define TOTAL_CYCLES 10

// Defining the state variables
int state = RED;
int cycle = 0;

// Defining the function prototypes
void change_state(int new_state);
void start_cycle();

int main() {
    srand(time(NULL));
    printf("Traffic light controller starting...\n");
    start_cycle();
    return 0;
}

// Function to change the state of the traffic light
void change_state(int new_state) {
    printf("Changing state from %d to %d\n", state, new_state);
    state = new_state;
}

// Function to start a new cycle of the traffic light
void start_cycle() {
    printf("Starting new cycle...\n");
    cycle++;
    if (cycle >= TOTAL_CYCLES) {
        exit(0);
    }
    int random_state = rand() % 3;
    change_state(random_state);
    printf("Current state: %s\n", state == RED? "RED" : state == YELLOW? "YELLOW" : "GREEN");
    int time_to_wait = state == RED? RED_TIME : state == YELLOW? YELLOW_TIME : GREEN_TIME;
    printf("Waiting for %d seconds...\n", time_to_wait);
    sleep(time_to_wait);
    start_cycle();
}