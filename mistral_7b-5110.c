//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TIMES 10
#define MAX_EVENTS 5

struct Event {
    int year;
    int month;
    int day;
    char description[100];
};

struct TimeMachine {
    struct Event events[MAX_EVENTS];
    int currentTimeIndex;
};

void travelBackInTime(struct TimeMachine* machine) {
    if (machine->currentTimeIndex > 0) {
        machine->currentTimeIndex--;
        printf("You have traveled back in time to %d-%d-%d\n", machine->events[machine->currentTimeIndex].year, machine->events[machine->currentTimeIndex].month, machine->events[machine->currentTimeIndex].day);
        printf("Event: %s\n", machine->events[machine->currentTimeIndex].description);
    } else {
        printf("You are already at the earliest possible time\n");
    }
}

void addEvent(struct TimeMachine* machine, int year, int month, int day, char* description) {
    if (machine->currentTimeIndex < MAX_TIMES - 1) {
        machine->events[machine->currentTimeIndex].year = year;
        machine->events[machine->currentTimeIndex].month = month;
        machine->events[machine->currentTimeIndex].day = day;
        strcpy(machine->events[machine->currentTimeIndex].description, description);
        machine->currentTimeIndex++;
    } else {
        printf("The time machine can only hold %d events\n", MAX_TIMES);
    }
}

int main() {
    struct TimeMachine machine;
    machine.currentTimeIndex = 0;

    addEvent(&machine, 2022, 1, 1, "New Year's Day");
    addEvent(&machine, 2022, 2, 14, "Valentine's Day");
    addEvent(&machine, 2022, 3, 17, "St. Patrick's Day");
    addEvent(&machine, 2022, 4, 25, "Easter Sunday");
    addEvent(&machine, 2022, 5, 30, "May Day");

    travelBackInTime(&machine);
    travelBackInTime(&machine);
    travelBackInTime(&machine);

    return 0;
}