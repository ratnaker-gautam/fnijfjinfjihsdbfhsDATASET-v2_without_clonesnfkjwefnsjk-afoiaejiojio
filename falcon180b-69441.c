//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 40

struct event {
    char *description;
    time_t timestamp;
};

void add_event(struct event *events, int num_events, char *description, time_t timestamp) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return;
    }

    events[num_events].description = description;
    events[num_events].timestamp = timestamp;

    num_events++;
}

void print_events(struct event events[], int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].description, ctime(&events[i].timestamp));
    }
}

int main() {
    int num_events = 0;
    struct event events[MAX_EVENTS];
    char input[EVENT_SIZE];
    char *description;
    time_t timestamp;

    while (1) {
        printf("Enter an event description (up to %d characters):\n", EVENT_SIZE - 1);
        fgets(input, EVENT_SIZE, stdin);
        description = input;
        description[strcspn(description, "\n")] = '\0';

        if (strlen(description) == 0) {
            printf("Error: Event description cannot be empty.\n");
            continue;
        }

        timestamp = time(NULL);
        add_event(events, num_events, description, timestamp);
        num_events++;

        printf("Event added successfully!\n");
    }

    return 0;
}