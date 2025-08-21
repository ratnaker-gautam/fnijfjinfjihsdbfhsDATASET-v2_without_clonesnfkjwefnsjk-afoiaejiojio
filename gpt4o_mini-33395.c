//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE "event_log.txt"
#define MAX_MESSAGE_LENGTH 256
#define DATE_TIME_LENGTH 20

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

const char* levelToString(LogLevel level) {
    switch (level) {
        case INFO:    return "INFO";
        case WARNING: return "WARNING";
        case ERROR:   return "ERROR";
        default:      return "UNKNOWN";
    }
}

void getCurrentDateTime(char* buffer) {
    time_t rawtime;
    struct tm* timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, DATE_TIME_LENGTH, "%Y-%m-%d %H:%M:%S", timeinfo);
}

void logEvent(LogLevel level, const char* message) {
    FILE* file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    char dateTime[DATE_TIME_LENGTH];
    getCurrentDateTime(dateTime);
    
    fprintf(file, "[%s] [%s] %s\n", dateTime, levelToString(level), message);
    fclose(file);

    // Print to console as well
    printf("[%s] [%s] %s\n", dateTime, levelToString(level), message);
}

void simulateEvents() {
    logEvent(INFO, "Application started successfully.");
    logEvent(WARNING, "Low memory warning.");
    logEvent(ERROR, "Failed to open configuration file.");
    logEvent(INFO, "User logged in.");
    logEvent(INFO, "User performed a specific action.");
    logEvent(ERROR, "Database connection failed.");
    logEvent(INFO, "Application shutting down.");
}

int main() {
    printf("Event Logger Starting...\n");
    simulateEvents();
    printf("Event Logger Finished.\n");

    return 0;
}