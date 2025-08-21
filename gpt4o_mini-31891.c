//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event.log"
#define MAX_LOG_SIZE (1024 * 1024) // 1 MB
#define MAX_LOG_ENTRIES 100
#define LOG_ENTRY_SIZE 256

typedef enum { LOG_INFO, LOG_WARNING, LOG_ERROR } LogLevel;

typedef struct {
    LogLevel level;
    char message[LOG_ENTRY_SIZE];
} LogEntry;

static LogEntry logEntries[MAX_LOG_ENTRIES];
static int logCount = 0;

// Function declarations
void writeLog(LogLevel level, const char *message);
void rotateLogFile();
void getCurrentTime(char *buffer, size_t size);
const char* logLevelToString(LogLevel level);
void flushLogsToFile();

int main() {
    writeLog(LOG_INFO, "System started.");
    writeLog(LOG_WARNING, "Low memory warning.");
    writeLog(LOG_ERROR, "Failed to open configuration file.");
    
    flushLogsToFile();
    
    writeLog(LOG_INFO, "System shut down.");
    flushLogsToFile();
    
    return 0;
}

void writeLog(LogLevel level, const char *message) {
    if (logCount >= MAX_LOG_ENTRIES) {
        rotateLogFile();
    }
    
    logEntries[logCount].level = level;
    strncpy(logEntries[logCount].message, message, LOG_ENTRY_SIZE);
    logCount++;
}

void rotateLogFile() {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp) {
        fprintf(fp, "---- Log Rotation ----\n");
        fclose(fp);
    }
    logCount = 0; // reset log count after rotation
}

void flushLogsToFile() {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp) {
        for (int i = 0; i < logCount; i++) {
            char timeBuffer[20];
            getCurrentTime(timeBuffer, sizeof(timeBuffer));
            fprintf(fp, "[%s] [%s] %s\n", timeBuffer, logLevelToString(logEntries[i].level), logEntries[i].message);
        }
        fclose(fp);
        logCount = 0; // reset log count after flushing to file
    } else {
        fprintf(stderr, "Failed to open log file for writing.\n");
    }
}

void getCurrentTime(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

const char* logLevelToString(LogLevel level) {
    switch (level) {
        case LOG_INFO: return "INFO";
        case LOG_WARNING: return "WARNING";
        case LOG_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}