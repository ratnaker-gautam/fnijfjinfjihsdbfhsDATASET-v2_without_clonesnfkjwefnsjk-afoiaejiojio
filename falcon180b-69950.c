//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

/* Define the states of the traffic light */
#define RED    0
#define GREEN  1
#define YELLOW 2

/* Define the duration of each state in seconds */
#define RED_DURATION    30
#define GREEN_DURATION  60
#define YELLOW_DURATION 5

/* Define the number of cycles before the pedestrian crossing is activated */
#define PEDESTRIAN_CYCLES 2

/* Define the state of the traffic light */
int state = RED;

/* Define the number of cycles completed */
int cycles = 0;

/* Define the function prototypes */
void change_state(int new_state);
void pedestrian_crossing();

/* Define the main function */
int main() {
    int i;

    /* Seed the random number generator */
    srand(time(NULL));

    /* Initialize the traffic light */
    state = RED;

    /* Loop indefinitely */
    for (i = 0; i < 1000; i++) {
        /* Change the state of the traffic light */
        change_state(state + 1);

        /* Check if the pedestrian crossing should be activated */
        if (state == GREEN && cycles % PEDESTRIAN_CYCLES == 0) {
            pedestrian_crossing();
        }

        /* Wait for the duration of the current state */
        switch (state) {
            case RED:
                printf("Traffic light is red. Please wait...\n");
                fflush(stdout);
                sleep(RED_DURATION);
                break;
            case GREEN:
                printf("Traffic light is green. Go!\n");
                fflush(stdout);
                sleep(GREEN_DURATION);
                break;
            case YELLOW:
                printf("Traffic light is yellow. Slow down...\n");
                fflush(stdout);
                sleep(YELLOW_DURATION);
                break;
        }

        /* Increment the number of cycles completed */
        cycles++;
    }

    return 0;
}

/* Define the function to change the state of the traffic light */
void change_state(int new_state) {
    state = new_state;
}

/* Define the function to activate the pedestrian crossing */
void pedestrian_crossing() {
    printf("Pedestrian crossing activated. Please wait...\n");
    fflush(stdout);
    sleep(10);
}