//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the log level enum
typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} log_level;

// Define the log function
void log(log_level level, const char *message) {
    // Get the current time
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Format the log message
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);
    char log_level_str[10];
    switch (level) {
        case LOG_LEVEL_DEBUG:
            strcpy(log_level_str, "DEBUG");
            break;
        case LOG_LEVEL_INFO:
            strcpy(log_level_str, "INFO");
            break;
        case LOG_LEVEL_WARN:
            strcpy(log_level_str, "WARN");
            break;
        case LOG_LEVEL_ERROR:
            strcpy(log_level_str, "ERROR");
            break;
        case LOG_LEVEL_FATAL:
            strcpy(log_level_str, "FATAL");
            break;
    }
    char log_message[1024];
    snprintf(log_message, sizeof(log_message), "[%s] [%s] %s\n", timestamp, log_level_str, message);

    // Print the log message to the console
    printf("%s", log_message);
}

// Define the main function
int main(int argc, char *argv[]) {
    // Log a debug message
    log(LOG_LEVEL_DEBUG, "This is a debug message");

    // Log an info message
    log(LOG_LEVEL_INFO, "This is an info message");

    // Log a warn message
    log(LOG_LEVEL_WARN, "This is a warn message");

    // Log an error message
    log(LOG_LEVEL_ERROR, "This is an error message");

    // Log a fatal message
    log(LOG_LEVEL_FATAL, "This is a fatal message");

    return 0;
}