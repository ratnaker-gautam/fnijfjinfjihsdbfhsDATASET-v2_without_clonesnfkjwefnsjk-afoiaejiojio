//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100
#define EVENT_LENGTH 256

typedef struct {
    char event[EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
    pthread_mutex_t mutex;
} EventLogger;

EventLogger logger;

void init_logger() {
    logger.count = 0;
    pthread_mutex_init(&logger.mutex, NULL);
}

void log_event(const char *event_description) {
    pthread_mutex_lock(&logger.mutex);

    if (logger.count < MAX_EVENTS) {
        strncpy(logger.events[logger.count].event, event_description, EVENT_LENGTH);
        logger.events[logger.count].timestamp = time(NULL);
        logger.count++;
        printf("Event logged: %s\n", event_description);
    } else {
        printf("Log capacity reached, cannot log new event.\n");
    }

    pthread_mutex_unlock(&logger.mutex);
}

void write_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return;
    }

    pthread_mutex_lock(&logger.mutex);
    for (int i = 0; i < logger.count; i++) {
        char time_str[26];
        struct tm* tm_info = localtime(&logger.events[i].timestamp);
        strftime(time_str, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "%s - %s\n", time_str, logger.events[i].event);
    }
    pthread_mutex_unlock(&logger.mutex);
    
    fclose(file);
}

void display_log() {
    pthread_mutex_lock(&logger.mutex);
    for (int i = 0; i < logger.count; i++) {
        char time_str[26];
        struct tm* tm_info = localtime(&logger.events[i].timestamp);
        strftime(time_str, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("%s - %s\n", time_str, logger.events[i].event);
    }
    pthread_mutex_unlock(&logger.mutex);
}

void clear_log() {
    pthread_mutex_lock(&logger.mutex);
    logger.count = 0;
    printf("Log has been cleared.\n");
    pthread_mutex_unlock(&logger.mutex);
}

void *event_generator(void *arg) {
    const char *events[] = {
        "System initialized.",
        "User logged in.",
        "Data transmission started.",
        "Error: Packet loss detected!",
        "Data transmission completed.",
        "User logged out.",
        "System shutting down.",
        "Backup initiated.",
        "Backup completed successfully.",
        "Unauthorized access attempt detected."
    };

    for (int i = 0; i < 10; i++) {
        log_event(events[i]);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t generator_thread;
    
    init_logger();
    
    // Start the event generator thread
    if (pthread_create(&generator_thread, NULL, event_generator, NULL) != 0) {
        perror("Failed to create thread");
        return EXIT_FAILURE;
    }

    // Allow it to run for a while, simulating a running system
    sleep(12);

    // Display current log
    printf("\n--- Event Log ---\n");
    display_log();

    // Write log to file
    write_log_to_file();

    // Clear log
    clear_log();

    // Cleanup
    pthread_join(generator_thread, NULL);
    pthread_mutex_destroy(&logger.mutex);
    
    return EXIT_SUCCESS;
}