//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_MESSAGE_LENGTH 256
#define MAX_EVENTS 100

typedef struct {
    char message[MAX_LOG_MESSAGE_LENGTH];
    time_t timestamp;
} LogEvent;

typedef struct {
    LogEvent events[MAX_EVENTS];
    int event_count;
    pthread_mutex_t mutex;
} Logger;

Logger logger;

void initialize_logger() {
    logger.event_count = 0;
    pthread_mutex_init(&(logger.mutex), NULL);
}

void log_event(const char *message) {
    pthread_mutex_lock(&(logger.mutex));

    if (logger.event_count < MAX_EVENTS) {
        strncpy(logger.events[logger.event_count].message, message, MAX_LOG_MESSAGE_LENGTH);
        logger.events[logger.event_count].timestamp = time(NULL);
        logger.event_count++;
    } else {
        printf("Log storage is full. Unable to log new event: %s\n", message);
    }

    pthread_mutex_unlock(&(logger.mutex));
}

void write_log_to_file() {
    pthread_mutex_lock(&(logger.mutex));

    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        pthread_mutex_unlock(&(logger.mutex));
        return;
    }

    for (int i = 0; i < logger.event_count; i++) {
        char time_str[26];
        struct tm* tm_info;

        tm_info = localtime(&(logger.events[i].timestamp));
        strftime(time_str, 26, "%Y-%m-%d %H:%M:%S", tm_info);

        fprintf(file, "[%s] %s\n", time_str, logger.events[i].message);
    }

    fclose(file);
    logger.event_count = 0; // Clear the log after writing to file

    pthread_mutex_unlock(&(logger.mutex));
}

void *event_generator(void *arg) {
    char messages[5][MAX_LOG_MESSAGE_LENGTH] = {
        "System booted successfully.",
        "User logged in.",
        "File opened: /etc/passwd.",
        "User performed a system update.",
        "User logged out."
    };

    for (int i = 0; i < 5; i++) {
        log_event(messages[i]);
        sleep(1); // Simulate time between events
    }

    return NULL;
}

int main() {
    initialize_logger();

    pthread_t generator_thread;
    if (pthread_create(&generator_thread, NULL, event_generator, NULL) != 0) {
        perror("Failed to create event generator thread");
        return 1;
    }

    // Wait for the event generator to finish
    pthread_join(generator_thread, NULL);
    
    // Write all logged events to the file
    write_log_to_file();

    printf("Events have been logged successfully.\n");
    pthread_mutex_destroy(&(logger.mutex));

    return 0;
}