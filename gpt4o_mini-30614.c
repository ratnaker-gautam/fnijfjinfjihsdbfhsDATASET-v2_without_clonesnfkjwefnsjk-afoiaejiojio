//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256
#define MAX_BUFFER_SIZE 1024

pthread_mutex_t log_mutex;

void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_event(const char *event) {
    char timestamp[20];
    
    // Get current timestamp
    get_current_time(timestamp, sizeof(timestamp));
    
    // Lock the logging mechanism to avoid race conditions
    pthread_mutex_lock(&log_mutex);
    
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        pthread_mutex_unlock(&log_mutex);
        return;
    }
    
    fprintf(file, "[%s] %s\n", timestamp, event);
    fclose(file);
    
    // Unlock after logging
    pthread_mutex_unlock(&log_mutex);
}

void *event_generator(void *arg) {
    char event[MAX_EVENT_LENGTH];
    const char *events[] = {
        "User login",
        "File accessed",
        "Data modified",
        "User logout",
        "Error: File not found",
        "Connection established",
        "Connection closed",
        "Permission granted",
        "Permission denied"
    };
    
    while (1) {
        // Generate a random event
        int random_index = rand() % (sizeof(events) / sizeof(events[0]));
        snprintf(event, sizeof(event), "%s", events[random_index]);
        
        // Log the event
        log_event(event);
        
        // Sleep for a random amount of time
        usleep((rand() % 5 + 1) * 100000); // Sleep between 0.1 and 0.5 seconds
    }
    
    return NULL;
}

void start_event_logging() {
    // Initialize the mutex for thread safety
    pthread_mutex_init(&log_mutex, NULL);
    
    pthread_t thread_id;
    
    // Start the event generator thread
    pthread_create(&thread_id, NULL, event_generator, NULL);
    
    // Simulate the main application doing work
    for (int i = 0; i < 10; i++) {
        log_event("Main application operation executed.");
        usleep(1000000); // Sleep for 1 second
    }
    
    // Wait for the event generator to terminate
    pthread_cancel(thread_id);
    pthread_join(thread_id, NULL);
    
    // Cleanup mutex
    pthread_mutex_destroy(&log_mutex);
}

int main() {
    printf("Starting event logger...\n");

    // Seed the random number generator
    srand(time(NULL));
    
    // Start the logging process
    start_event_logging();

    printf("Event logger has stopped.\n");

    return 0;
}