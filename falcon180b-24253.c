//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LEN 50

typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char* name) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events\n");
        return;
    }

    event_t event;
    strncpy(event.name, name, MAX_EVENT_NAME_LEN);
    event.timestamp = time(NULL);

    events[num_events++] = event;
}

void travel_to_event(int index) {
    if (index < 0 || index >= num_events) {
        printf("Error: Invalid event index\n");
        return;
    }

    event_t event = events[index];
    printf("Traveling to event '%s' at %s\n", event.name, ctime(&event.timestamp));
}

void main() {
    srand(time(NULL));

    add_event("First event");
    add_event("Second event");
    add_event("Third event");

    int choice;
    do {
        printf("1. Add event\n");
        printf("2. Travel to event\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_EVENT_NAME_LEN];
            printf("Enter the name of the event: ");
            scanf("%s", name);
            add_event(name);
            break;

        case 2:
            int index;
            printf("Enter the index of the event you want to travel to: ");
            scanf("%d", &index);
            travel_to_event(index);
            break;

        case 3:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice\n");
        }
    } while (choice!= 3);
}