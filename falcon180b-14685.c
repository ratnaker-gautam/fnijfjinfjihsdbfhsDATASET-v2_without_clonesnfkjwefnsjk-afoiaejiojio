//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 256

typedef struct {
    char log_entry[MAX_LOG_ENTRY_LENGTH];
    int count;
} LogEntry;

int compare_log_entries(const void *a, const void *b) {
    const LogEntry *log_entry_a = a;
    const LogEntry *log_entry_b = b;

    return strcmp(log_entry_a->log_entry, log_entry_b->log_entry);
}

int main() {
    FILE *log_file;
    char log_buffer[MAX_LOG_ENTRY_LENGTH];
    int log_entries = 0;
    LogEntry log_entries_array[MAX_LOG_ENTRIES];
    int i;

    log_file = fopen("example.log", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(log_buffer, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (log_entries >= MAX_LOG_ENTRIES) {
            printf("Error: log file is too large.\n");
            return 1;
        }

        strcpy(log_entries_array[log_entries].log_entry, log_buffer);
        log_entries_array[log_entries].count = 1;
        log_entries++;
    }

    fclose(log_file);

    qsort(log_entries_array, log_entries, sizeof(LogEntry), compare_log_entries);

    printf("Log entries sorted by frequency:\n");
    for (i = 0; i < log_entries; i++) {
        printf("%s: %d\n", log_entries_array[i].log_entry, log_entries_array[i].count);
    }

    return 0;
}