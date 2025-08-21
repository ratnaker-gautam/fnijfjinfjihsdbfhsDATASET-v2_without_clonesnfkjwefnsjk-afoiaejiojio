//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// We define our Time Machine
typedef struct {
    int year;
    int month;
    int day;
} TimeMachine;

// We set the initial state of our Time Machine
TimeMachine timeMachine = {2023, 1, 1};

// Our Time Travel Simulator function takes in a TimeMachine and a number of years to travel
void timeTravel(TimeMachine *tm, int years) {
    // We update the Time Machine's year
    tm->year += years;

    // We make sure that the Time Machine's month and day are still valid
    if (tm->month > 12) {
        tm->month = 1;
        tm->year++;
    }
    if (tm->day > 31) {
        tm->day = 1;
        tm->month++;
    }
}

// We print the current state of our Time Machine
void printTimeMachine(TimeMachine tm) {
    printf("The current time is: %d/%d/%d\n", tm.year, tm.month, tm.day);
}

int main() {
    // We set the random seed
    srand(time(NULL));

    // We generate a random number of years to travel
    int years = rand() % 100;

    // We travel through time
    timeTravel(&timeMachine, years);

    // We print the current state of our Time Machine
    printTimeMachine(timeMachine);

    return 0;
}