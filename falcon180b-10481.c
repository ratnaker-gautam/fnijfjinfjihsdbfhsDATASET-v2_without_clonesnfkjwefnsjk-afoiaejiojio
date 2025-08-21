//Falcon-180B DATASET v1.0 Category: System event logger ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_SIZE 256

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *logFile;
    Event events[MAX_EVENTS];
    int numEvents = 0;
    char logFilePath[MAX_EVENT_SIZE];

    // Get the current date and time
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(logFilePath, sizeof(logFilePath), "event_log_%Y-%m-%d_%H-%M-%S.txt", tm);

    // Open the log file for writing
    logFile = fopen(logFilePath, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    // Loop until the user decides to quit
    while (1) {
        printf("Enter an event (or type 'quit' to exit):\n");
        fflush(stdout);
        fgets(events[numEvents].event, MAX_EVENT_SIZE, stdin);

        // Check if the user wants to quit
        if (strcmp(events[numEvents].event, "quit") == 0) {
            break;
        }

        // Add the event to the log file
        fprintf(logFile, "%s - %s\n", events[numEvents].event, ctime(&now));
        numEvents++;

        // Check if we need to rotate the log file
        if (numEvents == MAX_EVENTS) {
            fclose(logFile);
            numEvents = 0;

            // Open a new log file with the current date and time
            strftime(logFilePath, sizeof(logFilePath), "event_log_%Y-%m-%d_%H-%M-%S.txt", tm);
            logFile = fopen(logFilePath, "w");
            if (logFile == NULL) {
                printf("Error: Could not open log file.\n");
                exit(1);
            }
        }
    }

    // Close the log file
    fclose(logFile);

    return 0;
}