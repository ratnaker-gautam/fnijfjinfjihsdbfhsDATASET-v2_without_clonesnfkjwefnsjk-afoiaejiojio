//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME 1000
#define MAX_EVENTS 100

typedef struct {
    int time;
    int event;
} Event;

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    printf("Welcome to the Time Travel Simulator!\n");

    while (num_events < MAX_EVENTS) {
        int event_type = rand() % 3;
        switch (event_type) {
            case 0:
                printf("A time traveler arrives from the future!\n");
                break;
            case 1:
                printf("A time traveler departs for the past!\n");
                break;
            case 2:
                printf("A paradox is detected and must be resolved!\n");
                break;
        }
        int time = rand() % MAX_TIME;
        events[num_events] = (Event) {.time = time,.event = event_type};
        num_events++;
    }

    printf("The time travel simulation begins...\n\n");

    for (int i = 0; i < num_events; i++) {
        Event event = events[i];
        int time = event.time;
        int event_type = event.event;

        printf("At time %d, ", time);

        switch (event_type) {
            case 0:
                printf("a time traveler arrives from the future!\n");
                break;
            case 1:
                printf("a time traveler departs for the past!\n");
                break;
            case 2:
                printf("a paradox is detected and must be resolved!\n");
                break;
        }

        if (i < num_events - 1) {
            int next_time = events[i + 1].time;
            int next_event_type = events[i + 1].event;

            if (next_time < time) {
                printf("A paradox has occurred! A time traveler from the future arrived before a time traveler from the past departed!\n");
                exit(1);
            }
        }
    }

    printf("The time travel simulation has ended successfully.\n");

    return 0;
}