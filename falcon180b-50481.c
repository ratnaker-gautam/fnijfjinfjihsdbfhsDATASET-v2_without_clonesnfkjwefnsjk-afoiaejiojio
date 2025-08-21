//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 50

struct event {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
};

void log_event(struct event *event, FILE *logfile) {
    fprintf(logfile, "Type: %s\n", event->type);
    fprintf(logfile, "Message: %s\n", event->message);
    fprintf(logfile, "Timestamp: %s\n\n", ctime(&event->timestamp));
}

int main() {
    FILE *logfile;
    char logfilename[50] = "event_log.txt";
    struct event events[MAX_EVENTS];
    int nevents = 0;

    logfile = fopen(logfilename, "a");
    if (logfile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (1) {
        printf("Enter event type (up to %d characters): ", EVENT_SIZE - 1);
        scanf("%49s", events[nevents].type);

        printf("Enter event message (up to %d characters): ", EVENT_SIZE - 1);
        scanf("%49s", events[nevents].message);

        events[nevents].timestamp = time(NULL);
        nevents++;

        if (nevents >= MAX_EVENTS) {
            printf("Log is full. Exiting.\n");
            break;
        }
    }

    for (int i = 0; i < nevents; i++) {
        log_event(&events[i], logfile);
    }

    fclose(logfile);
    return 0;
}