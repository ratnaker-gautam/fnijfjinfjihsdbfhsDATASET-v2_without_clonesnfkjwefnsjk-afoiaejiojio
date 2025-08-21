//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_MESSAGE_LEN 256

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

const char *log_level_str[] = {
    "INFO",
    "WARNING",
    "ERROR"
};

void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_event(LogLevel level, const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char time_buffer[20];
    get_current_time(time_buffer, sizeof(time_buffer));

    fprintf(file, "[%s] %s: %s\n", time_buffer, log_level_str[level], message);
    fclose(file);
}

void log_info(const char *message) {
    log_event(INFO, message);
}

void log_warning(const char *message) {
    log_event(WARNING, message);
}

void log_error(const char *message) {
    log_event(ERROR, message);
}

int main() {
    printf("Starting Event Logger...\n");

    // Example logging events
    log_info("Event Logger initialized.");
    log_info("Performing some operations...");

    // Simulate different events
    log_warning("This is a warning about a potential issue.");
    log_error("An error occurred while processing the request.");
    
    // Final log entry
    log_info("Event Logger terminated.");

    printf("All events logged to %s\n", LOG_FILE);
    return 0;
}