//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 256
#define MAX_EVENT_COUNT 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

static Event events[MAX_EVENT_COUNT];
static int event_count = 0;

void log_event(const char* event) {
    if (event_count >= MAX_EVENT_COUNT) {
        fprintf(stderr, "Event buffer is full\n");
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("Events:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s at %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("\n");
        printf("1. Log event\n");
        printf("2. Print events\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event: ");
            char event[MAX_EVENT_SIZE];
            scanf("%s", event);
            log_event(event);
            break;
        case 2:
            print_events();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}