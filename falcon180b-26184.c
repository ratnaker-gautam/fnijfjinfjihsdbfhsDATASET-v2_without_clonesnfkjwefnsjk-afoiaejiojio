//Falcon-180B DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 100
#define MAX_LOG_ENTRIES 50
#define MAX_ENTRY_SIZE 1024

typedef struct log_entry {
    char message[MAX_ENTRY_SIZE];
    time_t timestamp;
} log_entry_t;

typedef struct log {
    log_entry_t entries[MAX_LOG_ENTRIES];
    int current_entry;
} log_t;

void log_init(log_t* log) {
    memset(log->entries, 0, sizeof(log->entries));
    log->current_entry = 0;
}

int log_add_entry(log_t* log, const char* message) {
    if (log->current_entry >= MAX_LOG_ENTRIES) {
        return -1;
    }

    log_entry_t entry;
    strncpy(entry.message, message, MAX_ENTRY_SIZE);
    entry.timestamp = time(NULL);

    log->entries[log->current_entry++] = entry;

    return 0;
}

int log_get_entry(log_t* log, int index, log_entry_t* entry) {
    if (index < 0 || index >= MAX_LOG_ENTRIES) {
        return -1;
    }

    *entry = log->entries[index];

    return 0;
}

int log_size(log_t* log) {
    return log->current_entry;
}

void log_print(log_t* log) {
    for (int i = 0; i < log->current_entry; i++) {
        printf("[%s] %s\n", ctime(&log->entries[i].timestamp), log->entries[i].message);
    }
}

int main() {
    log_t log;
    log_init(&log);

    log_add_entry(&log, "Program started");
    log_add_entry(&log, "Some event occurred");
    log_add_entry(&log, "Another event occurred");

    log_print(&log);

    return 0;
}