//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 80

// Struct to hold event data
typedef struct {
    time_t timestamp;
    char message[EVENT_SIZE];
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

// Function to add an event
void add_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full.\n");
        return;
    }

    events[event_count].timestamp = time(NULL);
    strcpy(events[event_count].message, message);
    event_count++;
}

// Function to print all events
void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

// Function to check for intrusion attempts
void check_intrusion() {
    char* keywords[] = {"attack", "hack", "exploit", "vulnerability"};
    int keyword_count = sizeof(keywords) / sizeof(char*);

    for (int i = 0; i < event_count; i++) {
        for (int j = 0; j < keyword_count; j++) {
            if (strstr(events[i].message, keywords[j])) {
                printf("Possible intrusion attempt detected at %s.\n", ctime(&events[i].timestamp));
                break;
            }
        }
    }
}

int main() {
    add_event("System started.");
    add_event("User logged in.");
    add_event("File accessed.");
    add_event("Network connection established.");

    print_events();

    check_intrusion();

    return 0;
}