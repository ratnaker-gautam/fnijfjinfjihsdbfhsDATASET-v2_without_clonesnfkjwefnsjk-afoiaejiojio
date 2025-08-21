//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>

// Define the maximum number of events that can be logged
#define MAX_EVENTS 100

// Define the structure for each event
typedef struct {
    char *description; // Description of the event
    int year; // Year in which the event occurred
    int month; // Month in which the event occurred
    int day; // Day in which the event occurred
} Event;

// Declare the array to store events
Event events[MAX_EVENTS];

// Declare the number of events logged so far
int num_events = 0;

// Function to log an event
void log_event(char *description, int year, int month, int day) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }
    events[num_events].description = description;
    events[num_events].year = year;
    events[num_events].month = month;
    events[num_events].day = day;
    num_events++;
}

// Function to display all events
void display_events() {
    if (num_events == 0) {
        printf("No events have been logged.\n");
        return;
    }
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%d. %s (%d-%02d-%02d)\n", i+1, events[i].description, events[i].year, events[i].month, events[i].day);
    }
}

// Main function
int main() {
    // Log some events
    log_event("The Kingdom of Eldoria was founded.", 1200, 1, 1);
    log_event("The Great War began.", 1300, 5, 15);
    log_event("The Treaty of Peace was signed.", 1350, 10, 5);

    // Display all events
    display_events();

    return 0;
}