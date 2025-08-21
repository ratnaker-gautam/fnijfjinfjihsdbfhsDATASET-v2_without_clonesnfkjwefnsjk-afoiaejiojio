//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    time_t timestamp;
    char description[MAX_DESCRIPTION_LENGTH];
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char* description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    event_t new_event;
    strncpy(new_event.description, description, MAX_DESCRIPTION_LENGTH);
    new_event.timestamp = time(NULL);

    events[num_events++] = new_event;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

void travel_to_event(int event_index) {
    if (event_index < 0 || event_index >= num_events) {
        printf("Invalid event index.\n");
        return;
    }

    event_t target_event = events[event_index];
    time_t target_timestamp = target_event.timestamp;

    printf("Traveling to event #%d: %s\n", event_index, target_event.description);
    printf("Timestamp: %s\n", ctime(&target_timestamp));
}

int main() {
    add_event("Program started");

    int choice;
    do {
        printf("\nTime Travel Simulator\n");
        printf("1. Add event\n");
        printf("2. Print event log\n");
        printf("3. Travel to event\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char description[MAX_DESCRIPTION_LENGTH];
                printf("Enter event description: ");
                scanf("%s", description);
                add_event(description);
                break;
            case 2:
                print_events();
                break;
            case 3:
                int event_index;
                printf("Enter event index: ");
                scanf("%d", &event_index);
                travel_to_event(event_index);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}