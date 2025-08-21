//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME_LENGTH 20
#define MAX_EVENT_DESCRIPTION_LENGTH 100

typedef struct Event {
    char name[MAX_EVENT_NAME_LENGTH];
    char description[MAX_EVENT_DESCRIPTION_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(char *name, char *description, time_t timestamp) {
    if (num_events == MAX_EVENTS) {
        printf("Error: maximum number of events reached\n");
        return;
    }

    strcpy(events[num_events].name, name);
    strcpy(events[num_events].description, description);
    events[num_events].timestamp = timestamp;
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s: %s\n", events[i].name, events[i].description);
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate some random events
    for (int i = 0; i < MAX_EVENTS; i++) {
        char name[MAX_EVENT_NAME_LENGTH];
        char description[MAX_EVENT_DESCRIPTION_LENGTH];
        time_t timestamp;

        // Generate a random name
        for (int j = 0; j < MAX_EVENT_NAME_LENGTH; j++) {
            name[j] = (char) ('a' + rand() % 26);
        }
        name[MAX_EVENT_NAME_LENGTH - 1] = '\0';

        // Generate a random description
        for (int j = 0; j < MAX_EVENT_DESCRIPTION_LENGTH; j++) {
            description[j] = (char) ('a' + rand() % 26);
        }
        description[MAX_EVENT_DESCRIPTION_LENGTH - 1] = '\0';

        // Generate a random timestamp
        timestamp = time(NULL) + rand() % (60 * 60 * 24 * 365);

        // Add the event to the list
        add_event(name, description, timestamp);
    }

    // Print the events
    print_events();

    return 0;
}