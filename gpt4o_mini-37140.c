//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 256
#define LOG_FILE "event_log.txt"

// Struct to represent a log event
typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} LogEvent;

// Function to get the current time as a string
char* get_current_time() {
    time_t now = time(NULL);
    return ctime(&now);
}

// Function to log an event to the log file
void log_event(const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return;
    }

    fprintf(file, "[%s] %s\n", get_current_time(), message);
    fclose(file);
}

// Function to initialize the logger
void initialize_logger() {
    // Create or clear the log file
    int fd = open(LOG_FILE, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Failed to initialize log file");
    } else {
        close(fd);
    }

    log_event("Logger initialized.");
}

// Struct to represent a decentralized event source
typedef struct {
    char name[50];
    LogEvent events[MAX_EVENTS];
    int event_count;
} EventSource;

// Function to create an EventSource
void create_event_source(EventSource *source, const char *name) {
    strncpy(source->name, name, sizeof(source->name) - 1);
    source->event_count = 0;
    log_event("Event source created.");
}

// Function to generate a log message from the EventSource
void generate_event(EventSource *source, const char *event_message) {
    if (source->event_count < MAX_EVENTS) {
        LogEvent *event = &source->events[source->event_count++];
        strncpy(event->message, event_message, sizeof(event->message) - 1);
        event->timestamp = time(NULL);

        // Log the event
        log_event(event->message);
    } else {
        log_event("Max events reached for this source.");
    }
}

// Function to simulate events from various sources
void simulate_events() {
    EventSource sensor;
    create_event_source(&sensor, "TemperatureSensor");
    
    generate_event(&sensor, "Temperature reached 25 degrees Celsius.");
    sleep(1);
    generate_event(&sensor, "Temperature sensor malfunction detected.");
    sleep(1);
    generate_event(&sensor, "Temperature back to normal.");

    EventSource motion;
    create_event_source(&motion, "MotionDetector");

    generate_event(&motion, "Motion detected in the living room.");
    sleep(1);
    generate_event(&motion, "Motion cleared in the living room.");
    sleep(1);
    generate_event(&motion, "Unexpected movement detected in hallway.");
}

// Function to read the log file contents
void read_log() {
    char buffer[256];
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Unable to open log file for reading");
        return;
    }

    printf("Event Log:\n");
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    fclose(file);
}

int main() {
    initialize_logger();
    simulate_events();
    read_log();

    return 0;
}