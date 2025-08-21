//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 1000

typedef struct {
    char timestamp[30];
    char event[MAX_EVENT_LENGTH];
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(char* event) {
    time_t now = time(NULL);
    strftime(events[num_events].timestamp, 30, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcpy(events[num_events].event, event);
    num_events++;
}

void print_events() {
    printf("=== Event Log ===\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s: %s\n", events[i].timestamp, events[i].event);
    }
    printf("=== End of Log ===\n");
}

int main() {
    log_event("Program started.");

    int choice;
    do {
        printf("Enter choice:\n1. Log event\n2. Print log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[MAX_EVENT_LENGTH];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_events();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}