//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100

typedef struct {
    time_t timestamp;
    char *description;
} Event;

int main() {
    int num_events = 0;
    Event events[MAX_EVENTS];
    char input[100];
    time_t current_time = time(NULL);

    printf("Welcome to the Time Travel Simulator!\n");
    printf("Enter 'travel' followed by a timestamp (in seconds since epoch) to go back in time.\n");
    printf("Enter 'event' followed by a description to create a new event.\n");
    printf("Enter 'quit' to exit.\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "travel") == 0) {
            char *timestamp_str = strtok(input, " ");
            time_t target_time = atoi(timestamp_str);

            if (target_time < current_time) {
                printf("Error: cannot travel to the future.\n");
            } else {
                current_time = target_time;
                printf("Traveled back in time to %s.\n", ctime(&current_time));
            }
        } else if (strcmp(input, "event") == 0) {
            char *description = strtok(input, " ");

            if (num_events >= MAX_EVENTS) {
                printf("Error: maximum number of events reached.\n");
            } else {
                events[num_events].timestamp = current_time;
                events[num_events].description = strdup(description);
                num_events++;
                printf("Created new event: %s\n", description);
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}