//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 80

typedef struct {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(Event* event, FILE* logfile) {
    fprintf(logfile, "%s: %s - %s\n", event->type, event->message, ctime(&event->timestamp));
}

int main() {
    FILE* logfile = fopen("romeo_and_juliet.log", "w");
    if (logfile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    Event events[MAX_EVENTS];
    int num_events = 0;

    strcpy(events[num_events].type, "INFO");
    strcpy(events[num_events].message, "Romeo and Juliet meet at the party.");
    events[num_events].timestamp = time(NULL);
    log_event(&events[num_events], logfile);
    num_events++;

    strcpy(events[num_events].type, "WARNING");
    strcpy(events[num_events].message, "Tybalt sees Romeo at the party.");
    events[num_events].timestamp = time(NULL);
    log_event(&events[num_events], logfile);
    num_events++;

    strcpy(events[num_events].type, "ERROR");
    strcpy(events[num_events].message, "Romeo kills Tybalt.");
    events[num_events].timestamp = time(NULL);
    log_event(&events[num_events], logfile);
    num_events++;

    fclose(logfile);

    return 0;
}