//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define TIME_RED 5
#define TIME_YELLOW 3
#define TIME_GREEN 7

int main() {
    int currentState = RED;
    int nextState = GREEN;
    int timeLeft = TIME_RED;

    printf("Traffic light controller starting up...\n");
    srand(time(NULL));

    while (1) {
        printf("Current state: %d\n", currentState);
        printf("Next state: %d\n", nextState);
        printf("Time left: %d seconds\n", timeLeft);
        printf("\n");

        if (currentState == RED) {
            if (timeLeft == 0) {
                currentState = YELLOW;
                nextState = GREEN;
                timeLeft = TIME_YELLOW;
                printf("Lights changing to yellow...\n");
            } else {
                timeLeft--;
                printf("Red light still active...\n");
            }
        } else if (currentState == YELLOW) {
            if (timeLeft == 0) {
                currentState = GREEN;
                nextState = RED;
                timeLeft = TIME_GREEN;
                printf("Lights changing to green...\n");
            } else {
                timeLeft--;
                printf("Yellow light still active...\n");
            }
        } else if (currentState == GREEN) {
            if (timeLeft == 0) {
                currentState = RED;
                nextState = YELLOW;
                timeLeft = TIME_RED;
                printf("Lights changing to red...\n");
            } else {
                timeLeft--;
                printf("Green light still active...\n");
            }
        }

        sleep(1);
    }

    return 0;
}