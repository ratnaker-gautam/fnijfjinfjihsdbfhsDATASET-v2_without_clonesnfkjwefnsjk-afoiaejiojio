//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_EVENTS 1000 // maximum number of events to log
#define EVENT_FILE "event_log.txt" // name of the event log file

// structure to hold event information
typedef struct {
    char description[64]; // event description
    time_t timestamp; // event timestamp
} Event;

// function to log an event
void log_event(const char* description) {
    Event event;
    strncpy(event.description, description, 64);
    event.timestamp = time(NULL);

    // open the event log file in append mode
    int fd = open(EVENT_FILE, O_APPEND | O_WRONLY);
    if (fd == -1) {
        printf("Error: could not open event log file.\n");
        exit(1);
    }

    // write the event to the log file
    if (write(fd, &event, sizeof(Event))!= sizeof(Event)) {
        printf("Error: could not write event to log file.\n");
        close(fd);
        exit(1);
    }

    close(fd);
}

// main function
int main() {
    srand(time(NULL));

    // initialize the event log file
    int fd = open(EVENT_FILE, O_CREAT | O_WRONLY);
    if (fd == -1) {
        printf("Error: could not create event log file.\n");
        exit(1);
    }
    close(fd);

    // generate some random events
    for (int i = 0; i < MAX_EVENTS; ++i) {
        log_event(rand() % 2? "Random event 1" : "Random event 2");
        usleep(rand() % 100000); // wait for a random amount of time
    }

    return 0;
}