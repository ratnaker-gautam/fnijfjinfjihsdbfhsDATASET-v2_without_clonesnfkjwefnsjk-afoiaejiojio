//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time duration for each signal
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

// Define the signal states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the signal names
char* signal_names[] = {"Red", "Yellow", "Green"};

// Define the signal state
int signal_state = RED;

void change_signal(int new_signal) {
    signal_state = new_signal;
    printf("Signal changed to %s\n", signal_names[signal_state]);
}

void main() {
    srand(time(NULL));
    int rand_signal = rand() % 3; // Generate a random signal state
    change_signal(rand_signal); // Set the initial signal state

    // Simulate the traffic light controller
    while(1) {
        switch(signal_state) {
            case RED:
                printf("Red signal for %d seconds...\n", RED_TIME);
                sleep(RED_TIME);
                change_signal(YELLOW); // Change to yellow signal after RED_TIME seconds
                break;
            case YELLOW:
                printf("Yellow signal for %d seconds...\n", YELLOW_TIME);
                sleep(YELLOW_TIME);
                change_signal(GREEN); // Change to green signal after YELLOW_TIME seconds
                break;
            case GREEN:
                printf("Green signal for %d seconds...\n", GREEN_TIME);
                sleep(GREEN_TIME);
                change_signal(RED); // Change to red signal after GREEN_TIME seconds
                break;
        }
    }
}