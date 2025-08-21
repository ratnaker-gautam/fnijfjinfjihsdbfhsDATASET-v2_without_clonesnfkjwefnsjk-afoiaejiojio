//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 256
#define MAX_NUM_EVENTS 1000

typedef struct {
    char event_type[MAX_EVENT_SIZE];
    char event_message[MAX_EVENT_SIZE];
    time_t event_time;
} event_t;

event_t events[MAX_NUM_EVENTS];
int num_events = 0;

int add_event(char* event_type, char* event_message) {
    if (num_events >= MAX_NUM_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return -1;
    }

    strncpy(events[num_events].event_type, event_type, MAX_EVENT_SIZE);
    strncpy(events[num_events].event_message, event_message, MAX_EVENT_SIZE);
    events[num_events].event_time = time(NULL);

    num_events++;

    return 0;
}

int display_events() {
    printf("Event Type\tEvent Message\tTimestamp\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < num_events; i++) {
        printf("%s\t%s\t%s\n", events[i].event_type, events[i].event_message, ctime(&events[i].event_time));
    }

    return 0;
}

int main() {
    add_event("INFO", "Program started");

    int choice;
    while (1) {
        printf("\n1. Add event\n2. Display events\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event_type[MAX_EVENT_SIZE];
                char event_message[MAX_EVENT_SIZE];
                printf("Enter event type: ");
                scanf("%s", event_type);
                printf("Enter event message: ");
                scanf("%s", event_message);
                add_event(event_type, event_message);
                break;
            case 2:
                display_events();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}