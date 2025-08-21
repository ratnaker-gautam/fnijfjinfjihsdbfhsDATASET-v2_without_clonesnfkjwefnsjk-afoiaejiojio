//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include <stdbool.h>

#define MAX_LOG_ENTRIES 100

typedef enum {
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR
} log_level;

typedef struct {
    time_t timestamp;
    log_level level;
    char message[1024];
} log_entry;

log_entry log_entries[MAX_LOG_ENTRIES];
int log_entry_count = 0;

void log_message(log_level level, const char *format, ...) {
    if (log_entry_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Error: log is full\n");
        return;
    }

    va_list args;
    va_start(args, format);
    vsnprintf(log_entries[log_entry_count].message, sizeof(log_entries[log_entry_count].message), format, args);
    va_end(args);

    log_entries[log_entry_count].level = level;
    log_entries[log_entry_count].timestamp = time(NULL);
    log_entry_count++;
}

void print_log() {
    for (int i = 0; i < log_entry_count; i++) {
        const char *level_string;
        switch (log_entries[i].level) {
            case LOG_LEVEL_INFO:
                level_string = "INFO";
                break;
            case LOG_LEVEL_WARNING:
                level_string = "WARNING";
                break;
            case LOG_LEVEL_ERROR:
                level_string = "ERROR";
                break;
            default:
                level_string = "UNKNOWN";
                break;
        }

        printf("%s %s %s\n", ctime(&log_entries[i].timestamp), level_string, log_entries[i].message);
    }
}

int main() {
    log_message(LOG_LEVEL_INFO, "Program started");

    log_message(LOG_LEVEL_WARNING, "Some warning occurred");

    log_message(LOG_LEVEL_ERROR, "An error occurred: %s", "failed to open file");

    print_log();

    return 0;
}