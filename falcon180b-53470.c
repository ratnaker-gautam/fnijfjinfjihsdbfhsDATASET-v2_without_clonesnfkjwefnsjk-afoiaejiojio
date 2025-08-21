//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1000

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

bool read_log_file(FILE* log_file, LogEntry* log_entries, int* num_entries) {
    int current_entry = 0;
    char line[MAX_LOG_ENTRY_LENGTH];

    while (fgets(line, MAX_LOG_ENTRY_LENGTH, log_file)!= NULL) {
        if (current_entry >= MAX_LOG_ENTRIES) {
            printf("Error: Log file contains more than %d entries.\n", MAX_LOG_ENTRIES);
            return false;
        }

        size_t line_length = strlen(line);
        if (line_length >= MAX_LOG_ENTRY_LENGTH - 1) {
            printf("Warning: Log entry truncated due to length limit.\n");
            line[MAX_LOG_ENTRY_LENGTH - 2] = '\0'; // Remove newline character and null-terminate string
        }

        strcpy(log_entries[current_entry].message, line);
        log_entries[current_entry].timestamp = time(NULL);
        current_entry++;
    }

    *num_entries = current_entry;
    return true;
}

void print_log_entries(LogEntry* log_entries, int num_entries) {
    printf("Log entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", log_entries[i].message, log_entries[i].timestamp);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 2;
    }

    LogEntry log_entries[MAX_LOG_ENTRIES];
    int num_entries;

    if (!read_log_file(log_file, log_entries, &num_entries)) {
        fclose(log_file);
        return 3;
    }

    fclose(log_file);

    print_log_entries(log_entries, num_entries);

    return 0;
}