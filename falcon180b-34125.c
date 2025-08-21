//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED "Red light is on!"
#define YELLOW "Yellow light is on!"
#define GREEN "Green light is on!"
#define WAIT_TIME 3

// Function to display the current state of the traffic light
void display_state(char state[]) {
    printf("\n%s\n", state);
}

// Function to wait for some time
void wait(int seconds) {
    printf("Waiting for %d seconds...\n", seconds);
    fflush(stdout);
    sleep(seconds);
}

// Function to randomly select a state for the traffic light
char get_random_state() {
    int random = rand() % 3;

    if (random == 0) {
        return RED;
    } else if (random == 1) {
        return YELLOW;
    } else {
        return GREEN;
    }
}

int main() {
    srand(time(NULL));

    char state = get_random_state();
    display_state(state);

    int count = 0;

    while (count < 10) {
        state = get_random_state();
        display_state(state);
        wait(WAIT_TIME);
        count++;
    }

    return 0;
}