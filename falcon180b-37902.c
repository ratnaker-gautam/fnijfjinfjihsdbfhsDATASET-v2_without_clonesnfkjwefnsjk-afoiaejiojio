//Falcon-180B DATASET v1.0 Category: System event logger ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 256
#define MAX_EVENT_HISTORY 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENT_HISTORY];
    int num_events;
} EventHistory;

void addEvent(EventHistory *history, char *event) {
    Event newEvent;
    strncpy(newEvent.event, event, MAX_EVENT_SIZE);
    newEvent.timestamp = time(NULL);
    history->events[history->num_events++] = newEvent;
}

void printEventHistory(EventHistory *history) {
    printf("Event History:\n");
    for (int i = 0; i < history->num_events; i++) {
        printf("%s: %s\n", ctime(&history->events[i].timestamp), history->events[i].event);
    }
}

int main() {
    EventHistory eventHistory;
    eventHistory.num_events = 0;

    addEvent(&eventHistory, "Program started");

    int choice;
    while (1) {
        printf("\nEvent Logger Menu:\n");
        printf("1. Add event\n");
        printf("2. Print event history\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: {
            char event[MAX_EVENT_SIZE];
            printf("Enter event: ");
            scanf("%s", event);
            addEvent(&eventHistory, event);
            break;
        }
        case 2: {
            printEventHistory(&eventHistory);
            break;
        }
        case 3: {
            printf("Exiting...\n");
            exit(0);
        }
        default: {
            printf("Invalid choice!\n");
        }
        }
    }

    return 0;
}