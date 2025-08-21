//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 1024 * 10 // 10 KB for max log size
#define MAX_EVENTS 100 // Maximum number of events stored in memory

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

typedef struct {
    LogLevel level;
    char message[256];
    time_t timestamp;
} LogEvent;

LogEvent logEvents[MAX_EVENTS];
int eventCount = 0;

void getCurrentTime(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

void logEvent(LogLevel level, const char *message) {
    if (eventCount >= MAX_EVENTS) {
        fprintf(stderr, "Log event limit reached. Cannot log more events.\n");
        return;
    }

    logEvents[eventCount].level = level;
    strncpy(logEvents[eventCount].message, message, sizeof(logEvents[eventCount].message) - 1);
    logEvents[eventCount].message[sizeof(logEvents[eventCount].message) - 1] = '\0';
    logEvents[eventCount].timestamp = time(NULL);
    eventCount++;

    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        char timeBuffer[20];
        getCurrentTime(timeBuffer, sizeof(timeBuffer));
        fprintf(file, "[%s] [%s] %s\n", timeBuffer, (level == INFO) ? "INFO" :
                                                 (level == WARNING) ? "WARNING" : "ERROR",
                                                 message);
        fclose(file);
        checkLogFileSize();
    } else {
        perror("Failed to open log file");
    }
}

void checkLogFileSize() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file) {
        fseek(file, 0, SEEK_END);
        long fileSize = ftell(file);
        fclose(file);
        
        if (fileSize >= MAX_LOG_SIZE) {
            // Rotate log
            rename(LOG_FILE, "event_log_backup.txt");
            FILE *newFile = fopen(LOG_FILE, "w");
            if (newFile) {
                fclose(newFile);
                printf("Log file rotated, old logs saved as event_log_backup.txt\n");
            } else {
                perror("Failed to create new log file");
            }
        }
    } else {
        perror("Failed to open log file for size check");
    }
}

void displayLogs() {
    for (int i = 0; i < eventCount; i++) {
        char timeBuffer[20];
        getCurrentTime(timeBuffer, sizeof(timeBuffer));
        printf("[%s] [%s] %s\n", timeBuffer, (logEvents[i].level == INFO) ? "INFO" :
                                      (logEvents[i].level == WARNING) ? "WARNING" : "ERROR",
                                      logEvents[i].message);
    }
}

int main() {
    logEvent(INFO, "Application started");
    logEvent(WARNING, "Low disk space");
    logEvent(ERROR, "Failed to open configuration file");
    
    displayLogs();
    
    logEvent(INFO, "Performing cleanup");
    logEvent(ERROR, "Cleanup failed due to permission error");

    return 0;
}