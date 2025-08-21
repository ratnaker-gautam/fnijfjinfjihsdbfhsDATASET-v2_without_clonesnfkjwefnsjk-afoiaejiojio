//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_TIME_TRAVELS 10
#define MAX_TIME_TRAVEL_DISTANCE 100

typedef struct {
    int distance;
    time_t timestamp;
} TimeTravel;

TimeTravel timeTravels[MAX_TIME_TRAVELS];
int numTimeTravels = 0;

void timeTravel(int distance) {
    if (numTimeTravels >= MAX_TIME_TRAVELS) {
        printf("Sorry, you can only travel %d times.\n", MAX_TIME_TRAVELS);
        return;
    }

    time_t currentTime = time(NULL);
    timeTravels[numTimeTravels].distance = distance;
    timeTravels[numTimeTravels].timestamp = currentTime;
    numTimeTravels++;

    printf("You traveled %d units of time!\n", distance);
}

void viewTimeTravelHistory() {
    if (numTimeTravels == 0) {
        printf("You haven't traveled through time yet.\n");
        return;
    }

    printf("Your time travel history:\n");
    for (int i = 0; i < numTimeTravels; i++) {
        time_t seconds = difftime(time(NULL), timeTravels[i].timestamp);
        printf("%d units of time %s ago\n", timeTravels[i].distance, ctime(&timeTravels[i].timestamp));
    }
}

int main() {
    srand(time(NULL));

    int choice;
    bool quit = false;

    while (!quit) {
        printf("What would you like to do?\n");
        printf("1. Travel through time\n");
        printf("2. View time travel history\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int distance = rand() % MAX_TIME_TRAVEL_DISTANCE + 1;
            timeTravel(distance);
            break;

        case 2:
            viewTimeTravelHistory();
            break;

        case 3:
            quit = true;
            break;

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}