//Falcon-180B DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

struct event {
    char message[EVENT_SIZE];
    time_t timestamp;
};

int main() {
    FILE *logfile;
    struct event events[MAX_EVENTS];
    int num_events = 0;
    char filename[64];

    strcpy(filename, "event_log.txt");
    logfile = fopen(filename, "a");

    if (logfile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (1) {
        printf("Enter an event (or type 'quit' to exit):\n");
        fgets(events[num_events].message, EVENT_SIZE, stdin);

        if (strcmp(events[num_events].message, "quit") == 0) {
            break;
        }

        events[num_events].timestamp = time(NULL);
        num_events++;

        if (num_events >= MAX_EVENTS) {
            printf("Log is full. Exiting.\n");
            break;
        }
    }

    fclose(logfile);

    logfile = fopen(filename, "a");

    if (logfile == NULL) {
        printf("Error opening log file for writing.\n");
        return 1;
    }

    for (int i = 0; i < num_events; i++) {
        fprintf(logfile, "%s - %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(logfile);

    return 0;
}