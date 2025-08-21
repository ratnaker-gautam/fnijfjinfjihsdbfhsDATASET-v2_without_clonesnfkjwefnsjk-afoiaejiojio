//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LOG_LEN 1024
#define MAX_LOG_ENTRIES 100

typedef enum {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_DEBUG
} LogLevel;

typedef struct {
    LogLevel level;
    char message[MAX_LOG_LEN];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

void init_log(Log *log) {
    log->count = 0;
}

void log_message(Log *log, LogLevel level, const char *message) {
    if (log->count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log is full! Unable to add more entries.\n");
        return;
    }
    log->entries[log->count].level = level;
    strncpy(log->entries[log->count].message, message, MAX_LOG_LEN);
    log->entries[log->count].message[MAX_LOG_LEN - 1] = '\0';  // Ensure null-termination
    log->count++;
}

void print_log(const Log *log) {
    const char *level_strings[] = { "INFO", "WARNING", "ERROR", "DEBUG" };
    for (int i = 0; i < log->count; i++) {
        printf("[%s] %s\n", level_strings[log->entries[i].level], log->entries[i].message);
    }
}

void log_error_and_exit(const char *context) {
    fprintf(stderr, "Error: %s: %s\n", context, strerror(errno));
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    Log my_log;
    init_log(&my_log);

    log_message(&my_log, LOG_INFO, "Starting log analysis program.");
    
    // Simulate analysis
    FILE *file = fopen("log.txt", "r");
    if (!file) {
        log_error_and_exit("Failed to open log.txt");
    }
    
    char line[MAX_LOG_LEN];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "ERROR")) {
            log_message(&my_log, LOG_ERROR, line);
        } else if (strstr(line, "WARNING")) {
            log_message(&my_log, LOG_WARNING, line);
        } else {
            log_message(&my_log, LOG_DEBUG, line);
        }
    }

    if (ferror(file)) {
        fclose(file);
        log_error_and_exit("Error reading log file");
    }
    
    fclose(file);
    
    log_message(&my_log, LOG_INFO, "Log analysis completed.");
    
    print_log(&my_log);

    return 0;
}