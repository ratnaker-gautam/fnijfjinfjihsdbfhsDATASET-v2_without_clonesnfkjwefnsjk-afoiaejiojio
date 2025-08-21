//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    int state = RED;
    int timer = 0;
    int duration = 5; // seconds
    char input;

    while(1) {
        printf("Current state: ");
        switch(state) {
            case RED:
                printf("RED ");
                break;
            case YELLOW:
                printf("YELLOW ");
                break;
            case GREEN:
                printf("GREEN ");
                break;
        }
        printf("\n");

        printf("Press 'r' to switch to RED\n");
        printf("Press 'y' to switch to YELLOW\n");
        printf("Press 'g' to switch to GREEN\n");
        printf("Press 't' to toggle timer\n");
        printf("Press 'q' to quit\n");

        input = getchar();
        if(input == 'r' || input == 'R') {
            state = RED;
        }
        else if(input == 'y' || input == 'Y') {
            state = YELLOW;
        }
        else if(input == 'g' || input == 'G') {
            state = GREEN;
        }
        else if(input == 't' || input == 'T') {
            if(timer) {
                timer = 0;
            }
            else {
                timer = 1;
            }
        }
        else if(input == 'q' || input == 'Q') {
            exit(0);
        }
        else {
            printf("Invalid input\n");
        }

        if(timer) {
            if(duration-- == 0) {
                state++;
                if(state == GREEN) {
                    state = RED;
                }
                duration = 5;
            }
        }
        else {
            switch(state) {
                case RED:
                    printf("Waiting for input...\n");
                    break;
                case YELLOW:
                    printf("Waiting for input...\n");
                    break;
                case GREEN:
                    printf("Waiting for input...\n");
                    break;
            }
        }
        sleep(1);
    }

    return 0;
}