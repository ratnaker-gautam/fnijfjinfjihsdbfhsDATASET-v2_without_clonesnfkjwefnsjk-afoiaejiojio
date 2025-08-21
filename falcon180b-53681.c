//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 100

typedef struct {
    char event_type[MAX_EVENT_LENGTH];
    char event_description[MAX_EVENT_LENGTH];
    time_t event_timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(char* event_type, char* event_description) {
    strncpy(events[event_count].event_type, event_type, MAX_EVENT_LENGTH);
    strncpy(events[event_count].event_description, event_description, MAX_EVENT_LENGTH);
    events[event_count].event_timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("Event Count: %d\n", event_count);
    for(int i = 0; i < event_count; i++) {
        printf("Event Type: %s\n", events[i].event_type);
        printf("Event Description: %s\n", events[i].event_description);
        printf("Event Timestamp: %s\n\n", ctime(&events[i].event_timestamp));
    }
}

int main() {
    srand(time(NULL));
    int rand_num;

    for(int i = 0; i < 100; i++) {
        rand_num = rand() % 4; // Generates a random number between 0 and 3
        switch(rand_num) {
            case 0:
                log_event("Login", "User logged in successfully");
                break;
            case 1:
                log_event("Logout", "User logged out");
                break;
            case 2:
                log_event("Error", "An error occurred");
                break;
            case 3:
                log_event("Warning", "A warning message was displayed");
                break;
        }
    }

    print_events();

    return 0;
}