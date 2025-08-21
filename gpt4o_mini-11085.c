//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pthread.h>

#define LOG_FILE "cyberpunk_event_log.txt"
#define MAX_EVENTS 512
#define EVENT_TYPE_LENGTH 32
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char event_type[EVENT_TYPE_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    pthread_mutex_t lock;
} EventLogger;

EventLogger logger;

void init_logger() {
    logger.event_count = 0;
    pthread_mutex_init(&logger.lock, NULL);
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for appending.\n");
        exit(EXIT_FAILURE);
    }
    fclose(file);
}

void log_event(const char *event_type, const char *message) {
    pthread_mutex_lock(&logger.lock);
    
    if (logger.event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full. Cannot log more events.\n");
        pthread_mutex_unlock(&logger.lock);
        return;
    }
    
    Event new_event;
    strncpy(new_event.event_type, event_type, EVENT_TYPE_LENGTH);
    strncpy(new_event.message, message, MAX_MESSAGE_LENGTH);
    new_event.timestamp = time(NULL);
    
    logger.events[logger.event_count++] = new_event;

    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&new_event.timestamp));
        fprintf(file, "[%s] [%s]: %s\n", timestamp, new_event.event_type, new_event.message);
        fclose(file);
    } else {
        fprintf(stderr, "Failed to write to log file.\n");
    }
    
    pthread_mutex_unlock(&logger.lock);
}

void *generate_random_events(void *arg) {
    const char *event_types[] = {
        "SYSTEM", "ERROR", "INFO", "WARNING", "HACK", "UPDATE"
    };
    
    while (1) {
        int event_type_index = rand() % (sizeof(event_types) / sizeof(event_types[0]));
        int random_duration = rand() % 3 + 1; // 1 to 3

        char message[MAX_MESSAGE_LENGTH];
        snprintf(message, MAX_MESSAGE_LENGTH, "Random event occurred with duration %d seconds.", random_duration);

        log_event(event_types[event_type_index], message);
        sleep(random_duration);
    }
    return NULL;
}

void display_events() {
    pthread_mutex_lock(&logger.lock);
    
    printf("Displaying Event Log:\n");
    for (int i = 0; i < logger.event_count; i++) {
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&logger.events[i].timestamp));
        printf("[%s] [%s]: %s\n", timestamp, logger.events[i].event_type, logger.events[i].message);
    }
    
    pthread_mutex_unlock(&logger.lock);
}

int main() {
    srand(time(NULL));
    
    init_logger();
    
    pthread_t event_thread;
    if (pthread_create(&event_thread, NULL, generate_random_events, NULL) != 0) {
        fprintf(stderr, "Failed to create event generator thread.\n");
        return EXIT_FAILURE;
    }

    // Run for a specific time and then show events
    sleep(10); // Let the logger run for 10 seconds
    display_events();
    
    // Clean up
    pthread_cancel(event_thread);
    pthread_mutex_destroy(&logger.lock);
    
    return EXIT_SUCCESS;
}