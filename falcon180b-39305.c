//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

struct event {
    time_t time;
    char *description;
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;
    time_t current_time = time(NULL);

    while (num_events < MAX_EVENTS) {
        printf("Enter an event (or leave blank to finish):\n");
        char input[100];
        fgets(input, 100, stdin);

        if (input[0] == '\n') {
            break;
        }

        struct tm *event_time = NULL;
        strptime(input, "%Y-%m-%d %T", &event_time);
        time_t event_timestamp = mktime(event_time);

        if (event_timestamp <= current_time) {
            printf("Event must be in the future.\n");
        } else {
            events[num_events] = (struct event) {
               .time = event_timestamp,
               .description = strdup(input)
            };
            num_events++;
        }
    }

    printf("Traveling through time...\n");
    for (int i = 0; i < num_events; i++) {
        time_travel(events[i].time);
        printf("%s\n", events[i].description);
    }

    return 0;
}

void time_travel(time_t destination_time) {
    time_t delta_time = destination_time - time(NULL);

    if (delta_time > 0) {
        sleep(delta_time);
    } else {
        fprintf(stderr, "Error: Cannot travel back in time.\n");
    }
}