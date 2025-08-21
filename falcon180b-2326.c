//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_DATE_LENGTH 20

typedef struct {
    char date[EVENT_DATE_LENGTH];
    char description[80];
} Event;

void add_event(Event events[], int num_events, char* date, char* description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    strcpy(events[num_events].date, date);
    strcpy(events[num_events].description, description);

    num_events++;
}

void print_events(Event events[], int num_events) {
    printf("Events:\n");

    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].date, events[i].description);
    }
}

int main() {
    int num_events = 0;
    Event events[MAX_EVENTS];

    printf("Welcome to the Time Travel Simulator!\n");
    printf("Please enter the date and description of an event in the format YYYY-MM-DD: Event Description\n");

    char input[100];
    while (fgets(input, 100, stdin)!= NULL) {
        char* date = strtok(input, ":");
        char* description = strtok(NULL, "\n");

        if (date == NULL || description == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }

        add_event(events, num_events, date, description);
    }

    printf("Enter the date you want to travel to in the format YYYY-MM-DD:\n");
    char target_date[EVENT_DATE_LENGTH];
    fgets(target_date, EVENT_DATE_LENGTH, stdin);

    time_t target_time = strptime(target_date, "%Y-%m-%d", NULL);
    if (target_time == NULL) {
        printf("Error: Invalid date.\n");
        return 1;
    }

    printf("You have traveled to %s.\n", target_date);
    printf("Events:\n");

    for (int i = 0; i < num_events; i++) {
        struct tm event_time;
        strptime(events[i].date, "%Y-%m-%d", &event_time);

        time_t event_seconds = mktime(&event_time);
        time_t diff_seconds = difftime(target_time, event_seconds);

        if (diff_seconds >= 0) {
            printf("%s - %s\n", events[i].date, events[i].description);
        }
    }

    return 0;
}