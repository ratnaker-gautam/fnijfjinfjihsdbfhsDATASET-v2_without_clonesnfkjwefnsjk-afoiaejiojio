//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#define GREEN 0
#define YELLOW 1
#define RED 2
#define OFF 3
int main() {
    srand(time(NULL)); // seed random number generator
    int current_state = GREEN; // start in green
    int next_state = current_state; // set next state to current state
    int cycles = 0; // keep track of number of cycles
    while (true) {
        // switch states
        if (current_state == GREEN) {
            if (next_state == YELLOW) {
                printf("Yellow light!\n");
                next_state = RED;
            } else {
                next_state = current_state; // cycle back to green
            }
        } else if (current_state == YELLOW) {
            if (next_state == RED) {
                printf("Red light!\n");
                next_state = GREEN;
            } else {
                next_state = current_state; // cycle back to yellow
            }
        } else if (current_state == RED) {
            if (next_state == GREEN) {
                printf("Green light!\n");
                next_state = current_state; // cycle back to red
            } else {
                next_state = current_state; // cycle back to red
            }
        }
        // print current state
        printf("Current state: %d\n", current_state);
        // update state and increment cycle count
        current_state = next_state;
        cycles++;
        // check if we've reached the end of a cycle
        if (cycles == 4) {
            // reset state and cycle count
            current_state = GREEN;
            next_state = current_state;
            cycles = 0;
        }
    }
    return 0;
}