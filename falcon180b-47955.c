//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LOG_SIZE 2048
#define LOG_FILE "event_log.txt"

typedef struct {
    char event[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

void log_event(char* event) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.event, event, MAX_LOG_SIZE);
    entry.event[MAX_LOG_SIZE-1] = '\0';
    entry.timestamp = time(NULL);

    fprintf(log_file, "%s\t%ld\n", entry.event, entry.timestamp);
    fclose(log_file);
}

int main() {
    printf("Event Logger Started\n");

    while (1) {
        char input[MAX_LOG_SIZE];
        printf("Enter event to log: ");
        fgets(input, MAX_LOG_SIZE, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Convert input to uppercase
        for (int i = 0; i < strlen(input); i++) {
            input[i] = toupper(input[i]);
        }

        log_event(input);
    }

    return 0;
}