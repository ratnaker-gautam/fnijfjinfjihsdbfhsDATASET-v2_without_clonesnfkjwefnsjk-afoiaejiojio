//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#define MAX_LOG_MSG_SIZE 1024

// Custom-defined log levels
#define LOG_DEBUG 0
#define LOG_INFO 1
#define LOG_WARNING 2
#define LOG_ERROR 3
#define LOG_CRITICAL 4

// Custom logger function
void log_msg(int level, const char *format, ...)
{
    // Get the current time
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);

    // Set the syslog facility and level
    openlog("CustomLogger", LOG_PID, LOG_USER);
    setlogmask(LOG_UPTO(LOG_INFO));

    // Format the log message
    char log_msg[MAX_LOG_MSG_SIZE];
    va_list args;
    va_start(args, format);
    vsnprintf(log_msg, MAX_LOG_MSG_SIZE, format, args);
    va_end(args);

    // Prepend the timestamp and log level to the message
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_now);
    char prefixed_msg[MAX_LOG_MSG_SIZE + 64];
    snprintf(prefixed_msg, sizeof(prefixed_msg), "[%s] [%s] %s", timestamp, (level == LOG_DEBUG) ? "DEBUG" : (level == LOG_INFO) ? "INFO" : (level == LOG_WARNING) ? "WARNING" : (level == LOG_ERROR) ? "ERROR" : "CRITICAL", log_msg);

    // Log the message
    syslog(level, "%s", prefixed_msg);
    closelog();
}

// Example usage of the logger function
int main()
{
    // Log messages at different levels
    log_msg(LOG_INFO, "Program started");
    log_msg(LOG_DEBUG, "Reading configuration file");
    log_msg(LOG_WARNING, "Invalid configuration value encountered");
    log_msg(LOG_ERROR, "Failed to initialize database");
    log_msg(LOG_CRITICAL, "System failure: shutting down");

    return 0;
}