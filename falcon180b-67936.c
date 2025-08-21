//Falcon-180B DATASET v1.0 Category: System event logger ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000 // maximum number of logs to store
#define LOG_FILE "event_log.txt" // name of the log file

// structure to hold log entries
typedef struct {
    char event[100]; // event description
    time_t timestamp; // event timestamp
} LogEntry;

// function to add a new log entry
void addLogEntry(LogEntry* log, char* event) {
    strncpy(log->event, event, sizeof(log->event));
    log->timestamp = time(NULL);
}

// function to write the log to a file
void writeLog(LogEntry log[]) {
    FILE* file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        printf("Error: could not open log file.\n");
        return;
    }

    fprintf(file, "%s - %ld\n", log[0].event, log[0].timestamp);

    fclose(file);
}

// function to display the log
void displayLog(LogEntry log[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%s - %ld\n", log[i].event, log[i].timestamp);
    }
}

int main() {
    LogEntry log[MAX_LOG_SIZE]; // initialize the log array
    int size = 0; // keep track of the number of logs

    while (1) {
        // prompt the user for an event
        printf("Enter an event (or press ENTER to exit): ");
        char event[100];
        fgets(event, sizeof(event), stdin);

        // check if the user wants to exit
        if (strcmp(event, "\n") == 0) {
            break;
        }

        // add the event to the log
        addLogEntry(&log[size], event);
        size++;

        // check if the log is full
        if (size >= MAX_LOG_SIZE) {
            printf("Error: log is full.\n");
            break;
        }
    }

    // write the log to a file
    writeLog(log);

    // display the log
    printf("Log:\n");
    displayLog(log, size);

    return 0;
}