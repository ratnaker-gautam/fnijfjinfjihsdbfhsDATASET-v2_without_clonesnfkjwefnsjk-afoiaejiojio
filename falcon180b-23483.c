//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 1000 // maximum number of events to be logged
#define EVENT_SIZE 100 // size of each event

typedef struct {
    time_t timestamp; // timestamp of the event
    char message[EVENT_SIZE]; // message of the event
} Event;

Event events[MAX_EVENTS]; // array to store events
int event_count = 0; // number of events logged

// function to log an event
void log_event(char* message) {
    time_t now = time(NULL);
    strftime(events[event_count].message, EVENT_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(events[event_count].message, " ");
    strcat(events[event_count].message, message);
    events[event_count].timestamp = now;
    event_count++;
}

// function to display all logged events
void display_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s\n", events[i].message);
    }
}

int main() {
    // initialize random seed
    srand(time(NULL));

    // log some sample events
    log_event("Program started");
    int random_number = rand() % 100;
    char* message = (random_number % 2 == 0)? "Even number generated" : "Odd number generated";
    log_event(message);

    // wait for user input before exiting
    printf("Press enter to exit...\n");
    getchar();

    return 0;
}