//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time periods
#define MAX_PERIODS 10

// Define the maximum number of events per period
#define MAX_EVENTS 10

// Define the structure of a time period
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    char *description;
} TimePeriod;

// Define the structure of an event
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    char *description;
} Event;

// Create an array of time periods
TimePeriod periods[MAX_PERIODS];

// Create an array of events
Event events[MAX_EVENTS];

// Initialize the time periods
void init_periods() {
    for (int i = 0; i < MAX_PERIODS; i++) {
        periods[i].year = 1900 + i;
        periods[i].month = 1 + (i % 12);
        periods[i].day = 1 + (i % 31);
        periods[i].hour = i % 24;
        periods[i].minute = i % 60;
        periods[i].second = i % 60;
        periods[i].description = "This is a time period.";
    }
}

// Initialize the events
void init_events() {
    for (int i = 0; i < MAX_EVENTS; i++) {
        events[i].year = 1900 + i;
        events[i].month = 1 + (i % 12);
        events[i].day = 1 + (i % 31);
        events[i].hour = i % 24;
        events[i].minute = i % 60;
        events[i].second = i % 60;
        events[i].description = "This is an event.";
    }
}

// Print the time periods
void print_periods() {
    for (int i = 0; i < MAX_PERIODS; i++) {
        printf("Time period %d:\n", i);
        printf("    Year: %d\n", periods[i].year);
        printf("    Month: %d\n", periods[i].month);
        printf("    Day: %d\n", periods[i].day);
        printf("    Hour: %d\n", periods[i].hour);
        printf("    Minute: %d\n", periods[i].minute);
        printf("    Second: %d\n", periods[i].second);
        printf("    Description: %s\n", periods[i].description);
    }
}

// Print the events
void print_events() {
    for (int i = 0; i < MAX_EVENTS; i++) {
        printf("Event %d:\n", i);
        printf("    Year: %d\n", events[i].year);
        printf("    Month: %d\n", events[i].month);
        printf("    Day: %d\n", events[i].day);
        printf("    Hour: %d\n", events[i].hour);
        printf("    Minute: %d\n", events[i].minute);
        printf("    Second: %d\n", events[i].second);
        printf("    Description: %s\n", events[i].description);
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the time periods
    init_periods();

    // Initialize the events
    init_events();

    // Print the time periods
    print_periods();

    // Print the events
    print_events();

    return 0;
}