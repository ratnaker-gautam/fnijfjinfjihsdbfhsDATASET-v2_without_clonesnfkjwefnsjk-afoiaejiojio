//Falcon-180B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LOG_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define LOG_FILE_NAME "system_event_log.txt"

typedef struct log_entry {
    char event[100];
    time_t timestamp;
} log_entry_t;

FILE *log_file;
int log_file_size = 0;

void init_log_file() {
    log_file = fopen(LOG_FILE_NAME, "a");
    if (log_file == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
    log_file_size = 0;
}

void log_event(const char *event) {
    if (log_file_size >= MAX_LOG_FILE_SIZE) {
        printf("Warning: Log file size limit reached. Truncating log file.\n");
        fclose(log_file);
        unlink(LOG_FILE_NAME);
        init_log_file();
    }

    log_entry_t entry;
    strncpy(entry.event, event, sizeof(entry.event) - 1);
    entry.event[sizeof(entry.event) - 1] = '\0';
    entry.timestamp = time(NULL);

    fwrite(&entry, sizeof(log_entry_t), 1, log_file);
    fflush(log_file);

    log_file_size += sizeof(log_entry_t);
}

int main() {
    init_log_file();

    log_event("System started");

    // Simulate some system events
    log_event("User logged in");
    log_event("File created");
    log_event("File deleted");
    log_event("Process started");
    log_event("Process terminated");

    // Close log file
    fclose(log_file);

    return 0;
}