//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100
#define EVENT_DESCRIPTION_LENGTH 256

typedef struct {
    char description[EVENT_DESCRIPTION_LENGTH];
    time_t timestamp;
} Event;

Event event_log[MAX_EVENTS];
int event_count = 0;
pthread_mutex_t log_mutex;

void log_event(const char *description) {
    pthread_mutex_lock(&log_mutex);
    
    if (event_count < MAX_EVENTS) {
        strncpy(event_log[event_count].description, description, EVENT_DESCRIPTION_LENGTH - 1);
        event_log[event_count].description[EVENT_DESCRIPTION_LENGTH - 1] = '\0'; // Ensuring null-termination
        event_log[event_count].timestamp = time(NULL);
        event_count++;
    } else {
        printf("Event log is full, unable to log new events.\n");
    }

    pthread_mutex_unlock(&log_mutex);
}

void write_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Could not open log file for writing");
        return;
    }

    pthread_mutex_lock(&log_mutex);

    for (int i = 0; i < event_count; i++) {
        char time_str[26];
        struct tm* tm_info;

        tm_info = localtime(&event_log[i].timestamp);
        strftime(time_str, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s\n", time_str, event_log[i].description);
    }

    fclose(file);
    event_count = 0; // Reset event count after writing
    pthread_mutex_unlock(&log_mutex);
}

void* simulate_event_source(void *arg) {
    const char *events[] = {
        "System started",
        "User logged in",
        "File opened: important_report.txt",
        "File closed: important_report.txt",
        "User logged out",
        "System shut down",
        "Network connection established",
        "Network connection lost",
        "Error: Unable to save file",
        "System update performed"
    };

    for (int i = 0; i < 10; i++) {
        log_event(events[i]);
        sleep(2); // Simulate time between events
    }

    return NULL;
}

int main() {
    pthread_t event_thread;
    pthread_mutex_init(&log_mutex, NULL);
    
    // Create a separate thread for simulating events
    if (pthread_create(&event_thread, NULL, simulate_event_source, NULL) != 0) {
        perror("Failed to create event thread");
        return 1;
    }
    
    pthread_join(event_thread, NULL);
    write_log_to_file();
    
    pthread_mutex_destroy(&log_mutex);
    printf("Event logger finished. Check '%s' for logged events.\n", LOG_FILE);
    return 0;
}