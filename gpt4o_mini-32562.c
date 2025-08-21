//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENTS 100

typedef struct {
    time_t timestamp;
    char event[256];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventLogger;

// Function Prototypes
void initialize_logger(EventLogger *logger);
void log_event(EventLogger *logger, const char *event);
void write_to_file(EventLogger *logger);
void print_events(EventLogger *logger);

int main() {
    EventLogger logger;
    initialize_logger(&logger);

    printf("Welcome to the Event Logger! Expect the Unexpected...\n");

    // Shockingly log events
    log_event(&logger, "System Booted Up");
    log_event(&logger, "User Logged In");
    log_event(&logger, "Configuration File Loaded");
    
    // Simulating an unexpected and shocking error
    log_event(&logger, "SHOCKING! Unexpected Error Occurred: File Not Found");
    log_event(&logger, "User Logged Out");
    log_event(&logger, "System Shutdown Initiated");

    // Igniting the spark of curiosity...
    write_to_file(&logger);
    print_events(&logger);
    
    printf("All events logged successfully! Check '%s' for details.\n", LOG_FILE);
    return 0;
}

void initialize_logger(EventLogger *logger) {
    logger->count = 0;
}

void log_event(EventLogger *logger, const char *event) {
    if (logger->count < MAX_EVENTS) {
        logger->events[logger->count].timestamp = time(NULL);
        strncpy(logger->events[logger->count].event, event, sizeof(logger->events[logger->count].event) - 1);
        logger->events[logger->count].event[sizeof(logger->events[logger->count].event) - 1] = '\0';
        logger->count++;
        
        printf("Event Logged: '%s' at %s", event, ctime(&logger->events[logger->count - 1].timestamp));
    } else {
        printf("Uh-Oh! Maximum event limit reached! More Madness! %d events logged!\n", logger->count);
    }
}

void write_to_file(EventLogger *logger) {
    FILE *file = fopen(LOG_FILE, "w");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Event Log:\n");
    for (int i = 0; i < logger->count; i++) {
        fprintf(file, "%s - %s", ctime(&logger->events[i].timestamp), logger->events[i].event);
    }
    
    fclose(file);
    printf("Events mysteriously scribbled to file...\n");
}

void print_events(EventLogger *logger) {
    printf("\n*** Shockingly Revealed Events ***\n");
    for (int i = 0; i < logger->count; i++) {
        printf("%s - %s", ctime(&logger->events[i].timestamp), logger->events[i].event);
    }
    printf("***********************************\n");
}