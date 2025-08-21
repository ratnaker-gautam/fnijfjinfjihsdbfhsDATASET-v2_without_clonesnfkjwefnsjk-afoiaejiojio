//Falcon-180B DATASET v1.0 Category: System event logger ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 100

struct event {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
};

void log_event(const char* type, const char* message) {
    struct event event;
    strncpy(event.type, type, EVENT_SIZE);
    strncpy(event.message, message, EVENT_SIZE);
    event.timestamp = time(NULL);

    FILE* logfile = fopen("event_log.txt", "a");
    if (logfile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    fprintf(logfile, "%s - %s\n", event.type, event.message);
    fclose(logfile);
}

void display_log() {
    FILE* logfile = fopen("event_log.txt", "r");
    if (logfile == NULL) {
        printf("No events logged yet.\n");
        return;
    }

    char line[EVENT_SIZE + 1];
    while (fgets(line, EVENT_SIZE, logfile)!= NULL) {
        printf("%s", line);
    }

    fclose(logfile);
}

int main() {
    log_event("Program start", "Starting program...");

    // Simulate some events
    log_event("Button click", "Button clicked.");
    log_event("Data saved", "Data saved to database.");
    log_event("Error", "An error occurred.");

    // Wait for user input before exiting
    printf("Press any key to exit...\n");
    getchar();

    return 0;
}