//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LEN 100

typedef struct {
    char event[MAX_EVENT_LEN];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

int add_event(char* event_str) {
    if (num_events >= MAX_EVENTS) {
        return -1;
    }

    strncpy(events[num_events].event, event_str, MAX_EVENT_LEN);
    events[num_events].timestamp = time(NULL);
    num_events++;

    return 0;
}

int log_event(char* event_str) {
    add_event(event_str);
    return 0;
}

int view_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].event);
    }

    return 0;
}

int main(int argc, char* argv[]) {
    log_event("Program started");

    int choice;
    while (1) {
        printf("1. Add event\n2. View events\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event_str[MAX_EVENT_LEN];
            printf("Enter event: ");
            scanf("%s", event_str);
            add_event(event_str);
            break;
        case 2:
            view_events();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}