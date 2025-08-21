//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

typedef struct {
    time_t timestamp;
    char *description;
} Event;

int main(int argc, char *argv[]) {
    int num_events = 0;
    Event events[MAX_EVENTS];
    time_t current_time = time(NULL);

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can travel through time by entering a timestamp in seconds since January 1, 1970.\n");
    printf("Type 'quit' to exit.\n");

    while (1) {
        printf("> ");
        char input[100];
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }

        if (num_events >= MAX_EVENTS) {
            printf("Maximum number of events reached. Please delete an existing event.\n");
            continue;
        }

        char *timestamp_str = strtok(input, " ");
        if (timestamp_str == NULL) {
            printf("Invalid input. Please enter a timestamp.\n");
            continue;
        }

        events[num_events].timestamp = atoi(timestamp_str);
        char *description = strtok(NULL, " ");
        if (description == NULL) {
            printf("Invalid input. Please enter a description.\n");
            continue;
        }

        events[num_events].description = strdup(description);
        num_events++;

        printf("Event added: %s at %ld\n", events[num_events - 1].description, events[num_events - 1].timestamp);
    }

    printf("\nTraveling through time...\n");
    for (int i = 0; i < num_events; i++) {
        time_t target_time = events[i].timestamp;
        while (difftime(current_time, target_time) > 0) {
            current_time = time(NULL);
            printf("Traveling to %s...\n", events[i].description);
        }
        printf("Arrived at %s.\n", events[i].description);
    }

    return 0;
}