//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char *event;
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char *event) {
    if (num_events == MAX_EVENTS) {
        fprintf(stderr, "Error: too many events\n");
        exit(EXIT_FAILURE);
    }

    events[num_events].event = strdup(event);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s\n", events[i].event);
    }
}

void free_events() {
    for (int i = 0; i < num_events; i++) {
        free(events[i].event);
    }
}

int main() {
    char input[MAX_EVENT_LENGTH];

    while (1) {
        printf("Enter an event (or q to quit): ");
        fgets(input, MAX_EVENT_LENGTH, stdin);
        if (strcmp(input, "q\n") == 0) {
            break;
        }

        add_event(input);
    }

    print_events();
    free_events();

    return 0;
}