//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000 // Maximum number of log entries
#define MAX_LOG_ENTRY_LENGTH 1024 // Maximum length of a log entry

typedef struct {
    char entry[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

void log_entry(const char *entry) {
    LogEntry log_entry;
    strncpy(log_entry.entry, entry, MAX_LOG_ENTRY_LENGTH);
    time(&log_entry.timestamp);

    FILE *log_file = fopen("log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(log_file, "%s - %ld\n", log_entry.entry, log_entry.timestamp);
    fclose(log_file);
}

int main() {
    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries = 0;

    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    char entry[MAX_LOG_ENTRY_LENGTH];
    while (fscanf(log_file, "%s - %ld\n", entry, &log_entries[num_entries].timestamp)!= EOF) {
        strncpy(log_entries[num_entries].entry, entry, MAX_LOG_ENTRY_LENGTH);
        num_entries++;
    }

    fclose(log_file);

    printf("Log entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log_entries[i].timestamp), log_entries[i].entry);
    }

    return 0;
}