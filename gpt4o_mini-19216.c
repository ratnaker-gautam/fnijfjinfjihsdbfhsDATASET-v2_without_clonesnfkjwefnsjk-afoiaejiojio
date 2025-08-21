//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define LOG_FILE "event_log.txt"

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

const char *logLevelToString(LogLevel level) {
    switch(level) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

typedef struct {
    time_t timestamp;
    LogLevel level;
    char message[256];
} LogEvent;

LogEvent eventLog[MAX_EVENTS];
int eventCount = 0;

void logEvent(LogLevel level, const char *message) {
    if(eventCount >= MAX_EVENTS) {
        printf("Log is full. Unable to log new events.\n");
        return;
    }
    
    // Populate the log event
    eventLog[eventCount].timestamp = time(NULL);
    eventLog[eventCount].level = level;
    strncpy(eventLog[eventCount].message, message, 255);
    eventLog[eventCount].message[255] = '\0'; // Ensure null-termination
    eventCount++;
}

void writeLogToFile() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        printf("Could not open log file for writing.\n");
        return;
    }
    
    for (int i = 0; i < eventCount; i++) {
        char timeStr[26];
        ctime_r(&eventLog[i].timestamp, timeStr);
        timeStr[strlen(timeStr) - 1] = '\0'; // Remove newline from ctime output
        fprintf(file, "[%s] [%s] %s\n", timeStr, logLevelToString(eventLog[i].level), eventLog[i].message);
    }
    
    fclose(file);
    printf("Log written to %s\n", LOG_FILE);
    
    // Reset the log after writing
    eventCount = 0;
}

void displayLog() {
    for (int i = 0; i < eventCount; i++) {
        char timeStr[26];
        ctime_r(&eventLog[i].timestamp, timeStr);
        timeStr[strlen(timeStr) - 1] = '\0'; // Remove newline from ctime output
        printf("[%s] [%s] %s\n", timeStr, logLevelToString(eventLog[i].level), eventLog[i].message);
    }
}

void simulateEventLogging() {
    const char *events[] = {
        "Starting the application.",
        "Fetching user data.",
        "User data fetched successfully.",
        "Warning: User data incomplete.",
        "Error: Failed to save user data.",
        "Application terminated."
    };

    for (int i = 0; i < sizeof(events) / sizeof(events[0]); i++) {
        LogLevel level = INFO;
        if (i == 3) level = WARNING;
        else if (i == 4) level = ERROR;
        
        logEvent(level, events[i]);
        sleep(1); // Simulate delay between events
    }

    writeLogToFile();
}

int main() {
    printf("Welcome to the Curiously Creative Event Logger!\n");
    
    simulateEventLogging();

    printf("Log of events:\n");
    displayLog();

    return 0;
}