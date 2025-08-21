//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100
#define EVENT_DESC_LEN 256

typedef struct {
    time_t timestamp;
    char description[EVENT_DESC_LEN];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
    pthread_mutex_t lock;
} EventLogger;

EventLogger logger;

void initialize_logger() {
    logger.count = 0;
    pthread_mutex_init(&logger.lock, NULL);
    FILE *file = fopen(LOG_FILE, "w");
    if (file) {
        fclose(file);
    } else {
        perror("Error initializing log file");
        exit(EXIT_FAILURE);
    }
}

void log_event(const char *description) {
    if (logger.count >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full, cannot log new event\n");
        return;
    }
    
    pthread_mutex_lock(&logger.lock);
    logger.events[logger.count].timestamp = time(NULL);
    strncpy(logger.events[logger.count].description, description, EVENT_DESC_LEN);
    logger.count++;
    pthread_mutex_unlock(&logger.lock);
}

void write_log_to_file() {
    pthread_mutex_lock(&logger.lock);
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        for (int i = 0; i < logger.count; i++) {
            char time_str[20];
            strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&logger.events[i].timestamp));
            fprintf(file, "[%s] %s\n", time_str, logger.events[i].description);
        }
        fclose(file);
    } else {
        perror("Error writing to log file");
    }
    pthread_mutex_unlock(&logger.lock);
}

void shutdown_logger() {
    write_log_to_file();
    pthread_mutex_destroy(&logger.lock);
}

void *event_generator(void *arg) {
    const char *events[] = {
        "User logged in",
        "File opened",
        "File closed",
        "User logged out",
        "Settings changed",
        "System booted",
        "Backup started",
        "Backup finished",
        "Error occurred",
        "System shut down"
    };

    for (int i = 0; i < 10; i++) {
        log_event(events[i]);
        sleep(1);
    }
    return NULL;
}

int main() {
    printf("Event Logger Starting...\n");
    initialize_logger();

    pthread_t generator_thread;
    if (pthread_create(&generator_thread, NULL, event_generator, NULL) != 0) {
        perror("Failed to create thread");
        shutdown_logger();
        return EXIT_FAILURE;
    }

    pthread_join(generator_thread, NULL);
    shutdown_logger();

    printf("Event Logger Finished. Logs written to %s\n", LOG_FILE);
    return EXIT_SUCCESS;
}