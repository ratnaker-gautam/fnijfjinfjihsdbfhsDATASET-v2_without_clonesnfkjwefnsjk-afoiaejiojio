//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

// Struct to represent an event
typedef struct Event {
    time_t timestamp;
    char description[256];
} Event;

// Log file pointer
FILE *logFile;

// Function declarations
void logEvent(const char *eventDescription);
void signalHandler(int signal);
void initializeLogger();
void closeLogger();
void simulateEvents();

int main() {
    initializeLogger();
    
    // Setting up signal handling for graceful exit
    signal(SIGINT, signalHandler);
    
    // Simulate logging events
    simulateEvents();
    
    closeLogger();
    return 0;
}

// Function to initialize the logger
void initializeLogger() {
    logFile = fopen("event_log.txt", "a");
    if (logFile == NULL) {
        fprintf(stderr, "Error opening log file.\n");
        exit(1);
    }
    fprintf(logFile, "=== Event Logger Initialized ===\n");
}

// Function to close the logger
void closeLogger() {
    if (logFile) {
        fprintf(logFile, "=== Event Logger Terminated ===\n");
        fclose(logFile);
    }
}

// Event logging function with timestamp
void logEvent(const char *eventDescription) {
    Event event;
    event.timestamp = time(NULL);
    strncpy(event.description, eventDescription, sizeof(event.description) - 1);
    event.description[sizeof(event.description) - 1] = '\0';  // Ensure null termination

    fprintf(logFile, "[%ld] %s\n", event.timestamp, event.description);
    fflush(logFile);  // Ensure the log is written immediately
}

// Signal handler for finishing logging
void signalHandler(int signal) {
    fprintf(stderr, "\nSignal caught. Exiting gracefully...\n");
    closeLogger();
    exit(0);
}

// Function to simulate events and log them
void simulateEvents() {
    const char *events[] = {
        "User logged in.",
        "File opened: /home/user/document.txt",
        "File saved: /home/user/document.txt",
        "User logged out.",
        "Network connection established.",
        "Network connection terminated.",
        "Error: Unable to access the file.",
        "Successful backup completed.",
        "Scheduled task executed.",
        "User changed the password.",
        "System rebooted.",
        "Application crashed unexpectedly.",
        "New peripheral device detected."
    };

    for (int i = 0; i < sizeof(events) / sizeof(events[0]); i++) {
        logEvent(events[i]);
        sleep(1);  // Pause each second to simulate time passing
    }
}