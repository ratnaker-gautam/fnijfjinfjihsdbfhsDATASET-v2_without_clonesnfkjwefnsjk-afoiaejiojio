//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256

// Function to get the current timestamp as a string
const char* current_time() {
    static char buffer[20];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

// Function to log an event to the log file
void log_event(const char* event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(file, "[%s] %s\n", current_time(), event);
    fclose(file);
}

// Function to simulate different types of system events
void simulate_events() {
    const char *events[] = {
        "System started",
        "User logged in: user1",
        "User logged in: user2",
        "File /etc/config.txt accessed",
        "Error: Unable to locate file /var/tmp/data.txt",
        "User logged out: user1",
        "System shutdown initiated",
        "User logged in: admin",
        "Service started: webserver",
        "Service stopped: database"
    };
    int num_events = sizeof(events) / sizeof(events[0]);
    
    // Loop to generate events
    for (int i = 0; i < 10; i++) {
        int event_index = rand() % num_events; // Randomly select an event
        log_event(events[event_index]); // Log the event
        sleep(1); // Sleep for 1 second before logging the next event
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Clear the log file if it exists
    FILE *file = fopen(LOG_FILE, "w");
    if (file != NULL) {
        fclose(file);
    }

    printf("Starting event logger...\n");
    
    // Simulate logging of events
    simulate_events();

    printf("Event logging completed. Check '%s' for the log output.\n", LOG_FILE);
    return 0;
}