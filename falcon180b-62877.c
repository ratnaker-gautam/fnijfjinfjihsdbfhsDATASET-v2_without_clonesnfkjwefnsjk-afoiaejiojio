//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000 // maximum number of log entries to store
#define MAX_LOG_ENTRY_LENGTH 1000 // maximum length of a log entry

struct log_entry {
    char message[MAX_LOG_ENTRY_LENGTH]; // log message
    int severity; // severity level (0-9)
    time_t timestamp; // timestamp of log entry
};

int compare_log_entries(const void *a, const void *b) {
    const struct log_entry *log_a = a;
    const struct log_entry *log_b = b;

    if (log_a->timestamp > log_b->timestamp) {
        return 1; // log_a is more recent, so it should come after log_b
    } else if (log_a->timestamp < log_b->timestamp) {
        return -1; // log_b is more recent, so it should come before log_a
    } else {
        return 0; // log_a and log_b have the same timestamp, so they are equal
    }
}

int main() {
    FILE *log_file;
    char log_file_path[MAX_LOG_ENTRY_LENGTH];
    int log_entries_count = 0;
    struct log_entry log_entries[MAX_LOG_ENTRIES];

    printf("Enter the path to the log file: ");
    scanf("%s", log_file_path);

    log_file = fopen(log_file_path, "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    while (log_entries_count < MAX_LOG_ENTRIES && fscanf(log_file, "%s %d %ld\n", log_entries[log_entries_count].message, &log_entries[log_entries_count].severity, &log_entries[log_entries_count].timestamp)!= EOF) {
        log_entries_count++;
    }

    fclose(log_file);

    qsort(log_entries, log_entries_count, sizeof(struct log_entry), compare_log_entries);

    printf("Sorted log entries:\n");
    for (int i = 0; i < log_entries_count; i++) {
        printf("%s (%d) - %ld\n", log_entries[i].message, log_entries[i].severity, log_entries[i].timestamp);
    }

    return 0;
}