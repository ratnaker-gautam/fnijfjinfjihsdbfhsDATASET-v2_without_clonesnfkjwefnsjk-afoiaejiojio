//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 256
#define MAX_EVENTS 100

typedef struct {
    char timestamp[20];
    char event_description[MAX_LOG_SIZE];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    pthread_mutex_t lock;
} EventLogger;

void initialize_logger(EventLogger *logger) {
    logger->event_count = 0;
    pthread_mutex_init(&logger->lock, NULL);
}

// Get the current timestamp
void get_timestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", t);
}

// Log an event
void log_event(EventLogger *logger, const char *description) {
    pthread_mutex_lock(&logger->lock);
    if (logger->event_count < MAX_EVENTS) {
        get_timestamp(logger->events[logger->event_count].timestamp);
        strncpy(logger->events[logger->event_count].event_description, description, MAX_LOG_SIZE - 1);
        logger->events[logger->event_count].event_description[MAX_LOG_SIZE - 1] = '\0'; // Null-terminate
        logger->event_count++;
    } else {
        fprintf(stderr, "Event log is full, cannot log more events.\n");
    }
    pthread_mutex_unlock(&logger->lock);
}

// Write events to a log file
void write_log_to_file(EventLogger *logger) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    
    pthread_mutex_lock(&logger->lock);
    for (int i = 0; i < logger->event_count; i++) {
        fprintf(file, "[%s] %s\n", logger->events[i].timestamp, logger->events[i].event_description);
    }
    fclose(file);
    logger->event_count = 0; // Reset after writing to file
    pthread_mutex_unlock(&logger->lock);
}

// Simulate events being logged
void *event_simulator(void *arg) {
    EventLogger *logger = (EventLogger *)arg;
    const char *events[] = {
        "Server started.",
        "User logged in.",
        "File uploaded successfully.",
        "File download failed.",
        "User logged out.",
        "Database connection established.",
        "Error: Invalid input detected.",
        "Data processed successfully.",
        "Server shutting down.",
        "Error: Out of memory."
    };

    for (int i = 0; i < 15; i++) {
        log_event(logger, events[i % 10]);
        usleep(500000); // Simulate time delay
    }
    return NULL;
}

int main() {
    EventLogger logger;
    initialize_logger(&logger);

    pthread_t simulator_thread;
    if (pthread_create(&simulator_thread, NULL, event_simulator, &logger) != 0) {
        fprintf(stderr, "Failed to create thread.\n");
        return 1;
    }

    // Main loop to periodically write logs to the file
    for (int i = 0; i < 10; i++) {
        sleep(2);
        write_log_to_file(&logger);
    }

    // Join the simulator thread
    pthread_join(simulator_thread, NULL);
    // Write any remaining events to log
    write_log_to_file(&logger);

    pthread_mutex_destroy(&logger.lock);
    printf("Logging completed. Events written to %s\n", LOG_FILE);
    return 0;
}