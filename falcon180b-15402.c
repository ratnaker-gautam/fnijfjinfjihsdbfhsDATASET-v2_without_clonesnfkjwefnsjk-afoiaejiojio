//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_TIME_TRAVEL 10
#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    time_t time;
    char event[MAX_EVENT_LENGTH];
} TimeTravelEvent;

TimeTravelEvent events[MAX_EVENTS];
int num_events = 0;

void add_event(char* event) {
    strncpy(events[num_events].event, event, MAX_EVENT_LENGTH);
    events[num_events].time = time(NULL);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].time), events[i].event);
    }
}

int main() {
    srand(time(NULL));

    add_event("Traveled to the year 2050");
    add_event("Met my future self");
    add_event("Witnessed a historic event");
    add_event("Changed the course of history");
    add_event("Returned to present day");

    print_events();

    int choice;
    do {
        printf("Enter your choice:\n1. Travel back in time\n2. Travel forward in time\n3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Travel back in time
                break;
            case 2:
                // Travel forward in time
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}