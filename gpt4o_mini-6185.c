//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 10000

typedef struct {
    int year;
    int month;
    int day;
    char event[256];
} TimeEvent;

typedef struct {
    TimeEvent events[MAX_YEARS];
    int count;
} Timeline;

void initialize_timeline(Timeline *timeline) {
    timeline->count = 0;
}

void add_event(Timeline *timeline, int year, int month, int day, const char *event) {
    if (timeline->count < MAX_YEARS) {
        timeline->events[timeline->count].year = year;
        timeline->events[timeline->count].month = month;
        timeline->events[timeline->count].day = day;
        strncpy(timeline->events[timeline->count].event, event, 255);
        timeline->events[timeline->count].event[255] = '\0'; // Ensure null-termination
        timeline->count++;
    } else {
        printf("Timeline is full, unable to add more events.\n");
    }
}

void display_timeline(const Timeline *timeline) {
    printf("\n--- Timeline of Events ---\n");
    for (int i = 0; i < timeline->count; i++) {
        printf("%04d-%02d-%02d: %s\n", timeline->events[i].year,
               timeline->events[i].month, timeline->events[i].day, timeline->events[i].event);
    }
}

void time_travel(const Timeline *timeline, int travel_years) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    
    tm_info->tm_year += travel_years; // Adjust the year
    mktime(tm_info); // Normalize

    printf("\nTime traveling to: %04d-%02d-%02d\n",
           tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday);
    
    // Display events in the new timeline
    for (int i = 0; i < timeline->count; i++) {
        if (timeline->events[i].year == (tm_info->tm_year + 1900)) {
            printf("Event found: %s on %04d-%02d-%02d\n", 
                   timeline->events[i].event,
                   timeline->events[i].year,
                   timeline->events[i].month,
                   timeline->events[i].day);
        }
    }
}

int main() {
    Timeline my_timeline;
    initialize_timeline(&my_timeline);
    
    // Adding historical events
    add_event(&my_timeline, 1776, 7, 4, "Declaration of Independence");
    add_event(&my_timeline, 1865, 4, 9, "End of Civil War");
    add_event(&my_timeline, 1969, 7, 20, "Apollo 11 Moon Landing");
    add_event(&my_timeline, 1991, 12, 26, "Soviet Union Dissolution");
    add_event(&my_timeline, 2023, 12, 31, "Future Event: Potential Time Travel Breakthrough");

    display_timeline(&my_timeline);
    
    // Simulate time travel
    int years_to_travel;
    printf("\nEnter number of years to travel into the future: ");
    scanf("%d", &years_to_travel);
    time_travel(&my_timeline, years_to_travel);

    printf("\nNavigating back through timeline...\n");
    // Example of a reverse travel
    for (int i = 0; i < 5; i++) {
        printf("Returning to Year %d...\n", 2023 - i);
        time_travel(&my_timeline, -i);
    }

    printf("\nSimulation Complete.\n");
    return 0;
}