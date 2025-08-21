//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;
    bool emergency = false;

    printf("Welcome to the Funny Traffic Light Controller!\n");
    printf("Please fasten your seatbelt and enjoy the ride!\n\n");

    while (true) {
        if (state == RED) {
            printf("The cars are stopped, the pedestrians are dancing!\n");
        } else if (state == YELLOW) {
            printf("Get ready to rumble, the cars are coming!\n");
        } else if (state == GREEN) {
            printf("The cars are zooming, the pedestrians are snoozing!\n");
        } else if (state == PEDESTRIAN_RED) {
            printf("The pedestrians are waiting, the cars are creating!\n");
        } else if (state == PEDESTRIAN_GREEN) {
            printf("The pedestrians are walking, the cars are talking!\n");
        }

        if (timer == 5) {
            printf("Timer has reached 5 seconds, changing state...\n");
            if (state == RED) {
                state = GREEN;
            } else if (state == GREEN) {
                state = YELLOW;
            } else if (state == YELLOW) {
                state = RED;
            }
        }

        if (timer == 10) {
            printf("Timer has reached 10 seconds, changing pedestrian state...\n");
            if (pedestrian_state == PEDESTRIAN_RED) {
                pedestrian_state = PEDESTRIAN_GREEN;
            } else if (pedestrian_state == PEDESTRIAN_GREEN) {
                pedestrian_state = PEDESTRIAN_RED;
            }
        }

        if (emergency) {
            printf("Emergency mode activated, all states are red!\n");
            state = RED;
            pedestrian_state = PEDESTRIAN_RED;
        }

        timer++;

        if (timer == 15) {
            timer = 0;
        }

        if (state == RED && pedestrian_state == PEDESTRIAN_RED) {
            printf("All systems go, no emergency detected.\n");
        } else {
            printf("Emergency detected, all systems stop!\n");
            emergency = true;
        }

        sleep(1);
    }

    return 0;
}