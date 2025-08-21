//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 50

struct event {
    time_t timestamp;
    char description[MAX_EVENT_LENGTH];
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;
    time_t current_time = time(NULL);
    char input[MAX_EVENT_LENGTH];

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can enter events that will happen in the future.\n");
    printf("To travel to the future, type 'travel' followed by the number of seconds you want to travel.\n");
    printf("To add an event, type 'event' followed by the event description.\n");
    printf("To view the timeline, type 'timeline'.\n");
    printf("To exit, type 'quit'.\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_EVENT_LENGTH, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "travel") == 0) {
            char *token = strtok(input, " ");
            int seconds = atoi(token);
            current_time += seconds;
            printf("You have traveled %d seconds into the future.\n", seconds);
        } else if (strcmp(input, "event") == 0) {
            char *token = strtok(input, " ");
            strcpy(events[num_events].description, token);
            events[num_events].timestamp = current_time + atoi(token);
            num_events++;
        } else if (strcmp(input, "timeline") == 0) {
            for (int i = 0; i < num_events; i++) {
                struct tm *event_time = localtime(&events[i].timestamp);
                printf("%s (%d seconds from now)\n", events[i].description, difftime(events[i].timestamp, current_time));
            }
        }
    }

    return 0;
}