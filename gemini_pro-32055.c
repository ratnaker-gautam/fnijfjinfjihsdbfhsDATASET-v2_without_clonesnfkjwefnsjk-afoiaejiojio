//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <time.h>

// Optional: Define your own logging levels
#define LOG_LEVEL_DEBUG  1
#define LOG_LEVEL_INFO   2
#define LOG_LEVEL_WARN   3
#define LOG_LEVEL_ERROR  4
#define LOG_LEVEL_FATAL  5
#define LOG_LEVEL_NONE   0

// Global logging level
int g_logLevel = LOG_LEVEL_INFO;

// Function to set the global logging level
void setLogLevel(int level) {
    if (level >= LOG_LEVEL_DEBUG && level <= LOG_LEVEL_FATAL) {
        g_logLevel = level;
    }
}

// Function to log a message with a specific level
void logMessage(int level, const char *message) {
    if (level >= g_logLevel) {
        // Get the current time
        time_t t = time(NULL);
        struct tm *tm = localtime(&t);

        // Format the timestamp
        char timestamp[20];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

        // Format the log message
        char logMessage[256];
        snprintf(logMessage, sizeof(logMessage), "[%s] [%s] %s", timestamp, level == LOG_LEVEL_DEBUG ? "DEBUG" : level == LOG_LEVEL_INFO ? "INFO" : level == LOG_LEVEL_WARN ? "WARN" : level == LOG_LEVEL_ERROR ? "ERROR" : "FATAL", message);

        // Print the log message to the console
        printf("%s\n", logMessage);

        // Optionally, you can use syslog to write the log message to a system log
        openlog("apocalyptic-event-logger", LOG_PID | LOG_CONS, LOG_USER);
        syslog(level, "%s", logMessage);
        closelog();
    }
}

// Main function
int main() {
    // Set the global logging level
    setLogLevel(LOG_LEVEL_INFO);

    // Log some events
    logMessage(LOG_LEVEL_DEBUG, "Debug event: System has detected a breach in the north wall.");
    logMessage(LOG_LEVEL_INFO, "Info event: Scavenging party has returned with supplies.");
    logMessage(LOG_LEVEL_WARN, "Warn event: Radiation levels are increasing in the west.");
    logMessage(LOG_LEVEL_ERROR, "Error event: System has failed to establish contact with outpost Alpha.");
    logMessage(LOG_LEVEL_FATAL, "Fatal event: The sun has emitted a deadly flare. All hope is lost.");

    return 0;
}