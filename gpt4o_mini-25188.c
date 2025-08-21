//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>
#include <stdarg.h>

#define LOG_FILE "system_log.txt"
#define BUFFER_SIZE 256
#define MAX_EVENTS 100

enum LogLevel {
    INFO,
    WARNING,
    ERROR,
    DEBUG
};

const char *LogLevelStr[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "DEBUG"
};

typedef struct {
    time_t timestamp;
    enum LogLevel level;
    char message[BUFFER_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_EVENTS];
    int count;
} Logger;

Logger logger;

void init_logger() {
    logger.count = 0;
}

void log_event(enum LogLevel level, const char *fmt, ...) {
    if (logger.count >= MAX_EVENTS) {
        fprintf(stderr, "Log event limit reached. Event not logged!\n");
        return;
    }
    
    va_list args;
    va_start(args, fmt);
    vsnprintf(logger.entries[logger.count].message, BUFFER_SIZE, fmt, args);
    va_end(args);
    
    logger.entries[logger.count].timestamp = time(NULL);
    logger.entries[logger.count].level = level;
    
    logger.count++;
    printf("[%s] %s: %s\n", ctime(&logger.entries[logger.count - 1].timestamp), LogLevelStr[level], logger.entries[logger.count - 1].message);
}

void save_log() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        fprintf(stderr, "Could not open log file for writing: %s\n", LOG_FILE);
        return;
    }

    for (int i = 0; i < logger.count; i++) {
        fprintf(file, "[%s] %s: %s\n", ctime(&logger.entries[i].timestamp), LogLevelStr[logger.entries[i].level], logger.entries[i].message);
    }
    fclose(file);
}

void cleanup_logger() {
    logger.count = 0;
}

int main() {
    init_logger();
    
    log_event(INFO, "Starting the Event Logger");
    log_event(DEBUG, "This is a debug message");
    
    for (int i = 0; i < 5; i++) {
        log_event(INFO, "Logging info event number %d", i+1);
        sleep(1);
    }
    
    log_event(WARNING, "This is a warning message");
    log_event(ERROR, "An error has occurred!");
    
    save_log();

    log_event(INFO, "Event Logger has finished logging!");
    
    cleanup_logger();
    return 0;
}