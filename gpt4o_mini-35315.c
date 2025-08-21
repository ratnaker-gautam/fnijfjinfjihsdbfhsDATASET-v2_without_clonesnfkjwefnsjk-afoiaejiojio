//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100

typedef struct {
    char timestamp[20];
    char event[100];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    pthread_mutex_t lock;
} EventLog;

EventLog event_log;

// Function to initialize the event logging system
void init_event_log() {
    event_log.event_count = 0;
    pthread_mutex_init(&event_log.lock, NULL);
}

// Function to get the current time as a string
void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

// Function to log an event to the log file
void log_event(const char *event) {
    pthread_mutex_lock(&event_log.lock);
    if (event_log.event_count < MAX_EVENTS) {
        get_current_time(event_log.events[event_log.event_count].timestamp, sizeof(event_log.events[event_log.event_count].timestamp));
        strncpy(event_log.events[event_log.event_count].event, event, sizeof(event_log.events[event_log.event_count].event) - 1);
        event_log.events[event_log.event_count].event[sizeof(event_log.events[event_log.event_count].event) - 1] = '\0';
        event_log.event_count++;
    } else {
        printf("Event log full. Unable to record new event: %s\n", event);
    }
    pthread_mutex_unlock(&event_log.lock);
}

// Function to write the log to a file
void write_log_to_file() {
    pthread_mutex_lock(&event_log.lock);
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        printf("Failed to open log file %s for writing.\n", LOG_FILE);
        pthread_mutex_unlock(&event_log.lock);
        return;
    }
    
    for (int i = 0; i < event_log.event_count; i++) {
        fprintf(file, "[%s] %s\n", event_log.events[i].timestamp, event_log.events[i].event);
    }
    
    fclose(file);
    pthread_mutex_unlock(&event_log.lock);
}

// Function to simulate event generation
void *generate_events(void *arg) {
    const char *sample_events[] = {
        "Initiated system diagnostics",
        "Memory analysis completed",
        "Network connectivity established",
        "User logged in",
        "Data synchronization initiated",
        "Error: File not found",
        "Warning: CPU usage at 95%",
        "Update available: Downloading now"
    };
    
    for (int i = 0; i < 10; i++) {
        int random_event_index = rand() % (sizeof(sample_events) / sizeof(sample_events[0]));
        log_event(sample_events[random_event_index]);
        sleep(1); // Simulate time delay between log events
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator
    init_event_log(); // Initialize the event logger

    pthread_t event_thread;
    
    if (pthread_create(&event_thread, NULL, generate_events, NULL)) {
        fprintf(stderr, "Error creating event generation thread\n");
        return 1;
    }

    // Main loop to periodically write logs to file
    for (int i = 0; i < 15; i++) {
        sleep(5); // Wait for some time
        write_log_to_file(); // Write log to file
    }

    pthread_join(event_thread, NULL); // Wait for event thread to finish
    write_log_to_file(); // Final write for any remaining logs
    
    // Cleanup
    pthread_mutex_destroy(&event_log.lock);
    printf("Event logging completed. Logs written to %s\n", LOG_FILE);
    
    return 0;
}