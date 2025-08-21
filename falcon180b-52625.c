//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

struct event {
    time_t timestamp;
    char *description;
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;
    time_t current_time = time(NULL);
    char input[100];

    printf("Welcome to the Time Travel Simulator!\n");
    printf("You can enter events in the format 'YYYY-MM-DD HH:MM:SS event description'.\n");
    printf("Type 'travel' to go back in time and'return' to come back to the present.\n");

    while (1) {
        printf("Current time: %s\n", ctime(&current_time));
        printf("> ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "travel") == 0) {
            if (num_events == 0) {
                printf("No events to travel back to.\n");
            } else {
                printf("Enter event number to travel back to: ");
                scanf("%d", &num_events);
                current_time = events[num_events - 1].timestamp;
                printf("Traveled back to event %s\n", events[num_events - 1].description);
            }
        } else if (strcmp(input, "return") == 0) {
            current_time = time(NULL);
            printf("Returned to present time.\n");
        } else {
            char *token = strtok(input, " ");
            if (token == NULL) {
                continue;
            }
            struct tm tm;
            strptime(token, "%Y-%m-%d %H:%M:%S", &tm);
            events[num_events].timestamp = mktime(&tm);
            events[num_events].description = strdup(input);
            num_events++;
            if (num_events == MAX_EVENTS) {
                printf("Maximum number of events reached.\n");
            }
        }
    }

    return 0;
}