//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

// Function to get the current timestamp as a string
char* get_current_time() {
    time_t now;
    time(&now);
    return ctime(&now);
}

// Function to log an event to the log file
void log_event(const char *event) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    
    fprintf(fp, "[%s] %s\n", get_current_time(), event);
    fclose(fp);
}

// Function to simulate some random events
void generate_random_events() {
    const char *events[] = {
        "User logged in",
        "File opened",
        "File modified",
        "Connection established",
        "Data sent",
        "User logged out",
        "Error occurred",
        "Service started",
        "Service stopped",
        "System rebooted"
    };

    int event_count = sizeof(events) / sizeof(events[0]);
    for (int i = 0; i < 10; i++) {
        int random_index = rand() % event_count;
        log_event(events[random_index]);
        sleep(1);  // Pause for a second between events
    }
}

// Function to initialize the logger
void initialize_logger() {
    log_event("Event Logger Initialized");
}

// Function to finalize the logger
void finalize_logger() {
    log_event("Event Logger Stopped");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Initialize the logger
    initialize_logger();

    // Generate random events
    generate_random_events();

    // Finalize the logger
    finalize_logger();

    printf("Event logging completed. Check %s for log details.\n", LOG_FILE);
    return 0;
}