//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "system_events.log"
#define MAX_LOG_MESSAGE 256
#define TIMESTAMP_LENGTH 20

typedef enum {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_DEBUG
} LogLevel;

const char* log_level_strings[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "DEBUG"
};

typedef struct {
    LogLevel level;
    char message[MAX_LOG_MESSAGE];
    time_t timestamp;
} LogEntry;

void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_event(LogLevel level, const char* message) {
    LogEntry entry;
    entry.level = level;
    strncpy(entry.message, message, MAX_LOG_MESSAGE - 1);
    entry.message[MAX_LOG_MESSAGE - 1] = '\0';
    entry.timestamp = time(NULL);

    char timestamp[TIMESTAMP_LENGTH];
    get_timestamp(timestamp, sizeof(timestamp));

    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        fprintf(log_file, "[%s] [%s] %s\n", timestamp, log_level_strings[level], entry.message);
        fclose(log_file);
    } else {
        fprintf(stderr, "Failed to open log file\n");
    }
}

void* event_generator(void* arg) {
    for (int i = 0; i < 10; i++) {
        log_event(LOG_INFO, "This is an info message");
        sleep(1);
        log_event(LOG_WARNING, "This is a warning message");
        sleep(1);
        log_event(LOG_ERROR, "This is an error message");
        sleep(1);
        log_event(LOG_DEBUG, "This is a debug message");
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    printf("Starting system event logger...\n");

    pthread_t logger_thread;
    if (pthread_create(&logger_thread, NULL, event_generator, NULL) != 0) {
        fprintf(stderr, "Failed to create logger thread\n");
        return EXIT_FAILURE;
    }

    pthread_join(logger_thread, NULL);
    printf("Logger thread has completed.\n");
    
    return EXIT_SUCCESS;
}