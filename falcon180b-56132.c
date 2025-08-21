//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 100

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int eventCount = 0;

void logEvent(const char* event) {
    time_t now = time(NULL);
    strncpy(events[eventCount].event, event, EVENT_SIZE - 1);
    events[eventCount].event[EVENT_SIZE - 1] = '\0';
    events[eventCount].timestamp = now;
    eventCount++;
}

void displayEvents() {
    for (int i = 0; i < eventCount; i++) {
        printf("%s - %ld\n", events[i].event, events[i].timestamp);
    }
}

int main() {
    logEvent("Program started");
    int choice;
    do {
        printf("1. Log event\n2. Display events\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char event[EVENT_SIZE];
                printf("Enter event: ");
                scanf("%s", event);
                logEvent(event);
                break;
            case 2:
                displayEvents();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);
    return 0;
}