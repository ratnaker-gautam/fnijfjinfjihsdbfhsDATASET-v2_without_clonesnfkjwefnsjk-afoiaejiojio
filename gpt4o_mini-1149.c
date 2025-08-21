//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 256

pthread_mutex_t log_mutex;

void initialize_logger() {
    // Initialize the mutex for thread-safe logging
    pthread_mutex_init(&log_mutex, NULL);
}

void clean_up_logger() {
    // Destroy the mutex
    pthread_mutex_destroy(&log_mutex);
}

void get_current_time(char* buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", local);
}

void log_event(const char* event) {
    pthread_mutex_lock(&log_mutex);  // Lock the mutex for thread-safe operation

    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        pthread_mutex_unlock(&log_mutex);  // Unlock before returning
        return;
    }

    char timestamp[20];
    get_current_time(timestamp, sizeof(timestamp));

    fprintf(file, "[%s] %s\n", timestamp, event);
    fclose(file);

    pthread_mutex_unlock(&log_mutex);  // Unlock mutex after logging
}

void log_error(const char* error_message) {
    char event[MAX_EVENT_SIZE];
    snprintf(event, sizeof(event), "ERROR: %s", error_message);
    log_event(event);
}

void log_info(const char* info_message) {
    char event[MAX_EVENT_SIZE];
    snprintf(event, sizeof(event), "INFO: %s", info_message);
    log_event(event);
}

void log_warning(const char* warning_message) {
    char event[MAX_EVENT_SIZE];
    snprintf(event, sizeof(event), "WARNING: %s", warning_message);
    log_event(event);
}

void simulate_event_logging() {
    log_info("System starting up...");
    log_warning("Low memory warning.");
    log_error("Failed to open configuration file.");
    log_info("User logged in.");
    log_info("User performed an action.");
    log_error("Error processing user input.");
    log_info("System shutting down...");
}

int main() {
    initialize_logger();  // Initialize the logger
    simulate_event_logging();  // Simulate logging events
    clean_up_logger();  // Clean up the logger
    return 0;
}