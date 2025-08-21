//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_ENTRY_LENGTH 256

typedef struct {
    char message[MAX_ENTRY_LENGTH];
    int line_number;
    int timestamp;
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_entry(const char* message, int line_number, int timestamp) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full. Cannot add more entries.\n");
        return;
    }

    log_entry_t entry = {
       .message = message,
       .line_number = line_number,
       .timestamp = timestamp
    };

    strncpy(log_entries[num_entries].message, message, MAX_ENTRY_LENGTH);
    log_entries[num_entries].line_number = line_number;
    log_entries[num_entries].timestamp = timestamp;

    num_entries++;
}

void print_log() {
    if (num_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d: %s\n", log_entries[i].timestamp, log_entries[i].message);
    }
}

int main() {
    log_entry("Program started", __LINE__, time(NULL));
    log_entry("Some event occurred", __LINE__, time(NULL));
    log_entry("Another event happened", __LINE__, time(NULL));

    print_log();

    return 0;
}