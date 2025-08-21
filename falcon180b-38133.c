//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *logfile;
    Event events[MAX_EVENTS];
    int num_events = 0;
    char filename[64];

    // Get current time and format as string
    time_t now = time(NULL);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", localtime(&now));

    // Create log file name with timestamp
    strcpy(filename, "event_log_");
    strcat(filename, timestamp_str);
    strcat(filename, ".txt");

    // Open log file for writing
    logfile = fopen(filename, "w+");
    if (logfile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    // Loop until user decides to quit
    while (1) {
        printf("\nEnter event (or type 'quit' to exit):\n");
        fflush(stdout);
        fgets(events[num_events].event, EVENT_SIZE, stdin);

        // Check if user wants to quit
        if (strcmp(events[num_events].event, "quit") == 0) {
            break;
        }

        // Log event to file
        fprintf(logfile, "%s - %s\n", events[num_events].event, timestamp_str);
        num_events++;

        // Check if we need to rotate log file
        if (num_events == MAX_EVENTS) {
            fclose(logfile);
            logfile = fopen(filename, "w+");
            if (logfile == NULL) {
                printf("Error: could not open log file.\n");
                return 1;
            }
            num_events = 0;
        }
    }

    // Close log file
    fclose(logfile);

    return 0;
}