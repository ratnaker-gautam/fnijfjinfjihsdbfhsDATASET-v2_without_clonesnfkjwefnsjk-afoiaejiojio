//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 512
#define MAX_EVENTS 100

typedef struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void add_event(Event* events, int num_events, const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return;
    }

    strncpy(events[num_events].message, message, MAX_EVENT_LENGTH - 1);
    events[num_events].message[MAX_EVENT_LENGTH - 1] = '\0';
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events(Event* events, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%s %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Program started");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Add event\n");
        printf("2. Print events\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[MAX_EVENT_LENGTH];
            printf("Enter event message: ");
            scanf("%s", message);
            add_event(events, num_events, message);
            break;

        case 2:
            print_events(events, num_events);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}