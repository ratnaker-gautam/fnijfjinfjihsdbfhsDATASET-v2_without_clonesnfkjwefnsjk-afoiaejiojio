//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

void log_entry(char* message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_ENTRY_LENGTH);
    entry.timestamp = time(NULL);
    add_to_log(&entry);
}

void add_to_log(LogEntry* entry) {
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %s\n", ctime(&entry->timestamp), entry->message);
    fclose(log_file);
}

int main() {
    int num_entries = 0;
    LogEntry log[MAX_LOG_ENTRIES];

    while (1) {
        char input[MAX_LOG_ENTRY_LENGTH];
        printf("Enter a message to log (or type 'exit' to quit): ");
        fgets(input, MAX_LOG_ENTRY_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        log_entry(input);
        num_entries++;

        if (num_entries >= MAX_LOG_ENTRIES) {
            printf("Log is full. Exiting program.\n");
            break;
        }
    }

    return 0;
}