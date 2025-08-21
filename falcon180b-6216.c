//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <syslog.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 256
#define LOG_FILE "event_log.txt"

// Struct to hold event data
typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Global event queue
Event event_queue[MAX_EVENTS];
int front = 0, rear = -1;

// Function to add event to queue
void add_event(char* message) {
    time_t now = time(NULL);
    strncpy(event_queue[++rear].message, message, MAX_EVENT_LENGTH);
    event_queue[rear].timestamp = now;
}

// Function to log events to file
void log_events() {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file!= NULL) {
        for (int i = front; i <= rear; i++) {
            fprintf(log_file, "%s - %ld\n", event_queue[i].message, event_queue[i].timestamp);
        }
        fclose(log_file);
    }
}

// Function to send events to syslog
void send_to_syslog(int priority, char* message) {
    openlog("event_logger", LOG_PID, LOG_USER);
    syslog(priority, "%s", message);
    closelog();
}

// Function to handle events in separate thread
void* handle_events(void* arg) {
    while (1) {
        sleep(1);
        log_events();
    }
    return NULL;
}

int main() {
    pthread_t thread_id;

    // Initialize syslog
    openlog("event_logger", LOG_PID, LOG_USER);

    // Create thread to handle events
    pthread_create(&thread_id, NULL, handle_events, NULL);

    // Add sample events
    add_event("Program started");
    add_event("Event logger initialized");

    // Wait for user input before exiting
    printf("Press enter to exit\n");
    getchar();

    // Clean up syslog
    closelog();

    return 0;
}