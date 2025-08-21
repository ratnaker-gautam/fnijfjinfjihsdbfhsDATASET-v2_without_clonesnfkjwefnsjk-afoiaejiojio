//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_FILE_SIZE (10 * 1024 * 1024) // 10 MB
#define MAX_LOG_ENTRIES 1000

typedef struct log_entry {
    time_t timestamp;
    char message[1024];
} log_entry_t;

typedef struct log_file {
    FILE *fp;
    int num_entries;
    log_entry_t entries[MAX_LOG_ENTRIES];
} log_file_t;

log_file_t log_file;

void init_log_file() {
    log_file.fp = fopen("event_log.txt", "w");
    if (log_file.fp == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
    log_file.num_entries = 0;
}

void close_log_file() {
    fclose(log_file.fp);
}

int write_log_entry(const char *message) {
    if (log_file.num_entries >= MAX_LOG_ENTRIES) {
        printf("Warning: Log file is full. Discarding new entry.\n");
        return -1;
    }

    log_entry_t entry;
    entry.timestamp = time(NULL);
    strncpy(entry.message, message, sizeof(entry.message));

    fprintf(log_file.fp, "%ld: %s\n", entry.timestamp, entry.message);
    log_file.num_entries++;

    return 0;
}

int main() {
    init_log_file();

    for (int i = 0; i < 1000; i++) {
        char message[1024];
        sprintf(message, "Event %d", i);
        write_log_entry(message);
        usleep(100000); // Sleep for 100 ms
    }

    close_log_file();

    return 0;
}