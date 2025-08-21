//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the log levels
#define LOG_ERROR   0
#define LOG_WARNING  1
#define LOG_INFO    2
#define LOG_DEBUG   3

// Define the log file name
#define LOG_FILE    "log.txt"

// Define the maximum log line length
#define LOG_LINE_LENGTH  1024

// Define the log message format
#define LOG_MESSAGE_FORMAT  "%s %s %s\n"

// Define the log function
void log_message(int level, const char *module, const char *message)
{
    // Get the current time
    time_t now = time(NULL);

    // Get the log level string
    const char *level_string = NULL;
    switch (level)
    {
        case LOG_ERROR:
            level_string = "ERROR";
            break;
        case LOG_WARNING:
            level_string = "WARNING";
            break;
        case LOG_INFO:
            level_string = "INFO";
            break;
        case LOG_DEBUG:
            level_string = "DEBUG";
            break;
        default:
            level_string = "UNKNOWN";
            break;
    }

    // Get the module name
    const char *module_name = module ? module : "UNKNOWN";

    // Get the message
    const char *message_text = message ? message : "NO MESSAGE";

    // Format the log message
    char log_message[LOG_LINE_LENGTH];
    snprintf(log_message, LOG_LINE_LENGTH, LOG_MESSAGE_FORMAT, level_string, module_name, message_text);

    // Open the log file
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL)
    {
        printf("Error opening log file %s\n", LOG_FILE);
        return;
    }

    // Write the log message to the file
    fprintf(log_file, log_message);

    // Close the log file
    fclose(log_file);
}

// Define the main function
int main(void)
{
    // Log an error message
    log_message(LOG_ERROR, "main", "An error occurred");

    // Log a warning message
    log_message(LOG_WARNING, "main", "A warning occurred");

    // Log an info message
    log_message(LOG_INFO, "main", "An info message occurred");

    // Log a debug message
    log_message(LOG_DEBUG, "main", "A debug message occurred");

    return 0;
}