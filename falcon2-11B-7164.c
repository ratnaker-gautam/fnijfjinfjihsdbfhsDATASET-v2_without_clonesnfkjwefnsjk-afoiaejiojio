//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_LINE_LENGTH 100
#define MAX_EVENTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char line[MAX_LINE_LENGTH];
    int event;
} event_t;

int main() {
    event_t events[MAX_EVENTS];
    int num_events = 0;

    printf("Welcome to the Event Logger!\n");

    while (1) {
        printf("Enter the name of the event (or 'quit' to quit): ");
        fgets(events[num_events].name, MAX_NAME_LENGTH, stdin);

        if (strcmp(events[num_events].name, "quit") == 0) {
            break;
        }

        printf("Enter the line of the event (or 'quit' to quit): ");
        fgets(events[num_events].line, MAX_LINE_LENGTH, stdin);

        if (strcmp(events[num_events].line, "quit") == 0) {
            break;
        }

        events[num_events].event = num_events + 1;

        num_events++;

        if (num_events == MAX_EVENTS) {
            printf("Sorry, the event log is full!\n");
        }
    }

    printf("Event log:\n");

    for (int i = 0; i < num_events; i++) {
        printf("%d: %s - %s\n", i, events[i].name, events[i].line);
    }

    return 0;
}